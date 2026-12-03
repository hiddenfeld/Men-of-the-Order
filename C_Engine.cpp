#include "C_Engine.hpp"

C_Engine::C_Engine() {
    Vector2f resolution(
        {(float)VideoMode::getDesktopMode().width,
         (float)VideoMode::getDesktopMode().height}
    );
    window.create(
        VideoMode((unsigned int)(((int)(resolution.x) * 3) / 4),
                  (unsigned int)(((int)(resolution.y) * 3) / 4)),
        "Men of the Order",
        Style::Default
    );
    window.setVerticalSyncEnabled(true);
    window.setMouseCursorVisible(false);
    xRenderBoundary = 750;

    arialFont.loadFromFile("arial.ttf");
    debugText.setFont(arialFont);
    helpText.setFont(arialFont);

    Atlas::load();
    altModeActive = false;
    debugModeEnabled = false;
    f2Enabled = true;
    
    for (unsigned int i{0}; i <= 6; i++)
        party.insert({i, NULL});
    clearLevel();
    currentLocation = TravelLocation::Woods;
    generateForestLevel();
    spawnNewPlayer();

    workshop = new Building(this);
    workshop->position = -500;
    stockpileWood = 10000;

    prepareSprites();
    prepareTravelMenu();
    prepareBrotherMenu();
    prepareInventoryMenu();
    prepareWorkshopMenu();
};

void C_Engine::start() {
    Clock clock;
    resetViewsAndRenderBounds();
    while (window.isOpen()) {
        Time dt{clock.restart()};
        float elapsedSeconds{dt.asSeconds()};
        if (elapsedSeconds > 0.05f)
            elapsedSeconds = 0.05f;
        relativeMousePosition = {(int)(Mouse::getPosition().x - window.getPosition().x -  8 - (gameWorldView.getSize().x / 2) + gameWorldView.getCenter().x),
                                 (int)(Mouse::getPosition().y - window.getPosition().y - 30 - (gameWorldView.getSize().y / 2) + gameWorldView.getCenter().y)};
        input();
        update(elapsedSeconds);
        draw();
    }
};

Building* C_Engine::getWorkshop() {
    return workshop;
};

std::vector<Goblin*>* C_Engine::getGoblins() {
    return &goblins;
};

std::vector<Brother*>* C_Engine::getBrothers() {
    return &brothers;
};

std::vector<InteractibleDoodad*>* C_Engine::getInteractibleDoodads() {
    return &interactibleDoodads;
};

void C_Engine::acknowledgeHarvest(InteractibleDoodad* _interactibleDoodad, const int& _amount) {
    switch (_interactibleDoodad->resourceType) {
        case ResourceType::Wood:
            partyWood += _amount;
            SoundManager::playSound({SoundOrigin::Brother, SoundReason::HarvestWood}, 0.0f);
            break;
        case ResourceType::Herbs:
            partyHerbs += _amount;
            SoundManager::playSound({SoundOrigin::Brother, SoundReason::HarvestHerbs}, 0.0f);
            break;
        default:
            std::cout << "ERROR in C_Engine::acknowledgeHarvest on line #" << __LINE__ << ". Unknown resourceType." << std::endl;
            break;
    };
    _interactibleDoodad->remainingHarvestAmount -= 100;
};

I_Unit* C_Engine::ascertainClosestValidAttackTargetForMonster(I_Unit* _monster) {
    int shortestDistance{99999};
    I_Unit* closestTarget{NULL};
    if (currentLocation == TravelLocation::Campsite) {
        for (unsigned int i{0}; i < brothers.size(); i++)
            if (   brothers.at(i) != NULL
                && brothers.at(i)->hp > 0) {
                int distanceToBrother{std::abs(_monster->position - brothers.at(i)->position)};
                if (distanceToBrother < shortestDistance) {
                    shortestDistance = distanceToBrother;
                    closestTarget = brothers.at(i);
                }
            }
    } else
        for (unsigned int i{0}; i < party.size(); i++)
            if (   party.at(i) != NULL
                && party.at(i)->hp > 0) {
                int distanceToPartyMember{std::abs(_monster->position - party.at(i)->position)};
                if (distanceToPartyMember < shortestDistance) {
                    shortestDistance = distanceToPartyMember;
                    closestTarget = party.at(i);
                }
            }
    return closestTarget;
};

