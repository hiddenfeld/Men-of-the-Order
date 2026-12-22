#include "C_Engine.hpp"

void C_Engine::drawGameWorld() {
    window.setView(gameWorldView);
    gameWorldView.setCenter(playerPosition);
    drawLevelBackground();
    drawBuildings();
    drawInteractibleDoodads();
    drawUnits();
    drawArrows();
    drawSpellOrbs();
    drawEMPs();
    drawExplosions();
    window.setView(foregroundView);
    foregroundView.setCenter({playerPosition.x * 2.0f, playerPosition.y});
    drawLevelForeground();
};

void C_Engine::drawLevelBackground() {
    int xBounds{Atlas::spriteBounds.at(SpriteName::DirtRoadInTheWoods).size.x};
    for (int i {(int)playerPosition.x / xBounds - 3}; i < (int)playerPosition.x / xBounds + 3; i++) {
        int x{i * xBounds};
        if (   currentLocation == TravelLocation::Campsite
            || currentLocation == TravelLocation::EasyWoods
            || currentLocation == TravelLocation::HarderWoods)
        {
            dirtRoadInTheWoodsSprite->setPosition({(float)x, -310.0f});
            window.draw(*dirtRoadInTheWoodsSprite);
        } else if (   currentLocation == TravelLocation::WebbyWoods
                   || currentLocation == TravelLocation::HarderWebbyWoods)
        {
            dirtRoadInTheDarkWoodsSprite->setPosition({(float)x, -310.0f});
            window.draw(*dirtRoadInTheDarkWoodsSprite);
        }
    }
    if (currentLocation == TravelLocation::Campsite)
        window.draw(*campsiteBackgroundSprite);
    for (std::vector<int>::iterator it{backgroundTreePositions.begin()}; it != backgroundTreePositions.end(); it++) {
        treeSprite->setPosition({(float)(*it - Atlas::spriteBounds.at(SpriteName::Tree).size.x / 2), 0.0f});
        if (std::abs(gameWorldView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*treeSprite);
    }
    for (std::vector<int>::iterator it{backgroundDeadTreePositions.begin()}; it != backgroundDeadTreePositions.end(); it++) {
        deadTreeSprite->setPosition({(float)*it, 150.0f});
        if (std::abs(gameWorldView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*deadTreeSprite);
    }
}

void C_Engine::drawBuildings() {
    if (currentLocation == TravelLocation::Campsite) {
        if (workshop->level > 0) {
            workshopSprite->setTextureRect({{Atlas::spriteBounds.at(SpriteName::Workshop).size.x, 0}, Atlas::spriteBounds.at(SpriteName::Workshop).size});
            workshopSprite->setPosition(workshop->position);
            window.draw(*workshopSprite);
        } else if (   workshop->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || workshop->constructionPoints > 0)
        {
            workshopSprite->setTextureRect(Atlas::spriteBounds.at(SpriteName::Workshop));
            workshopSprite->setPosition(workshop->position);
            window.draw(*workshopSprite);
        }
        if (spellBeadOrb->level > 0) {
            spellBeadOrbSprite->setTextureRect({{Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).size.x, 0}, Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).size});
            spellBeadOrbSprite->setPosition(spellBeadOrb->position);
            window.draw(*spellBeadOrbSprite);
        } else if (   spellBeadOrb->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || spellBeadOrb->constructionPoints > 0)
        {
            spellBeadOrbSprite->setTextureRect(Atlas::spriteBounds.at(SpriteName::SpellBeadOrb));
            spellBeadOrbSprite->setPosition(spellBeadOrb->position);
            window.draw(*spellBeadOrbSprite);
        }
    }
};

void C_Engine::drawInteractibleDoodads() {
    for (std::vector<InteractibleDoodad*>::iterator it{interactibleDoodads.begin()}; it != interactibleDoodads.end(); it++)
        drawInteractibleDoodad(*it);
};

