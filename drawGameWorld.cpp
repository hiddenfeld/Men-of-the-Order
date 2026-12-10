#include "C_Engine.hpp"

void C_Engine::drawGameWorld() {
    window.setView(gameWorldView);
    gameWorldView.setCenter((float)playerPosition, (float)400);
    drawLevelBackground();
    drawBuildings();
    drawInteractibleDoodads();
    drawUnits();
    drawArrows();
    drawSpellOrbs();
    drawEMPs();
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

void C_Engine::drawBuildings() {
    if (currentLocation == TravelLocation::Campsite) {
        if (workshop->level > 0) {
            workshopSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::Workshop).width, 0, 
                                           Atlas::spriteBounds.at(SpriteName::Workshop).width, Atlas::spriteBounds.at(SpriteName::Workshop).height});
            workshopSprite.setPosition(workshop->position - 100.0f, 220.0f);
            window.draw(workshopSprite);
        } else if (   workshop->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || workshop->constructionPoints > 0)
        {
            workshopSprite.setTextureRect(Atlas::spriteBounds.at(SpriteName::Workshop));
            workshopSprite.setPosition(workshop->position - 100.0f, 220.0f);
            window.draw(workshopSprite);
        }
        if (spellBeadOrb->level > 0) {
            spellBeadOrbSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).width, 0, 
                                               Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).width, Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).height});
            spellBeadOrbSprite.setPosition(180.0f, 40.0f);
            window.draw(spellBeadOrbSprite);
        } else if (   spellBeadOrb->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || spellBeadOrb->constructionPoints > 0)
        {
            spellBeadOrbSprite.setTextureRect(Atlas::spriteBounds.at(SpriteName::SpellBeadOrb));
            spellBeadOrbSprite.setPosition(180.0f, 40.0f);
            window.draw(spellBeadOrbSprite);
        }
    }
};

void C_Engine::drawInteractibleDoodads() {
    for (std::vector<InteractibleDoodad*>::iterator it{interactibleDoodads.begin()}; it != interactibleDoodads.end(); it++)
        drawInteractibleDoodad(*it);
};

void C_Engine:: drawInteractibleDoodad(InteractibleDoodad* _id) {
    switch (_id->interactibleDoodadType) {
        case InteractibleDoodadType::Bush: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::Bush).width * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::Bush).width;
            bushSprite.setPosition((float)(_id->position - Atlas::spriteBounds.at(SpriteName::Bush).width / 2), 280);
            bushSprite.setTextureRect({xOffset, 0, Atlas::spriteBounds.at(SpriteName::Bush).width, Atlas::spriteBounds.at(SpriteName::Bush).height});
            window.draw(bushSprite);
            break;}
        case InteractibleDoodadType::Log: {
            int xOffset{0};
            if (_id->remainingHarvestAmount == 0)
                xOffset = Atlas::spriteBounds.at(SpriteName::Log).width * 2;
            else if (_id->remainingHarvestAmount < 300)
                xOffset = Atlas::spriteBounds.at(SpriteName::Log).width;
            logSprite.setPosition((float)(_id->position - Atlas::spriteBounds.at(SpriteName::Log).width / 2), 390);
            logSprite.setTextureRect({xOffset, 0, Atlas::spriteBounds.at(SpriteName::Log).width, Atlas::spriteBounds.at(SpriteName::Log).height});
            window.draw(logSprite);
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
        case OrderType::None:
            if (_goblinMage->hp == 0)
                xOffset = 480;
            break;
        default:
            std::cout << "ERROR in C_Engine.cpp::drawGoblinMage() on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
            break;
    }
    if (_goblinMage->facingRight)
        goblinMageSprite.setTextureRect({xOffset,   0, Atlas::spriteBounds.at(SpriteName::GoblinMage).width, Atlas::spriteBounds.at(SpriteName::GoblinMage).height});
    else
        goblinMageSprite.setTextureRect({xOffset, 220, Atlas::spriteBounds.at(SpriteName::GoblinMage).width, Atlas::spriteBounds.at(SpriteName::GoblinMage).height});
    goblinMageSprite.setPosition((float)(_goblinMage->position - 80), 360.0f);
    if (   _goblinMage->hp > 0
        && _goblinMage->hp < _goblinMage->maxHp)
        goblinMageSprite.setColor({(sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 0.5f)),
                                   (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 1.0f)),
                                   (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_goblinMage->hp, _goblinMage->maxHp) * 1.0f)),
                                               255});
    else
        goblinMageSprite.setColor(sf::Color::White);
    window.draw(goblinMageSprite);
    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(_goblinMage->position) + ")");
        debugText.setPosition((float)(_goblinMage->position - 50), 600.0f);
        window.draw(debugText);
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
        case OrderType::SwingWeapon:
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