void C_Engine::notifyAboutConstructionProgress() {
    refreshWorkshopMenu();
};

void C_Engine::prepareSprites() {
    arrowHeadSprite.setTexture(Atlas::textures.at(SpriteName::ArrowHead));
    bushSprite.setTexture(Atlas::textures.at(SpriteName::Bush));
    campsiteBackgroundSprite.setTexture(Atlas::textures.at(SpriteName::CampsiteBackground));
    campsiteBackgroundSprite.setPosition(-1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).width  / 2.0f),
                                         -1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).height / 2.0f) + 548.0f);
    cursorSprite.setTexture(Atlas::textures.at(SpriteName::Cursor));
    dirtRoadInTheWoodsSprite.setTexture(Atlas::textures.at(SpriteName::DirtRoadInTheWoods));
    goblinSprite.setTexture(Atlas::textures.at(SpriteName::Goblin));
    logSprite.setTexture(Atlas::textures.at(SpriteName::Log));
    squireSprite.setTexture(Atlas::textures.at(SpriteName::Squire));
    squireSprite.setTextureRect({0, 0, 260, 295});
    treeSprite.setTexture(Atlas::textures.at(SpriteName::Tree));
    woodenHammerSprite.setTexture(Atlas::textures.at(SpriteName::WoodenHammer));
    woodenHammerSprite.setOrigin(54.0f, 73.f);
    woodenHatchetSprite.setTexture(Atlas::textures.at(SpriteName::WoodenHatchet));
    woodenHatchetSprite.setOrigin(34.0f, 104.f);
    woodenShieldSprite.setTexture(Atlas::textures.at(SpriteName::WoodenShield));
    woodenShieldSprite.setOrigin(46.0f, 60.0f);
    woodenSickleSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSickle));
    woodenSickleSprite.setOrigin(40.0f, 68.0f);
    woodenSwordSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSword));
    woodenSwordSprite.setOrigin(43.0f, 100.0f);
};