void C_Engine:: drawInteractibleDoodad(InteractibleDoodad* _id) {
    if (calculateDistance(_id->position, playerPosition) > renderDistanceBoundary)
        return;
    switch (_id->interactibleDoodadType) {
        case InteractibleDoodadType::Bush: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::Bush).size.x * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::Bush).size.x;
            bushSprite->setPosition({(float)(_id->position.x - Atlas::spriteBounds.at(SpriteName::Bush).size.x / 2), 280.0f});
            bushSprite->setTextureRect({{xOffset, 0}, Atlas::spriteBounds.at(SpriteName::Bush).size});
            window.draw(*bushSprite);
            break;}
        case InteractibleDoodadType::WebbedTree: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::WebbedTree).size.x * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::WebbedTree).size.x;
            webbedTreeSprite->setPosition(_id->position);
            webbedTreeSprite->setTextureRect({{xOffset, 0}, Atlas::spriteBounds.at(SpriteName::WebbedTree).size});
            window.draw(*webbedTreeSprite);
            break;}
        case InteractibleDoodadType::Log: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::Log).size.x * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::Log).size.x;
            logSprite->setPosition({(float)(_id->position.x - Atlas::spriteBounds.at(SpriteName::Log).size.x / 2), 390.0f});
            logSprite->setTextureRect({{xOffset, 0}, Atlas::spriteBounds.at(SpriteName::Log).size});
            window.draw(*logSprite);
            break;}
        case InteractibleDoodadType::ShadeLog: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::ShadeLog).size.x * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::ShadeLog).size.x;
            shadeLogSprite->setPosition(_id->position);
            shadeLogSprite->setTextureRect({{xOffset, 0}, Atlas::spriteBounds.at(SpriteName::ShadeLog).size});
            window.draw(*shadeLogSprite);
            break;}
        default:
            std::cout << "ERROR in C_Engine::drawGameWorld.cpp on line #" << __LINE__ << ". Unknown InteractibleDoodadType!" << std::endl;
            break;
    }
};

void C_Engine::drawUnits() {
    drawGoblins();
    drawBrothers();
    drawSquire();
    drawSpiders();
    drawWebbings();
};

void C_Engine::drawGoblins() {
    for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end(); it++) {
        drawGoblinMage(*it);
    }
    for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
        drawGoblin(*it);
    }
};

void C_Engine::drawGoblinMage(GoblinMage* _goblinMage) {
    if (calculateDistance(_goblinMage->position, playerPosition) > renderDistanceBoundary)
        return;
    drawMonsterHealthBar(_goblinMage);
    int xOffset{0};
    switch (_goblinMage->activeOrder) {
        case OrderType::Patrol:
            xOffset =   0;
            break;
        case OrderType::Kite:
            xOffset = 160;
            break;
        case OrderType::SwingWeapon:
            xOffset = 320;
            break;
        case OrderType::NONE:
            if (_goblinMage->hp == 0)
                xOffset = 480;
            break;
        default:
            std::cout << "ERROR in C_Engine.cpp::drawGoblinMage() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_goblinMage->facingRight)
        goblinMageSprite->setTextureRect({{xOffset,   0}, Atlas::spriteBounds.at(SpriteName::GoblinMage).size});
    else
        goblinMageSprite->setTextureRect({{xOffset, 220}, Atlas::spriteBounds.at(SpriteName::GoblinMage).size});
    goblinMageSprite->setPosition({_goblinMage->position.x + _goblinMage->groupIndex * 4.0f, 470.0f + _goblinMage->groupIndex * 12.0f});
    if (   _goblinMage->hp > 0
        && _goblinMage->hp < _goblinMage->maxHp)
        goblinMageSprite->setColor({(uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 0.5f)),
                                    (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 1.0f)),
                                    (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 1.0f)),
                                    (uint8_t)255});
    else
        goblinMageSprite->setColor(sf::Color::White);
    window.draw(*goblinMageSprite);
    if (debugModeEnabled)
        drawPositionAndOrderBelow(_goblinMage);
};