void C_Engine::drawBrothers() {
    if (currentLocation == TravelLocation::Campsite)
        for (unsigned int i{0}; i < brothers.size(); i++)
            drawBrother(brothers.at(i), i);
    else {
        for (unsigned int i{0}; i < party.size(); i++) {
            drawBrother(party.at(i), i);
        }
    }
};

void C_Engine::drawBrother(Brother* _brother, const int& _index) {
    if (_brother == NULL)
        return;
    SpriteName spriteName{determineSpriteNameByBrotherRole(_brother->roles.at(BrotherRole::HerbHarvester) || _brother->roles.at(BrotherRole::WoodHarvester) ? BrotherRole::WoodHarvester : BrotherRole::None)};
    brotherSprite.setTexture(Atlas::textures.at(spriteName));
    int textureRectXOffset{spriteName == SpriteName::Protector && _brother->mainHandWeaponOrTool != NULL && _brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon ? Atlas::spriteBounds.at(spriteName).width * 2 : 0};
    int textureRectYOffset{0};
    if (   _brother->activeOrder == OrderType::SwingWeapon
        || _brother->activeOrder == OrderType::SwingBuildingHammer
        || _brother->activeOrder == OrderType::SwingCraftingHammer
        || _brother->activeOrder == OrderType::SwingSpellBeadCrafter
        || _brother->activeOrder == OrderType::Harvest)
    {
        textureRectYOffset = 295;
        if (   _brother->mainHandWeaponOrTool != NULL
            && _brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon
            && _brother->swingCountdown < 0.2f)
        {
            textureRectYOffset *= 2;
        }
    }
    if (_brother->facingRight)
        brotherSprite.setTextureRect({Atlas::spriteBounds.at(spriteName).width + textureRectXOffset, textureRectYOffset, Atlas::spriteBounds.at(spriteName).width, Atlas::spriteBounds.at(spriteName).height});
    else
        brotherSprite.setTextureRect({                                           textureRectXOffset, textureRectYOffset, Atlas::spriteBounds.at(spriteName).width, Atlas::spriteBounds.at(spriteName).height});
    float yOffset{0.0f};
    if (!_brother->inParty) {
        if (_brother->activeOrder == OrderType::Rest)
            yOffset = 400.0f;
        else if (   _brother->activeOrder == OrderType::SwingBuildingHammer
                 || _brother->activeOrder == OrderType::SwingCraftingHammer
                 || _brother->activeOrder == OrderType::SwingSpellBeadCrafter)
            yOffset = -150.0f;
        else if (_brother->activeOrder == OrderType::ConstructBuilding) {
            float brothersDistanceToBuilding{(float)std::abs(_brother->constructionTarget->position - _brother->position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftItem) {
            float brothersDistanceToBuilding{(float)std::abs(workshop->position - _brother->position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftSpellBeads) {
            float brothersDistanceToBuilding{(float)std::abs(spellBeadOrb->position - _brother->position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
    }
    brotherSprite.setPosition((float)(_brother->position - 130), 300.0f + yOffset);
    
    if (   (   brotherMenu.open
            && _brother == brotherMenu.brother)
        || (   !gamePaused
            && altModeActive
            && _brother == brotherUnderMouse))
        brotherSprite.setColor({(sf::Uint8)195, (sf::Uint8)255, (sf::Uint8)195, (sf::Uint8)255});
    else
        brotherSprite.setColor({(sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 1.25f)),
                                (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 2.50f)),
                                (sf::Uint8)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 2.50f)),
                                            255});
    window.draw(brotherSprite);
    if (_brother->shield != NULL) {
        if (_brother->shield->itemName == ItemName::WoodenBuckler) {
            sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(spriteName)};
            if (_brother->facingRight) {
                woodenBucklerSprite.setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + yOffset);
                woodenBucklerSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, 0,
                                                    Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).height});
            } else {
                woodenBucklerSprite.setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + yOffset);
                woodenBucklerSprite.setTextureRect({0, 0,
                                                    Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).height});
            }
            window.draw(woodenBucklerSprite);
        }
        if (_brother->shield->itemName == ItemName::WoodenTowerShield) {
            sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(spriteName)};
            if (_brother->facingRight) {
                woodenTowerShieldSprite.setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + yOffset);
                woodenTowerShieldSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, 0,
                                                        Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).height});
            } else {
                woodenTowerShieldSprite.setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + yOffset);
                woodenTowerShieldSprite.setTextureRect({0, 0,
                                                        Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).height});
            }
            window.draw(woodenTowerShieldSprite);
        }
    }
    if (_brother->mainHandWeaponOrTool != NULL) {
        bool spriteFound{false};
        sf::Vector2i coords{Atlas::mainHandAttachmentCoordinates.at({_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon ? SpriteName::Spearman : spriteName, _brother->activeOrder})};
        SpriteName selectedSpriteName{SpriteName::WoodenSword};
        sf::Sprite* selectedSprite{&woodenSwordSprite};
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
            selectedSpriteName = SpriteName::WoodenSpear;
            selectedSprite = &woodenSpearSprite;
            if (   _brother->swingCountdown < 0.2f
                && _brother->activeOrder == OrderType::SwingWeapon) {
                if (_brother->facingRight)
                    coords.x -= 95;
                else
                    coords.x -= 95;
            }
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
            selectedSpriteName = SpriteName::WoodenBow;
            selectedSprite = &woodenBowSprite;
            if (_brother->activeOrder == OrderType::SwingWeapon)
                selectedSprite->setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenBow).width, 0, Atlas::spriteBounds.at(SpriteName::WoodenBow).width, Atlas::spriteBounds.at(SpriteName::WoodenBow).height});
            else
                selectedSprite->setTextureRect({0, 0, Atlas::spriteBounds.at(SpriteName::WoodenBow).width, Atlas::spriteBounds.at(SpriteName::WoodenBow).height});
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::Tool) {
            I_Tool* tool{static_cast<I_Tool*>(_brother->mainHandWeaponOrTool)};
            if (tool->toolType == ToolType::Hammer) {
                selectedSpriteName = SpriteName::WoodenHammer;
                selectedSprite = &woodenHammerSprite;
                spriteFound = true;
            } else if (tool->toolType == ToolType::Hatchet) {
                selectedSpriteName = SpriteName::WoodenHatchet;
                selectedSprite = &woodenHatchetSprite;
                spriteFound = true;
            } else if (tool->toolType == ToolType::Sickle) {
                selectedSpriteName = SpriteName::WoodenSickle;
                selectedSprite = &woodenSickleSprite;
                spriteFound = true;
            }
        }
        if (spriteFound) {
            if (_brother->facingRight) {
                selectedSprite->setScale(-1.2f, 1.2f);
                selectedSprite->setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + yOffset);
            } else {
                selectedSprite->setScale(1.2f, 1.2f);
                selectedSprite->setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + yOffset);
            }
            if (spriteName == SpriteName::Protector) {
                if (   _brother->activeOrder == OrderType::SwingWeapon
                    || _brother->activeOrder == OrderType::SwingBuildingHammer
                    || _brother->activeOrder == OrderType::SwingCraftingHammer
                    || _brother->activeOrder == OrderType::SwingSpellBeadCrafter
                    || _brother->activeOrder == OrderType::Charge)
                {
                    if (_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
                        if (_brother->facingRight)
                            selectedSprite->setRotation(69.0f);
                        else
                            selectedSprite->setRotation(-69.0f);
                    } else {
                        if (_brother->facingRight)
                            selectedSprite->setRotation(-130.0f);
                        else
                            selectedSprite->setRotation(130.0f);
                        if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
                            arrowSprite.setPosition(selectedSprite->getPosition());
                            arrowSprite.setRotation(selectedSprite->getRotation());
                            arrowSprite.setScale(selectedSprite->getScale());
                            sf::Vector2f originalOrigin{arrowSprite.getOrigin()};
                            arrowSprite.setOrigin(10.0f, 3.5f);
                            window.draw(arrowSprite);
                            arrowSprite.setOrigin(originalOrigin);
                        }
                    }
                } else {
                    if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
                        if (_brother->facingRight) {
                            selectedSprite->setRotation(45.0f);
                        } else {
                            selectedSprite->setRotation(-45.0f);
                        }
                        arrowSprite.setPosition(selectedSprite->getPosition());
                        arrowSprite.setRotation(selectedSprite->getRotation());
                        arrowSprite.setScale(selectedSprite->getScale());
                        window.draw(arrowSprite);
                    }
                }
                window.draw(*selectedSprite);
                selectedSprite->setRotation(0.0f);
            } else if (spriteName == SpriteName::Harvester
                && (   _brother->activeOrder == OrderType::SwingWeapon
                    || _brother->activeOrder == OrderType::Harvest
                    || _brother->activeOrder == OrderType::SwingBuildingHammer
                    || _brother->activeOrder == OrderType::SwingCraftingHammer
                    || _brother->activeOrder == OrderType::SwingSpellBeadCrafter
                    || _brother->activeOrder == OrderType::Charge)) {
                if (_brother->facingRight)
                    selectedSprite->setRotation(-50.0f);
                else
                    selectedSprite->setRotation(50.0f);
                window.draw(*selectedSprite);
                selectedSprite->setRotation(0.0f);
            } else
                window.draw(*selectedSprite);
        }
    }
    if (spriteName == SpriteName::Protector) {
        brotherSprite.setTexture(Atlas::textureOverlays.at(SpriteName::Protector));
        window.draw(brotherSprite);
    }

    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(_brother->position) + ")");
        debugText.setPosition((float)(_brother->position - 50), 600.0f);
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
};