void C_Engine::prepareTravelMenu() {
    travelMenu.rectangle = sf::RectangleShape({400.0f, 600.0f});
    travelMenu.rectangle.setPosition(guiView.getCenter().x - 200.0f, guiView.getCenter().y - 300.f);
    travelMenu.rectangle.setFillColor(sf::Color::Black);
    travelMenu.headline.setFillColor(sf::Color::Blue);
    travelMenu.headline.setString("Travel");
    travelMenu.headline.setPosition(guiView.getCenter().x - 48.0f, guiView.getCenter().y - 277.0f);
    travelMenu.headline.setFont(arialFont);
    travelMenu.headline.setCharacterSize(30);
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseCampsiteForTravel,
                                            {0.0f, 0.0f},
                                            "Camp site",
                                            arialFont));
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseWoodsForTravel,
                                            {0.0f, 0.0f},
                                            "Woods",
                                            arialFont));
    travelMenu.buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareBrotherMenu() {
    brotherMenu.headline.setFont(arialFont);
    brotherMenu.headline.setCharacterSize(30);
    brotherMenu.headline.setFillColor(sf::Color::Blue);
    brotherMenu.rectangle.setSize({600.0f, 730.0f});
    brotherMenu.rectangle.setFillColor(sf::Color::Black);
    Button* equipmentButton{new Button(ButtonFunction::OpenSubMenu1, {0.0f, 0.0f}, "Equipment...", arialFont)};
    equipmentButton->rectangle.setSize({500.0f, 70.0f});
    brotherMenu.buttons.push_back(equipmentButton);
    Button* positionButton{new Button(ButtonFunction::OpenSubMenu2, {0.0f, 0.0f}, "Position...", arialFont)};
    positionButton->rectangle.setSize({500.0f, 70.0f});
    brotherMenu.buttons.push_back(positionButton);
    Button* roleButton{new Button(ButtonFunction::OpenSubMenu3, {0.0f, 0.0f}, "Roles...", arialFont)};
    roleButton->rectangle.setSize({500.0f, 70.0f});
    brotherMenu.buttons.push_back(roleButton);
    Button* statsButton{new Button(ButtonFunction::OpenSubMenu4, {0.0f, 0.0f}, "Statistics...", arialFont)};
    statsButton->rectangle.setSize({500.0f, 70.0f});
    brotherMenu.buttons.push_back(statsButton);
    Button* skillsButton{new Button(ButtonFunction::OpenSubMenu5, {0.0f, 0.0f}, "Skills...", arialFont)};
    skillsButton->rectangle.setSize({500.0f, 70.0f});
    brotherMenu.buttons.push_back(skillsButton);
    brotherMenu.buttons.push_back(createNewCloseButton());

    Menu equipMenu{};
    equipMenu.rectangle.setSize({1000.0f, 830.0f});
    equipMenu.rectangle.setFillColor(sf::Color::Black);
	equipMenu.headline.setFont(arialFont);
    equipMenu.headline.setCharacterSize(30);
    equipMenu.headline.setFillColor(sf::Color::Blue);
    Button* unequipMainHandButton{new Button(ButtonFunction::UnequipWeaponOrTool, {0.0f, 0.0f}, "Unequip Main hand", arialFont)};
    unequipMainHandButton->alignmentType = ButtonAlignmentType::HorizontalList;
    unequipMainHandButton->rectangle.setSize({300.0f, 70.0f});
    equipMenu.buttons.push_back(unequipMainHandButton);
    Button* unequipShieldButton{new Button(ButtonFunction::UnequipShield, {0.0f, 0.0f}, "Unequip Shield", arialFont)};
    unequipShieldButton->alignmentType = ButtonAlignmentType::HorizontalList;
    unequipShieldButton->rectangle.setSize({300.0f, 70.0f});
    equipMenu.buttons.push_back(unequipShieldButton);
    Button* equipButton{new Button(ButtonFunction::OpenInventoryMenuForBrotherEquipmentSubMenu, {0.0f, 0.0f}, "Equip", arialFont)};
    equipButton->alignmentType = ButtonAlignmentType::HorizontalList;
    equipButton->rectangle.setSize({140.0f, 70.0f});
    equipMenu.buttons.push_back(equipButton);
    equipMenu.buttons.push_back(createNewCloseButton());
	equipMenu.linesTempText.setFont(arialFont);
	equipMenu.linesTempText.setCharacterSize(26);
	equipMenu.linesTempText.setFillColor(sf::Color::Blue);
    equipMenu.buttonColumnWidth = 360.0f;
    brotherMenu.subMenus.push_back(equipMenu);
    equipMenu.parentMenu = &brotherMenu;

    Menu positionMenu{};
    positionMenu.alignmentType = MenuAlignmentType::Top;
    positionMenu.rectangle.setSize({1650.0f, 430.0f});
    positionMenu.rectangle.setFillColor(sf::Color::Black);
	positionMenu.headline.setFont(arialFont);
    positionMenu.headline.setCharacterSize(30);
    positionMenu.headline.setFillColor(sf::Color::Blue);
    const sf::Vector2f posButtonSize{140.0f, 70.0f};
    Button* front1Button{new Button(ButtonFunction::ChoosePositionFront1, {0.0f, 0.0f}, "Front 1", arialFont)};
    front1Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front1Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(front1Button);
    Button* front2Button{new Button(ButtonFunction::ChoosePositionFront2, {0.0f, 0.0f}, "Front 2", arialFont)};
    front2Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front2Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(front2Button);
    Button* front3Button{new Button(ButtonFunction::ChoosePositionFront3, {0.0f, 0.0f}, "Front 3", arialFont)};
    front3Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front3Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(front3Button);
    Button* front4Button{new Button(ButtonFunction::ChoosePositionFront4, {0.0f, 0.0f}, "Front 4", arialFont)};
    front4Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front4Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(front4Button);
    Button* noPosButton{new Button(ButtonFunction::ChooseNoPosition, {0.0f, 0.0f}, "- None -", arialFont)};
    noPosButton->alignmentType = ButtonAlignmentType::HorizontalList;
    noPosButton->rectangle.setSize(posButtonSize);
    noPosButton->textColor = &Atlas::closeButtonTextColor;
    noPosButton->highlightedTextColor = &Atlas::highlightedCloseButtonTextColor;
    positionMenu.buttons.push_back(noPosButton);
    Button* back1Button{new Button(ButtonFunction::ChoosePositionBack1, {0.0f, 0.0f}, "Back 1", arialFont)};
    back1Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back1Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(back1Button);
    Button* back2Button{new Button(ButtonFunction::ChoosePositionBack2, {0.0f, 0.0f}, "Back 2", arialFont)};
    back2Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back2Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(back2Button);
    Button* back3Button{new Button(ButtonFunction::ChoosePositionBack3, {0.0f, 0.0f}, "Back 3", arialFont)};
    back3Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back3Button->rectangle.setSize(posButtonSize);
    positionMenu.buttons.push_back(back3Button);
    positionMenu.buttons.push_back(createNewCloseButton());
	positionMenu.linesTempText.setFont(arialFont);
	positionMenu.linesTempText.setCharacterSize(26);
	positionMenu.linesTempText.setFillColor(sf::Color::Blue);
    positionMenu.buttonColumnWidth = (float)Atlas::distanceBetweenPositions;
    brotherMenu.subMenus.push_back(positionMenu);
    positionMenu.parentMenu = &brotherMenu;

    Menu roleMenu{};
    roleMenu.rectangle.setSize({600.0f, 730.0f});
    roleMenu.rectangle.setFillColor(sf::Color::Black);
	roleMenu.headline.setFont(arialFont);
    roleMenu.headline.setCharacterSize(30);
    roleMenu.headline.setFillColor(sf::Color::Blue);
    const sf::Vector2f toggleButtonSize{140.0f, 40.0f};
    Button* toggleHerbHarvButton{new Button(ButtonFunction::ToggleRoleHerbHarvester, {0.0f, 0.0f}, "Toggle", arialFont)};
    toggleHerbHarvButton->alignmentType = ButtonAlignmentType::VerticalListUpperRightBound;
    toggleHerbHarvButton->rectangle.setSize(toggleButtonSize);
    toggleHerbHarvButton->upperTextMargin = 2.0f;
    roleMenu.buttons.push_back(toggleHerbHarvButton);
    Button* toggleWoodHarvButton{new Button(ButtonFunction::ToggleRoleWoodHarvester, {0.0f, 0.0f}, "Toggle", arialFont)};
    toggleWoodHarvButton->alignmentType = ButtonAlignmentType::VerticalListUpperRightBound;
    toggleWoodHarvButton->rectangle.setSize(toggleButtonSize);
    toggleWoodHarvButton->upperTextMargin = 2.0f;
    roleMenu.buttons.push_back(toggleWoodHarvButton);
    Button* toggleBuilderButton{new Button(ButtonFunction::ToggleRoleBuilder, {0.0f, 0.0f}, "Toggle", arialFont)};
    toggleBuilderButton->alignmentType = ButtonAlignmentType::VerticalListUpperRightBound;
    toggleBuilderButton->rectangle.setSize(toggleButtonSize);
    toggleBuilderButton->upperTextMargin = 2.0f;
    roleMenu.buttons.push_back(toggleBuilderButton);
    roleMenu.buttons.push_back(createNewCloseButton());
	roleMenu.linesTempText.setFont(arialFont);
	roleMenu.linesTempText.setCharacterSize(26);
	roleMenu.linesTempText.setFillColor(sf::Color::Blue);
    roleMenu.lineHeight = 60.0f;
    roleMenu.buttonRowHeight = 60.0f;
    roleMenu.tableColumnWidth = 270.0f;
    brotherMenu.subMenus.push_back(roleMenu);
    roleMenu.parentMenu = &brotherMenu;

    Menu statsMenu{};
    statsMenu.rectangle.setSize({600.0f, 730.0f});
    statsMenu.rectangle.setFillColor(sf::Color::Black);
	statsMenu.headline.setFont(arialFont);
    statsMenu.headline.setCharacterSize(30);
    statsMenu.headline.setFillColor(sf::Color::Blue);
    statsMenu.buttons.push_back(createNewCloseButton());
	statsMenu.linesTempText.setFont(arialFont);
	statsMenu.linesTempText.setCharacterSize(26);
	statsMenu.linesTempText.setFillColor(sf::Color::Blue);
    brotherMenu.subMenus.push_back(statsMenu);
    statsMenu.parentMenu = &brotherMenu;

    Menu skillsMenu{};
    skillsMenu.rectangle.setSize({600.0f, 730.0f});
    skillsMenu.rectangle.setFillColor(sf::Color::Black);
	skillsMenu.headline.setFont(arialFont);
    skillsMenu.headline.setCharacterSize(30);
    skillsMenu.headline.setFillColor(sf::Color::Blue);
    skillsMenu.buttons.push_back(createNewCloseButton());
	skillsMenu.linesTempText.setFont(arialFont);
	skillsMenu.linesTempText.setCharacterSize(26);
	skillsMenu.linesTempText.setFillColor(sf::Color::Blue);
    brotherMenu.subMenus.push_back(skillsMenu);
    skillsMenu.parentMenu = &brotherMenu;
};