void C_Engine::drawGoblin(Goblin* _goblin) {
    if (calculateDistance(_goblin->position, playerPosition) > renderDistanceBoundary)
        return;
    drawMonsterHealthBar(_goblin);
    int xOffset{0};
    switch (_goblin->activeOrder) {
        case OrderType::Patrol:
            xOffset =   0;
            break;
        case OrderType::Charge:
            xOffset = 160;
            break;
        case OrderType::SwingWeapon:
            xOffset = 320;
            break;
        case OrderType::NONE:
            if (_goblin->hp == 0)
                xOffset = 480;
            break;
        default:
            std::cout << "ERROR in C_Engine.cpp::drawGoblin() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_goblin->facingRight)
        goblinSprite->setTextureRect({{xOffset,   0}, Atlas::spriteBounds.at(SpriteName::Goblin).size});
    else
        goblinSprite->setTextureRect({{xOffset, 220}, Atlas::spriteBounds.at(SpriteName::Goblin).size});
    goblinSprite->setPosition({_goblin->position.x + _goblin->groupIndex * 4.0f, 470.0f + _goblin->groupIndex * 12.0f});
    if (   _goblin->hp > 0
        && _goblin->hp < _goblin->maxHp)
        goblinSprite->setColor({(uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 0.5f)),
                                (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 1.0f)),
                                (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_goblin->hp, _goblin->maxHp) * 1.0f)),
                                (uint8_t)255});
    else
        goblinSprite->setColor(sf::Color::White);
    window.draw(*goblinSprite);
    if (debugModeEnabled)
        drawPositionAndOrderBelow(_goblin);
};

void C_Engine::drawSpiders() {
    for (std::vector<CursingDevil*>::iterator it{cursingDevils.begin()}; it != cursingDevils.end(); it++)
        drawCursingDevil(*it);
    for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end(); it++)
        drawWebbingDevil(*it, sf::Color::Red);
    for (std::vector<WebbingDevil*>::iterator it{eightLeggedDevils.begin()}; it != eightLeggedDevils.end(); it++)
        drawWebbingDevil(*it, sf::Color::Yellow);
};

void C_Engine::drawCursingDevil(CursingDevil* _cursingDevil) {
    if (calculateDistance(_cursingDevil->position, playerPosition) > renderDistanceBoundary)
        return;
    drawMonsterHealthBar(_cursingDevil);
    int xOffset{0};
    float xCoordinateOffset{_cursingDevil->groupIndex * 4.0f};
    float yCoordinateOffset{_cursingDevil->groupIndex * 8.0f};
    switch (_cursingDevil->activeOrder) {
        case OrderType::Spawn:
        case OrderType::SwingWeapon:
            xOffset =   0;
            break;
        case OrderType::Patrol:
        case OrderType::Kite:
        case OrderType::Charge:
        case OrderType::Swerve:
            xOffset = 270;
            break;
        case OrderType::NONE:
            if (_cursingDevil->hp == 0)
                xOffset = 810;
            break;
        default:
            std::cout << "ERROR in C_Engine - drawGameWorld.cpp->C_Engine.cpp::drawCursingDevil() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_cursingDevil->facingRight)
        cursingDevilSprite->setScale({-1.2f, 1.2f});
    else 
        cursingDevilSprite->setScale({ 1.2f, 1.2f});
    cursingDevilSprite->setTextureRect({{xOffset,   0}, Atlas::spriteBounds.at(SpriteName::CursingDevil).size});
    cursingDevilSprite->setPosition({_cursingDevil->position.x + xCoordinateOffset, _cursingDevil->position.y + yCoordinateOffset});
    if (   _cursingDevil->hp > 0
        && _cursingDevil->hp < _cursingDevil->maxHp)
        cursingDevilSprite->setColor({(uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_cursingDevil->hp, _cursingDevil->maxHp) * 0.5f)),
                                      (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_cursingDevil->hp, _cursingDevil->maxHp) * 1.0f)),
                                      (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_cursingDevil->hp, _cursingDevil->maxHp) * 1.0f)),
                                      (uint8_t)255});
    else
        cursingDevilSprite->setColor(sf::Color::White);
    window.draw(*cursingDevilSprite);
    if (debugModeEnabled)
        drawPositionAndOrderBelow(_cursingDevil);
};

