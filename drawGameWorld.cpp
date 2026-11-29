#include "C_Engine.hpp"

void C_Engine::drawGameWorld() {
    window.setView(gameWorldView);
    gameWorldView.setCenter((float)playerPosition, (float)400);
    drawLevelBackground();
    drawInteractibleDoodads();
    drawUnits();
    drawSpellOrbs();
    window.setView(foregroundView);
    foregroundView.setCenter((float)(playerPosition * 2), (float)400);
    drawLevelForeground();
};

void C_Engine::drawLevelBackground() {
    int xBounds{Atlas::spriteBounds.at(SpriteName::DirtRoadInTheWoods).width};
    for (int i {playerPosition / xBounds - 3}; i < playerPosition / xBounds + 3; i++) {
        int x{i * xBounds};
        dirtRoadInTheWoodsSprite.setPosition((float)x, -310.0f);
        window.draw(dirtRoadInTheWoodsSprite);
    }
    if (currentLocation == TravelLocation::Campsite)
        window.draw(campsiteBackgroundSprite);
    for (std::vector<int>::iterator it{backgroundTreePositions.begin()}; it != backgroundTreePositions.end(); it++) {
        treeSprite.setPosition((float)(*it - Atlas::spriteBounds.at(SpriteName::Tree).width / 2), 0.0f);
        if (std::abs(gameWorldView.getCenter().x - *it) < xRenderBoundary)
            window.draw(treeSprite);
    }
}

void C_Engine::drawInteractibleDoodads() {
    for (std::vector<InteractibleDoodad*>::iterator it{interactibleDoodads.begin()}; it != interactibleDoodads.end(); it++)
        drawInteractibleDoodad(*it);
};

void C_Engine:: drawInteractibleDoodad(InteractibleDoodad* _id) {
    switch (_id->interactibleDoodadType) {
        case InteractibleDoodadType::Bush:
            bushSprite.setPosition((float)(_id->position - Atlas::spriteBounds.at(SpriteName::Bush).width / 2), 280);
            window.draw(bushSprite);
            break;
        case InteractibleDoodadType::Log:
            logSprite.setPosition((float)(_id->position - Atlas::spriteBounds.at(SpriteName::Log).width / 2), 390);
            window.draw(logSprite);
            break;
        default:
            std::cout << "ERROR in C_Engine::drawGameWorld.cpp on line #" << __LINE__ << ". Unknown InteractibleDoodadType!" << std::endl;
            break;
    }
};

void C_Engine::drawUnits() {
    drawGoblins();
    drawKnight();
    drawWorker();
    drawSquire();
};

void C_Engine::drawGoblins() {
    for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
        drawGoblin(*it);
    }
};

void C_Engine::drawGoblin(Goblin* _goblin) {
    int xOffset{0};
    switch (_goblin->activeOrder) {
        case OrderType::Patrol:
            xOffset =   0;
            break;
        case OrderType::Charge:
            xOffset = 160;
            break;
        case OrderType::Swing:
            xOffset = 320;
            break;
        case OrderType::None:
            if (_goblin->hp == 0)
                xOffset = 480;
            break;
        default:
            std::cout << "ERROR in C_Engine.cpp::drawGoblin() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_goblin->facingRight)
        goblinSprite.setTextureRect({xOffset,   0, Atlas::spriteBounds.at(SpriteName::Goblin).width, Atlas::spriteBounds.at(SpriteName::Goblin).height});
    else
        goblinSprite.setTextureRect({xOffset, 220, Atlas::spriteBounds.at(SpriteName::Goblin).width, Atlas::spriteBounds.at(SpriteName::Goblin).height});
    goblinSprite.setPosition((float)(_goblin->position - 80), 360.0f);
    if (   _goblin->hp > 0
        && _goblin->hp < _goblin->maxHp)
        goblinSprite.setColor({(sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 0.5f)),
                               (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 1.0f)),
                               (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 1.0f)),
                                           255});
    else
        goblinSprite.setColor(sf::Color::White);
    window.draw(goblinSprite);
    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(_goblin->position) + ")");
        debugText.setPosition((float)(_goblin->position - 50), 600.0f);
        window.draw(debugText);
    }
};