void C_Engine::prepareInventoryMenu() {
    inventoryMenu.rectangle.setSize({1400.0f, 1000.0f});
    inventoryMenu.rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    inventoryMenu.arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, &arrowHeadSprite)};
    inventoryMenu.arrowHeads.push_back(arrowHeadRight);
    inventoryMenu.headline.setFont(arialFont);
    inventoryMenu.headline.setCharacterSize(30);
    inventoryMenu.headline.setFillColor(sf::Color::Blue);
    inventoryMenu.headline.setString("Inventory");
    inventoryMenu.scrollFrom = 0;
    inventoryMenu.scrollUntil = 3;
    inventoryMenu.scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
    if (inventoryMenu.scrollUntil >= inventoryMenu.scrollLimit) {
        inventoryMenu.scrollUntil = inventoryMenu.scrollLimit;
        arrowHeadRight->enabled = false;
    }
    inventoryMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    inventoryMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    inventoryMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    inventoryMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    inventoryMenu.linesTempText.setFont(arialFont);
	inventoryMenu.linesTempText.setCharacterSize(26);
	inventoryMenu.linesTempText.setFillColor(sf::Color::Blue);
    inventoryMenu.buttonColumnWidth = 275.0f;
    inventoryMenu.leftButtonMargin = 140.0f;
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem1));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem2));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem3));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem4));
    inventoryMenu.buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareWorkshopMenu() {
    workshopMenu.rectangle.setSize({1400.0f, 1000.0f});
    workshopMenu.rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    workshopMenu.arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, &arrowHeadSprite)};
    workshopMenu.arrowHeads.push_back(arrowHeadRight);
    workshopMenu.headline.setFont(arialFont);
    workshopMenu.headline.setCharacterSize(30);
    workshopMenu.headline.setFillColor(sf::Color::Blue);
    workshopMenu.headline.setString("Workshop");
    
    /* TODO: Display different recipes for equipment the player can begin crafting
    workshopMenu.scrollFrom = 0;
    workshopMenu.scrollUntil = 3;
    workshopMenu.scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
    if (workshopMenu.scrollUntil >= workshopMenu.scrollLimit) {
        workshopMenu.scrollUntil = workshopMenu.scrollLimit;
        arrowHeadRight->enabled = false;
    }
    workshopMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    workshopMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    workshopMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    workshopMenu.inventoryCards.push_back(new InventoryCard(&inventoryCardSprite));
    */
    workshopMenu.linesTempText.setFont(arialFont);
	workshopMenu.linesTempText.setCharacterSize(26);
	workshopMenu.linesTempText.setFillColor(sf::Color::Blue);
    workshopMenu.buttonColumnWidth = 275.0f;
    workshopMenu.leftButtonMargin = 140.0f;
    workshopMenu.topButtonMargin = 300.0f;
    workshopMenu.tableColumnWidth = 440.0f;
    Button* commitButton{new Button(ButtonFunction::CommitResourcesToConstruction, {0.0f, 0.0f}, "Commit", arialFont)};
    commitButton->rectangle.setSize({200.0f, commitButton->rectangle.getSize().y});
    workshopMenu.buttons.push_back(commitButton);
    workshopMenu.buttons.push_back(createNewCloseButton());
};

