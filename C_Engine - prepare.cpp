#include "C_Engine.hpp"

void C_Engine::prepareSprites() {
    arrowSprite.setTexture(Atlas::textures.at(SpriteName::Arrow));
    arrowSprite.setOrigin(71.5f, 4.5f);
    arrowsSprite.setTexture(Atlas::textures.at(SpriteName::Arrows));
    arrowsResourceIconSprite.setTexture(Atlas::textures.at(SpriteName::ArrowsResourceIcon));
    arrowHeadSprite.setTexture(Atlas::textures.at(SpriteName::ArrowHead));
    bushSprite.setTexture(Atlas::textures.at(SpriteName::Bush));
    brotherSprite.setOrigin(130.0f, 145.0f);
    campsiteBackgroundSprite.setTexture(Atlas::textures.at(SpriteName::CampsiteBackground));
    campsiteBackgroundSprite.setPosition(-1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).width  / 2.0f),
                                         -1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).height / 2.0f) + 548.0f);
    checkboxSprite.setTexture(Atlas::textures.at(SpriteName::Checkbox));
    cursorSprite.setTexture(Atlas::textures.at(SpriteName::Cursor));
    deadTreeSprite.setTexture(Atlas::textures.at(SpriteName::DeadTree));
    deadTreeSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::DeadTree).width  / 2.0f,
                             (float)Atlas::spriteBounds.at(SpriteName::DeadTree).height / 2.0f);
    dirtRoadInTheWoodsSprite.setTexture(Atlas::textures.at(SpriteName::DirtRoadInTheWoods));
    dirtRoadInTheDarkWoodsSprite.setTexture(Atlas::textures.at(SpriteName::DirtRoadInTheDarkWoods));
    herbResourceIconSprite.setTexture(Atlas::textures.at(SpriteName::HerbResourceIcon));
    goblinSprite.setTexture(Atlas::textures.at(SpriteName::Goblin));
    goblinSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::Goblin).width  / 2.0f,
                           (float)Atlas::spriteBounds.at(SpriteName::Goblin).height / 2.0f);
    goblinMageSprite.setTexture(Atlas::textures.at(SpriteName::GoblinMage));
    goblinMageSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::GoblinMage).width  / 2.0f,
                               (float)Atlas::spriteBounds.at(SpriteName::GoblinMage).height / 2.0f);
    logSprite.setTexture(Atlas::textures.at(SpriteName::Log));
    spellBeadOrbSprite.setTexture(Atlas::textures.at(SpriteName::SpellBeadOrb));
    spellBeadOrbSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).width  / 2.0f,
                                 (float)Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).height / 2.0f);
    spellBeadResourceIconSprite.setTexture(Atlas::textures.at(SpriteName::SpellBeadResourceIcon));
    squireSprite.setTexture(Atlas::textures.at(SpriteName::Squire));
    squireSprite.setTextureRect({0, 0, 260, 295});
    treeSprite.setTexture(Atlas::textures.at(SpriteName::Tree));
    webbingSprite.setTexture(Atlas::textures.at(SpriteName::Webbing));
    webbingSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::Webbing).width  / 2.0f,
                            (float)Atlas::spriteBounds.at(SpriteName::Webbing).height / 2.0f);
    webbingDevilSprite.setTexture(Atlas::textures.at(SpriteName::WebbingDevil));
    webbingDevilSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::WebbingDevil).width  / 2.0f,
                                 (float)Atlas::spriteBounds.at(SpriteName::WebbingDevil).height / 2.0f);
    woodenBowSprite.setTexture(Atlas::textures.at(SpriteName::WoodenBow));
    woodenBowSprite.setOrigin(2.0f, 70.0f);
    woodenHammerSprite.setTexture(Atlas::textures.at(SpriteName::WoodenHammer));
    woodenHammerSprite.setOrigin(54.0f, 73.f);
    woodenHatchetSprite.setTexture(Atlas::textures.at(SpriteName::WoodenHatchet));
    woodenHatchetSprite.setOrigin(34.0f, 104.f);
    woodenBucklerSprite.setTexture(Atlas::textures.at(SpriteName::WoodenBuckler));
    woodenBucklerSprite.setOrigin(46.0f, 60.0f);
    woodenSickleSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSickle));
    woodenSickleSprite.setOrigin(40.0f, 68.0f);
    woodenSpearSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSpear));
    woodenSpearSprite.setOrigin(90.0f, 218.0f);
    woodenSwordSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSword));
    woodenSwordSprite.setOrigin(43.0f, 100.0f);
    woodenTowerShieldSprite.setTexture(Atlas::textures.at(SpriteName::WoodenTowerShield));
    woodenTowerShieldSprite.setOrigin(60.0f, 95.0f);
    woodResourceIconSprite.setTexture(Atlas::textures.at(SpriteName::WoodResourceIcon));
    workshopSprite.setTexture(Atlas::textures.at(SpriteName::Workshop));
    workshopSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::Workshop).width  / 2.0f,
                             (float)Atlas::spriteBounds.at(SpriteName::Workshop).height / 2.0f);
    healConfigOrbSprite.setTexture(Atlas::textures.at(SpriteName::HealConfigOrb));
    healConfigOrbSprite.setOrigin((float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).width  / 2.0f,
                                  (float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height / 2.0f);
};

