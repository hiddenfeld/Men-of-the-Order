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
    
    clearLevel();
    currentLocation = TravelLocation::Woods;
    generateForestLevel();
    spawnNewPlayer();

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
    woodenHatchetSprite.setTexture(Atlas::textures.at(SpriteName::WoodenHatchet));
    woodenHatchetSprite.setOrigin(34.0f, 104.f);
    woodenShieldSprite.setTexture(Atlas::textures.at(SpriteName::WoodenShield));
    woodenShieldSprite.setOrigin(46.0f, 60.0f);
    woodenSickleSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSickle));
    woodenSickleSprite.setOrigin(40.0f, 68.0f);
    woodenSwordSprite.setTexture(Atlas::textures.at(SpriteName::WoodenSword));
    woodenSwordSprite.setOrigin(43.0f, 100.0f);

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

std::vector<Goblin*>* C_Engine::getGoblins() {
    return &goblins;
};

I_Unit* C_Engine::getProtector() {
    return protector;
};

I_Unit* C_Engine::getHarvester() {
    return harvester;
};

std::vector<InteractibleDoodad*>* C_Engine::getInteractibleDoodads() {
    return &interactibleDoodads;
};

void C_Engine::acknowledgeHarvest(InteractibleDoodad* _interactibleDoodad, const int& _amount) {
    switch (_interactibleDoodad->resourceType) {
        case ResourceType::Wood:
            playerWood += _amount;
            SoundManager::playSound({SoundOrigin::Harvester, SoundReason::HarvestWood}, 0.0f);
            break;
        case ResourceType::Herbs:
            playerHerbs += _amount;
            SoundManager::playSound({SoundOrigin::Harvester, SoundReason::HarvestHerbs}, 0.0f);
            break;
        default:
            std::cout << "ERROR in C_Engine::acknowledgeHarvest on line #" << __LINE__ << ". Unknown resourceType." << std::endl;
            break;
    };
    _interactibleDoodad->remainingHarvestAmount -= 100;
};

void C_Engine::spawnNewPlayer() {
    playerFacingRight = false;
    playerPosition = 0;
    Shield* shield1{new Shield(32, 1)};
    inventory.push_back(shield1);
    Shield* shield2{new Shield(28, 1)};
    inventory.push_back(shield2);
    Shield* shield3{new Shield(25, 1)};
    inventory.push_back(shield3);
    Sword* sword{new Sword(20, 1)};
    inventory.push_back(sword);
    Hatchet* hatchet{new Hatchet(10)};
    inventory.push_back(hatchet);
    Sickle* sickle{new Sickle(10)};
    inventory.push_back(sickle);
    protector = new Brother(this, "Hugo", BrotherRole::Protector, 0, 250, false, 8, 8, OrderType::ProtectFront, 110, 600, NULL, 1.0f, 2.0f, 1, 40, 2.0f, 40, 2.5f, 10);
    marry(protector, sword);
    marry(protector, shield1);
    harvester = new Brother(this, "Dante", BrotherRole::Harvester, 0, 300, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 0, 2.0f, 40, 2.5f, 10);
    marry(harvester, hatchet);
    marry(harvester, shield2);
};

void C_Engine::spawnPlayerIntoLevel() {
    playerFacingRight = false;
    playerPosition = 0;
    protector->activeOrder = OrderType::ProtectFront;
    protector->attackTarget = NULL;
    protector->position = 0;
    harvester->activeOrder = OrderType::Follow;
    harvester->attackTarget = NULL;
    harvester->harvestTarget = NULL;
    harvester->position = 0;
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