Button* C_Engine::createNewEquipButton(const ButtonFunction& _func) {
    Button* equipButton{new Button(_func, {0.0f, 0.0f}, "Equip", arialFont)};
    equipButton->alignmentType = ButtonAlignmentType::HorizontalList;
    equipButton->rectangle.setSize({140.0f, 70.0f});
    equipButton->disabledTextColor = &Atlas::invisibleColor;
    equipButton->disabledRectangleColor = &Atlas::invisibleColor;
    return equipButton;
};

Button* C_Engine::createNewCloseButton() {
    Button* closeButton{new Button(ButtonFunction::Escape, {0.0f, 0.0f}, "Close", arialFont)};
    closeButton->alignmentType = ButtonAlignmentType::LowerLeftCorner;
    closeButton->textColor = &Atlas::closeButtonTextColor;
    closeButton->highlightedTextColor = &Atlas::highlightedCloseButtonTextColor;
    closeButton->rectangle.setSize({140.0f, closeButton->rectangle.getSize().y});
    return closeButton;
};

void C_Engine::marry(Brother* _brother, I_Equipment* _equipment) {
    switch (_equipment->type) {
        case EquipmentType::Weapon:
        case EquipmentType::Tool: {
            if (_brother->mainHandWeaponOrTool != NULL)
                divorce(_brother, _brother->mainHandWeaponOrTool);
            _brother->mainHandWeaponOrTool = _equipment;
            break;
        }
        case EquipmentType::Shield: {
            if (_brother->shield != NULL)
                divorce(_brother, _brother->shield);
            _brother->shield = static_cast<Shield*>(_equipment);
            break;
        }
        default:
            std::cout << "ERROR in C_Engine::marry on line #" << __LINE__ << ". Unknown equipmentType." << std::endl;
            break;
    };
    if (_equipment->brother != NULL)
        divorce(_equipment->brother, _equipment);
    _equipment->brother = _brother;
};

void C_Engine::divorce(Brother* _brother, I_Equipment* _equipment) {
    if (_brother->mainHandWeaponOrTool == _equipment)
        _brother->mainHandWeaponOrTool = NULL;
    else if (_brother->shield == _equipment)
        _brother->shield = NULL;
    if (_equipment->brother == _brother)
        _equipment->brother = NULL;
};

void C_Engine::notifyAboutBrokenEquipment(I_Equipment* _eq) {
	std::string notificationText{};
	if (_eq->brother != NULL)
		notificationText = "Brother " + _eq->brother->name + "'s ";
	notificationText = notificationText + convertEquipmentTypeToString(_eq->type) + " has broken";
	notifications.push_back(new Notification({0.0f, 0.0f}, notificationText, &Atlas::warningNotificationTextFillColor));	
};