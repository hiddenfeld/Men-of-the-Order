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

    dirtRoadInTheWoodsSpritesheet.loadFromFile("spritesheets/dirtRoadInTheWoods.jpg");
    dirtRoadInTheWoodsSprite.setTexture(dirtRoadInTheWoodsSpritesheet);
    goblinSpritesheet.loadFromFile("spritesheets/goblin.png");
    goblinSprite.setTexture(goblinSpritesheet);
    protectorSpritesheet.loadFromFile("spritesheets/protector.png");
    protectorSprite.setTexture(protectorSpritesheet);
    cursorSpritesheet.loadFromFile("spritesheets/cursor.png");
    cursorSprite.setTexture(cursorSpritesheet);
    bushSpritesheet.loadFromFile("spritesheets/bush.png");
    bushSprite.setTexture(bushSpritesheet);
    logSpritesheet.loadFromFile("spritesheets/log.png");
    logSprite.setTexture(logSpritesheet);
    treeSpritesheet.loadFromFile("spritesheets/tree.png");
    treeSprite.setTexture(treeSpritesheet);
    squireSpritesheet.loadFromFile("spritesheets/squire.png");
    squireSprite.setTexture(squireSpritesheet);
    squireSprite.setTextureRect({0, 0, 260, 295});
    harvesterSpritesheet.loadFromFile("spritesheets/harvester.png");
    harvesterSprite.setTexture(harvesterSpritesheet);
    campsiteBackgroundSpritesheet.loadFromFile("spritesheets/campsite.jpg");
    campsiteBackgroundSprite.setTexture(campsiteBackgroundSpritesheet);
    campsiteBackgroundSprite.setPosition(-1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).width  / 2.0f),
                                         -1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).height / 2.0f) + 548.0f);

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
    protector = new Brother(BrotherRole::Protector, 0, 250, false, 8, 10, OrderType::ProtectFront, 110, 600, NULL, 1.0f, 2.0f, 2, 40, 2.0f, 40, 2.5f, 10);
    harvester = new Brother(BrotherRole::Harvester, 0, 300, false, 3,  4, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 0, 2.0f, 40, 2.5f, 10);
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