void C_Engine::drawWebbingDevil(WebbingDevil* _webbingDevil, const sf::Color& _color) {
    if (calculateDistance(_webbingDevil->position, playerPosition) > renderDistanceBoundary)
        return;
    drawMonsterHealthBar(_webbingDevil);
    int xOffset{0};
    float xCoordinateOffset{_webbingDevil->groupIndex * 4.0f};
    float yCoordinateOffset{_webbingDevil->position.y + _webbingDevil->groupIndex * 8.0f};
    switch (_webbingDevil->activeOrder) {
        case OrderType::Spawn:
            xOffset +=   0;
            break;
        case OrderType::Patrol:
        case OrderType::Charge:
        case OrderType::Kite:
            xOffset += 270;
            break;
        case OrderType::SwingWeapon:
            xOffset += 520;
            break;
        case OrderType::NONE:
            if (_webbingDevil->hp == 0) {
                xOffset += 810;
                yCoordinateOffset += 50.0f;
            }
            break;
        default:
            std::cout << "ERROR in C_Engine - drawGameWorld.cpp->C_Engine.cpp::drawWebbingDevil() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_webbingDevil->activeOrder == OrderType::Spawn) {
        yCoordinateOffset -= (520.0f + (float)Atlas::spriteBounds.at(SpriteName::WebbingDevil).size.y * 1.5f)
                        * (_webbingDevil->spawnCountdown / _webbingDevil->spawnSpeed);
        sf::RectangleShape rectangle;
        rectangle.setFillColor(sf::Color::White);
        rectangle.setPosition({_webbingDevil->position.x + xCoordinateOffset - 2.0f, -700.0f});
        rectangle.setSize({3.0f, 700.0f + yCoordinateOffset});
        window.draw(rectangle);
    }
    if (_webbingDevil->facingRight)
        webbingDevilSprite->setScale({-1.2f, 1.2f});
    else 
        webbingDevilSprite->setScale({ 1.2f, 1.2f});
    webbingDevilSprite->setTextureRect({{xOffset,   0}, Atlas::spriteBounds.at(SpriteName::WebbingDevil).size});
    webbingDevilSprite->setPosition({_webbingDevil->position.x + xCoordinateOffset, yCoordinateOffset});
    if (   _webbingDevil->hp > 0
        && _webbingDevil->hp < _webbingDevil->maxHp)
        webbingDevilSprite->setColor({(uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_webbingDevil->hp, _webbingDevil->maxHp) * 0.5f)),
                                      (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_webbingDevil->hp, _webbingDevil->maxHp) * 1.0f)),
                                      (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_webbingDevil->hp, _webbingDevil->maxHp) * 1.0f)),
                                      (uint8_t)255});
    else
        webbingDevilSprite->setColor(sf::Color::White);
    webbingDevilSprite->setTexture(Atlas::textures.at(SpriteName::WebbingDevil));
    window.draw(*webbingDevilSprite);
    webbingDevilSprite->setTexture(Atlas::textureOverlays.at(SpriteName::WebbingDevil));
    webbingDevilSprite->setColor(_color);
    window.draw(*webbingDevilSprite);
    if (debugModeEnabled)
        drawPositionAndOrderBelow(_webbingDevil);
};

void C_Engine::drawWebbings() {
    for (unsigned int i{0}; i < webbings.size(); i++)
        drawWebbing(webbings.at(i));
};