void C_Engine::prepareResourceIcons() {
    resourceIcons.push_back({ResourceType::Wood         , {  0.0f, 0.0f}, 120.0f, 120.0f, &woodResourceIconSprite     });
    resourceIcons.push_back({ResourceType::Herbs        , {120.0f, 0.0f}, 120.0f, 120.0f, &herbResourceIconSprite     });
    resourceIcons.push_back({ResourceType::SpellBeads   , {240.0f, 0.0f}, 120.0f, 120.0f, &spellBeadResourceIconSprite});
    resourceIcons.push_back({ResourceType::Arrows       , {360.0f, 0.0f}, 120.0f, 120.0f, &arrowsResourceIconSprite   });
};

void C_Engine::prepareMenus() {
    prepareTravelMenu();
    prepareBrotherMenu();
    prepareInventoryMenu();
    prepareSpellBeadOrbMenu();
    prepareWorkshopMenu();
};

void C_Engine::prepareTravelMenu() {
    travelMenu.rectangle = sf::RectangleShape({400.0f, 700.0f});
    travelMenu.rectangle.setPosition(guiView.getCenter().x - 200.0f, guiView.getCenter().y - 300.f);
    travelMenu.rectangle.setFillColor(sf::Color::Black);
    travelMenu.headline.setFillColor(sf::Color::Blue);
    travelMenu.headline.setString("Travel");
    travelMenu.headline.setPosition(guiView.getCenter().x - 48.0f, guiView.getCenter().y - 277.0f);
    travelMenu.headline.setFont(arialFont);
    travelMenu.headline.setCharacterSize(30);
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseCampsiteForTravel,
                                            {0.0f, 0.0f},
                                            "Order's camp site",
                                            arialFont));
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseEasyWoodsForTravel,
                                            {0.0f, 0.0f},
                                            "Tranquil woods",
                                            arialFont));
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseHarderWoodsForTravel,
                                            {0.0f, 0.0f},
                                            "Broken forest",
                                            arialFont));
    travelMenu.buttons.push_back(new Button(ButtonFunction::ChooseWebbyWoodsForTravel,
                                            {0.0f, 0.0f},
                                            "Haunted hallow",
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
    equipMenu.rectangle.setSize({1000.0f, 880.0f});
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
    equipMenu.parentMenu = &brotherMenu;
    brotherMenu.subMenus.push_back(equipMenu);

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
    positionMenu.parentMenu = &brotherMenu;
    brotherMenu.subMenus.push_back(positionMenu);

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
    Button* toggleWoodCrafterButton{new Button(ButtonFunction::ToggleRoleWoodCrafter, {0.0f, 0.0f}, "Toggle", arialFont)};
    toggleWoodCrafterButton->alignmentType = ButtonAlignmentType::VerticalListUpperRightBound;
    toggleWoodCrafterButton->rectangle.setSize(toggleButtonSize);
    toggleWoodCrafterButton->upperTextMargin = 2.0f;
    roleMenu.buttons.push_back(toggleWoodCrafterButton);
    Button* toggleSpellBeadOrbCrafterButton{new Button(ButtonFunction::ToggleRoleSpellBeadCrafter, {0.0f, 0.0f}, "Toggle", arialFont)};
    toggleSpellBeadOrbCrafterButton->alignmentType = ButtonAlignmentType::VerticalListUpperRightBound;
    toggleSpellBeadOrbCrafterButton->rectangle.setSize(toggleButtonSize);
    toggleSpellBeadOrbCrafterButton->upperTextMargin = 2.0f;
    roleMenu.buttons.push_back(toggleSpellBeadOrbCrafterButton);
    roleMenu.buttons.push_back(createNewCloseButton());
	roleMenu.linesTempText.setFont(arialFont);
	roleMenu.linesTempText.setCharacterSize(26);
	roleMenu.linesTempText.setFillColor(sf::Color::Blue);
    roleMenu.lineHeight = 60.0f;
    roleMenu.buttonRowHeight = 60.0f;
    roleMenu.tableColumnWidth = 270.0f;
    roleMenu.parentMenu = &brotherMenu;
    brotherMenu.subMenus.push_back(roleMenu);

    Menu statsMenu{};
    statsMenu.rectangle.setSize({900.0f, 850.0f});
    statsMenu.rectangle.setFillColor(sf::Color::Black);
	statsMenu.headline.setFont(arialFont);
    statsMenu.headline.setCharacterSize(30);
    statsMenu.headline.setFillColor(sf::Color::Blue);
    statsMenu.buttons.push_back(createNewCloseButton());
	statsMenu.linesTempText.setFont(arialFont);
	statsMenu.linesTempText.setCharacterSize(26);
	statsMenu.linesTempText.setFillColor(sf::Color::Blue);
    statsMenu.parentMenu = &brotherMenu;
    statsMenu.tableColumnWidth = 480.0f;
    brotherMenu.subMenus.push_back(statsMenu);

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
    skillsMenu.parentMenu = &brotherMenu;
    brotherMenu.subMenus.push_back(skillsMenu);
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
    inventoryMenu.headline.setFillColor(sf::Color::Yellow);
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
	inventoryMenu.linesTempText.setFillColor(sf::Color::Yellow);
    inventoryMenu.buttonColumnWidth = 275.0f;
    inventoryMenu.leftButtonMargin = 140.0f;
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem1));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem2));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem3));
    inventoryMenu.buttons.push_back(createNewEquipButton(ButtonFunction::EquipItem4));
    inventoryMenu.buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareSpellBeadOrbMenu() {
    spellBeadOrbMenu.rectangle.setSize({1400.0f, 1000.0f});
    spellBeadOrbMenu.rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    spellBeadOrbMenu.arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadRight->enabled = false;
    spellBeadOrbMenu.arrowHeads.push_back(arrowHeadRight);
    spellBeadOrbMenu.headline.setFont(arialFont);
    spellBeadOrbMenu.headline.setCharacterSize(30);
    spellBeadOrbMenu.headline.setFillColor(sf::Color::Green);
    spellBeadOrbMenu.headline.setString("Spell bead orb");
    
    spellBeadOrbMenu.scrollFrom  = 0;
    spellBeadOrbMenu.scrollUntil = 7;
    spellBeadOrbMenu.scrollLimit = 7;
    for (unsigned int i{0}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(&inventoryCardSprite)};
        inventoryCard->rectangle.setSize({110.0f, 150.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::SpellBeadOrb;
        inventoryCard->buttonFunction = ButtonFunction::EnqueueItemRecipeIntoCraftingDeque;
        spellBeadOrbMenu.inventoryCards.push_back(inventoryCard);
    }
    InventoryCard* inventoryCard1{new InventoryCard(&inventoryCardSprite)};
    inventoryCard1->rectangle.setSize({110.0f, 150.0f});
    inventoryCard1->textRenderMode = TextRenderMode::ScrollOverRectangle;
    inventoryCard1->buildingType = BuildingType::SpellBeadOrb;
    inventoryCard1->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
    inventoryCard1->auxiliaryReferenceIndex = 0;
    inventoryCard1->rectangle.setOutlineColor(sf::Color::Green);
    spellBeadOrbMenu.secondaryInventoryCards.push_back(inventoryCard1);
    for (unsigned int i{1}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(&inventoryCardSprite)};
        inventoryCard->rectangle.setSize({88.0f, 120.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::SpellBeadOrb;
        inventoryCard->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
        inventoryCard->auxiliaryReferenceIndex = i;
        spellBeadOrbMenu.secondaryInventoryCards.push_back(inventoryCard);
    }
    spellBeadOrbMenu.linesTempText.setFont(arialFont);
	spellBeadOrbMenu.linesTempText.setCharacterSize(26);
	spellBeadOrbMenu.linesTempText.setFillColor(sf::Color::Green);
    spellBeadOrbMenu.buttonColumnWidth = 275.0f;
    spellBeadOrbMenu.leftButtonMargin = 140.0f;
    spellBeadOrbMenu.topButtonMargin = 300.0f;
    spellBeadOrbMenu.topInventoryCardMargin = 400.0f;
    spellBeadOrbMenu.tableColumnWidth = 440.0f;
    spellBeadOrbMenu.inventoryCardGapWidth = 25.0f;
    Button* commitButton{new Button(ButtonFunction::CommitResourcesToConstruction, {0.0f, 0.0f}, "Commit", arialFont)};
    commitButton->rectangle.setSize({200.0f, commitButton->rectangle.getSize().y});
    spellBeadOrbMenu.buttons.push_back(commitButton);
    spellBeadOrbMenu.buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareWorkshopMenu() {
    workshopMenu.rectangle.setSize({1400.0f, 1000.0f});
    workshopMenu.rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    workshopMenu.arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, &arrowHeadSprite)};
    arrowHeadRight->enabled = false;
    workshopMenu.arrowHeads.push_back(arrowHeadRight);
    workshopMenu.headline.setFont(arialFont);
    workshopMenu.headline.setCharacterSize(30);
    workshopMenu.headline.setFillColor(sf::Color::Yellow);
    workshopMenu.headline.setString("Workshop");
    
    workshopMenu.scrollFrom  = 0;
    workshopMenu.scrollUntil = 7;
    workshopMenu.scrollLimit = 7;
    for (unsigned int i{0}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(&inventoryCardSprite)};
        inventoryCard->rectangle.setSize({110.0f, 150.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::Workshop;
        inventoryCard->buttonFunction = ButtonFunction::EnqueueItemRecipeIntoCraftingDeque;
        workshopMenu.inventoryCards.push_back(inventoryCard);
    }
    InventoryCard* inventoryCard1{new InventoryCard(&inventoryCardSprite)};
    inventoryCard1->rectangle.setSize({110.0f, 150.0f});
    inventoryCard1->textRenderMode = TextRenderMode::ScrollOverRectangle;
    inventoryCard1->buildingType = BuildingType::Workshop;
    inventoryCard1->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
    inventoryCard1->auxiliaryReferenceIndex = 0;
    inventoryCard1->rectangle.setOutlineColor(sf::Color::Yellow);
    workshopMenu.secondaryInventoryCards.push_back(inventoryCard1);
    for (unsigned int i{1}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(&inventoryCardSprite)};
        inventoryCard->rectangle.setSize({88.0f, 120.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::Workshop;
        inventoryCard->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
        inventoryCard->auxiliaryReferenceIndex = i;
        workshopMenu.secondaryInventoryCards.push_back(inventoryCard);
    }
    workshopMenu.linesTempText.setFont(arialFont);
	workshopMenu.linesTempText.setCharacterSize(26);
	workshopMenu.linesTempText.setFillColor(sf::Color::Yellow);
    workshopMenu.buttonColumnWidth = 275.0f;
    workshopMenu.leftButtonMargin = 140.0f;
    workshopMenu.topButtonMargin = 300.0f;
    workshopMenu.topInventoryCardMargin = 400.0f;
    workshopMenu.tableColumnWidth = 440.0f;
    workshopMenu.inventoryCardGapWidth = 25.0f;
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