void C_Engine::drawKnight() {
    int yOffset{0};
    if (knight->activeOrder == OrderType::Swing)
        yOffset = 295;
    if (knight->facingRight)
        knightSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::Knight).width, yOffset, Atlas::spriteBounds.at(SpriteName::Knight).width, Atlas::spriteBounds.at(SpriteName::Knight).height});
    else
        knightSprite.setTextureRect({                                               0, yOffset, Atlas::spriteBounds.at(SpriteName::Knight).width, Atlas::spriteBounds.at(SpriteName::Knight).height});
    knightSprite.setPosition((float)(knight->position - 130), 300.0f);
    knightSprite.setColor({(sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(knight->hp, knight->maxHp) * 1.25f)),
                           (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(knight->hp, knight->maxHp) * 2.50f)),
                           (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(knight->hp, knight->maxHp) * 2.50f)),
                                       255});
    window.draw(knightSprite);
    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(knight->position) + ")");
        debugText.setPosition((float)(knight->position - 50), 600.0f);
        window.draw(debugText);
    }
}

void C_Engine::drawWorker() {
    int yOffset{0};
    if (   worker->activeOrder == OrderType::Swing
        || worker->activeOrder == OrderType::Harvest)
        yOffset = 295;
    if (worker->facingRight)
        workerSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::Worker).width, yOffset, Atlas::spriteBounds.at(SpriteName::Worker).width, Atlas::spriteBounds.at(SpriteName::Worker).height});
    else
        workerSprite.setTextureRect({                                               0, yOffset, Atlas::spriteBounds.at(SpriteName::Worker).width, Atlas::spriteBounds.at(SpriteName::Worker).height});
    workerSprite.setPosition((float)(worker->position - 130), 300.0f);
    workerSprite.setColor({(sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(worker->hp, worker->maxHp) * 1.25f)),
                           (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(worker->hp, worker->maxHp) * 2.50f)),
                           (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(worker->hp, worker->maxHp) * 2.50f)),
                                       255});
    window.draw(workerSprite);
    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(worker->position) + ")");
        debugText.setPosition((float)(worker->position - 50), 600.0f);
        window.draw(debugText);
    }
}

void C_Engine::drawSquire() {
    if (playerFacingRight)
        squireSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::Squire).width, 0, Atlas::spriteBounds.at(SpriteName::Squire).width, Atlas::spriteBounds.at(SpriteName::Squire).height});
    else
        squireSprite.setTextureRect({                                               0, 0, Atlas::spriteBounds.at(SpriteName::Squire).width, Atlas::spriteBounds.at(SpriteName::Squire).height});
    squireSprite.setPosition((float)(playerPosition - 130), 300.0f);
    window.draw(squireSprite);
    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(playerPosition) + ")");
        debugText.setPosition((float)(playerPosition - 50), 600.0f);
        window.draw(debugText);
    }
}

void C_Engine::drawSpellOrbs() {
    for (unsigned int i{0}; i < spellOrbs.size(); i++)
        if (   spellOrbs.at(i) != NULL
            && spellOrbs.at(i)->timeAlive > 0.1f)
            drawSpellOrb(spellOrbs.at(i));
};

void C_Engine::drawSpellOrb(SpellOrb* _orb) {
    sf::CircleShape circleShape{};
    circleShape.setFillColor(sf::Color::Green);
    int pulseNumber{(int)(_orb->timeToLive * 10.0f) % 4};
    if (   pulseNumber == 0
        || pulseNumber == 1) {
        circleShape.setOutlineColor(sf::Color::White);
        circleShape.setOutlineThickness(3);
    }
    circleShape.setRadius(20.0f);
    circleShape.setPosition(_orb->position);
    circleShape.setOrigin(10.0f,10.0f);
    window.draw(circleShape);
};

void C_Engine::drawLevelForeground() {
    treeSprite.setScale(1.7f, 1.7f);
    treeSprite.setColor({255, 255, 255, 150});
    for (std::vector<int>::iterator it{foregroundTreePositions.begin()}; it != foregroundTreePositions.end(); it++) {
        if (   *it == 0
            && currentLocation == TravelLocation::Campsite)
            continue;
        treeSprite.setPosition((float)(*it - Atlas::spriteBounds.at(SpriteName::Tree).width / 2), 500.0f);
        if (std::abs(foregroundView.getCenter().x - *it) < xRenderBoundary)
            window.draw(treeSprite);
    }
    window.draw(treeSprite);
    treeSprite.setScale(1.0f, 1.0f);
    treeSprite.setColor({255, 255, 255, 255});
};

int C_Engine::calculateMissingHealthPercentile(const int& _hp, const int& _maxHp) {
    int missingHp{_maxHp - _hp};
    return (missingHp * 100) / _maxHp;
};