void C_Engine::drawArrows() {
    for (unsigned int i{0}; i < arrows.size(); i++)
        if (arrows.at(i) != NULL)
            drawArrow(arrows.at(i));
};

void C_Engine::drawArrow(Arrow* _arrow) {
    arrowSprite.setPosition(_arrow->position);
    arrowSprite.setScale(1.0f, 1.0f);
    arrowSprite.setRotation(calculateRotation(_arrow->movement));
    window.draw(arrowSprite);
};

void C_Engine::drawSpellOrbs() {
    for (unsigned int i{0}; i < spellOrbs.size(); i++)
        if (   spellOrbs.at(i) != NULL
            && spellOrbs.at(i)->timeAlive > 0.1f)
            drawSpellOrb(spellOrbs.at(i));
};

void C_Engine::drawSpellOrb(SpellOrb* _orb) {
    sf::CircleShape circleShape{};
    if (_orb->type == SpellOrbType::Heal)
        circleShape.setFillColor(sf::Color::Green);
    else
        circleShape.setFillColor(sf::Color::Cyan);
    int pulseNumber{(int)(_orb->timeToLive * 10.0f) % 4};
    if (   pulseNumber == 0
        || pulseNumber == 1) {
        if (_orb->type == SpellOrbType::Heal)
            circleShape.setOutlineColor(sf::Color::White);
        else
            circleShape.setOutlineColor(sf::Color::Blue);
        circleShape.setOutlineThickness(3);
    }
    circleShape.setRadius(20.0f);
    circleShape.setPosition(_orb->position);
    circleShape.setOrigin(10.0f,10.0f);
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
    circleShape.setOrigin(_emp->radius,_emp->radius);
    circleShape.setRadius(_emp->radius);
    circleShape.setPosition(_emp->position);
    circleShape.setPointCount(100);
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