void C_Engine::drawWebbing(Webbing* _webbing) {
    if (calculateDistance(_webbing->position, playerPosition) > renderDistanceBoundary)
        return;
    drawMonsterHealthBar(_webbing);
    webbingSprite->setPosition({(float)_webbing->position.x, 630.0f});
    if (_webbing->hp > 0)
        webbingSprite->setTextureRect(Atlas::renderPoseIntRects.at(SpriteName::Webbing).at(RenderPose::Idle));
    else 
        webbingSprite->setTextureRect(Atlas::renderPoseIntRects.at(SpriteName::Webbing).at(RenderPose::LayDead));
    window.draw(*webbingSprite);
};

void C_Engine::drawArrows() {
    for (unsigned int i{0}; i < arrows.size(); i++)
        if (arrows.at(i) != NULL)
            drawArrow(arrows.at(i));
};

void C_Engine::drawArrow(Arrow* _arrow) {
    arrowSprite->setPosition(_arrow->position);
    arrowSprite->setScale({1.0f, 1.0f});
    arrowSprite->setRotation(sf::degrees(calculateRotation(_arrow->movement)));
    window.draw(*arrowSprite);
};

void C_Engine::drawSpellOrbs() {
    for (unsigned int i{0}; i < spellOrbs.size(); i++)
        if (   spellOrbs.at(i) != NULL
            && spellOrbs.at(i)->timeAlive > 0.1f)
            drawSpellOrb(spellOrbs.at(i));
};

void C_Engine::drawSpellOrb(SpellOrb* _orb) {
    sf::CircleShape circleShape{};
    if (_orb->type == SpellOrbType::Heal) {
        circleShape.setFillColor(sf::Color::Green);
        circleShape.setRadius(20.0f);
    } else if (_orb->type == SpellOrbType::Damage) {
        circleShape.setFillColor(sf::Color::Cyan);
        circleShape.setRadius(20.0f);
    } else if (_orb->type == SpellOrbType::Fireball) {
        circleShape.setFillColor(sf::Color::Red);
        circleShape.setRadius(30.0f);
    }
    int pulseNumber{(int)(_orb->timeToLive * 10.0f) % 4};
    if (   pulseNumber == 0
        || pulseNumber == 1) {
        if (_orb->type == SpellOrbType::Heal)
            circleShape.setOutlineColor(sf::Color::White);
        else if (_orb->type == SpellOrbType::Damage)
            circleShape.setOutlineColor(sf::Color::Blue);
        else if (_orb->type == SpellOrbType::Fireball)
            circleShape.setOutlineColor(sf::Color::Yellow);
        circleShape.setOutlineThickness(3);
    }
    circleShape.setPosition(_orb->position);
    circleShape.setOrigin({10.0f,10.0f});
    window.draw(circleShape);
};

void C_Engine::drawEMPs() {
    for (unsigned int i{0}; i < emps.size(); i++)
        if (emps.at(i) != NULL)
            drawEMP(emps.at(i));
};

void C_Engine::drawEMP(EarieMagicPulse* _emp) {
    sf::CircleShape circleShape{};
    if (_emp->force == Force::MenOfTheOrder)
        circleShape.setOutlineColor(sf::Color::Blue);
    else
        circleShape.setOutlineColor(sf::Color::Red);
    circleShape.setOutlineThickness(10.0f);
    circleShape.setFillColor({155, 155, 255, 25});
    circleShape.setOrigin({_emp->radius,_emp->radius});
    circleShape.setRadius(_emp->radius);
    circleShape.setPosition(_emp->position);
    circleShape.setPointCount(100);
    window.draw(circleShape);
};

void C_Engine::drawExplosions() {
    for (unsigned int i{0}; i < explosions.size(); i++)
        if (explosions.at(i) != NULL)
            drawExplosion(explosions.at(i));
};

void C_Engine::drawExplosion(Explosion* _explosion) {
    sf::CircleShape circleShape{};
    circleShape.setOutlineColor(sf::Color::Red);
    circleShape.setOutlineThickness(10.0f);
    circleShape.setFillColor({255, 155, 55, 175});
    circleShape.setOrigin({_explosion->radius,_explosion->radius});
    circleShape.setRadius(_explosion->radius);
    circleShape.setPosition(_explosion->position);
    circleShape.setPointCount(40);
    window.draw(circleShape);
};

void C_Engine::drawLevelForeground() {
    treeSprite->setScale({1.7f, 1.7f});
    treeSprite->setColor({255, 255, 255, 150});
    for (std::vector<int>::iterator it{foregroundTreePositions.begin()}; it != foregroundTreePositions.end(); it++) {
        if (   *it == 0
            && currentLocation == TravelLocation::Campsite)
            continue;
        treeSprite->setPosition({(float)(*it - Atlas::spriteBounds.at(SpriteName::Tree).size.x / 2), 500.0f});
        if (std::abs(foregroundView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*treeSprite);
    }
    treeSprite->setScale({1.0f, 1.0f});
    treeSprite->setColor({255, 255, 255, 255});

    deadTreeSprite->setScale({1.7f, 1.7f});
    deadTreeSprite->setColor({255, 255, 255, 150});
    for (std::vector<int>::iterator it{foregroundDeadTreePositions.begin()}; it != foregroundDeadTreePositions.end(); it++) {
        if (   *it == 0
            && currentLocation == TravelLocation::Campsite)
            continue;
        deadTreeSprite->setPosition({(float)*it, 800.0f});
        if (std::abs(foregroundView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*deadTreeSprite);
    }
    deadTreeSprite->setScale({1.0f, 1.0f});
    deadTreeSprite->setColor({255, 255, 255, 255});
};

int C_Engine::calculateMissingHealthPercentile(const int& _hp, const int& _maxHp) {
    int missingHp{_maxHp - _hp};
    return (missingHp * 100) / _maxHp;
};

void C_Engine::drawHealthBar(const sf::Vector2f& _position, const int& _heightIndex, const int& _value, const int& _maxValue, const sf::Color& _color, const sf::Color& _backGroundColor) {
    sf::RectangleShape healthBarRectangle;
    healthBarRectangle.setSize({80.0f, 20.0f});
    healthBarRectangle.setOrigin({40.0f, 10.0f});
    healthBarRectangle.setPosition({_position.x, _position.y + 180.0f + 20.0f * _heightIndex});
    healthBarRectangle.setFillColor(_backGroundColor);
    healthBarRectangle.setOutlineThickness(4);
    healthBarRectangle.setOutlineColor(sf::Color::Black);
    window.draw(healthBarRectangle);
    healthBarRectangle.setSize({80.0f * ((float)_value / (float)_maxValue), 20.0f});
    healthBarRectangle.setPosition({_position.x, _position.y + 180.0f + 20.0f * _heightIndex});
    healthBarRectangle.setFillColor(_color);
    healthBarRectangle.setOutlineThickness(0);
    window.draw(healthBarRectangle);
};

void C_Engine::drawMonsterHealthBar(I_Attackable* _monster) {
    if (   _monster == NULL
        || _monster->hp == 0)
        return;
    drawHealthBar(_monster->position, (int)_monster->groupIndex, _monster->hp, _monster->maxHp, Atlas::monsterHealthBarColor, Atlas::monsterHealthBarBackgroundColor);
};

void C_Engine::drawBrotherHealthBar(I_Attackable* _brother, const int& _index) {
    if (   _brother == NULL
        || _brother->hp == 0
        || _brother->hp == _brother->maxHp)
        return;
    drawHealthBar(_brother->position, _index, _brother->hp, _brother->maxHp, Atlas::brotherHealthBarColor, Atlas::brotherHealthBarBackgroundColor);
};