#include "C_Engine.hpp"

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
    if (   _brother == NULL
        || _brother->webbed)
        return;
    if (   _brother->roles.at(BrotherRole::HerbHarvester)
        || _brother->roles.at(BrotherRole::WoodHarvester))
        drawHarvesterBrother(_brother, _index);
    else
        drawProtectorBrother(_brother, _index);
};

void C_Engine::drawProtectorBrother(Brother* _brother, const int& _index) {
    SpriteName spriteName{SpriteName::Protector};
    brotherSprite.setTexture(Atlas::textures.at(spriteName));
    EquipmentType equipmentType{EquipmentType::None};
    if (_brother->mainHandWeaponOrTool != NULL)
        equipmentType = _brother->mainHandWeaponOrTool->type;
    RenderPose renderPose{Atlas::animatedSpritePoses.at(spriteName).at(equipmentType).at(_brother->activeOrder)};
    IntRect* intRect{&Atlas::renderPoseIntRects.at(spriteName).at(renderPose)};
    if (_brother->facingRight)
        brotherSprite.setTextureRect({intRect->width + intRect->left, intRect->top, intRect->width, intRect->height});
    else
        brotherSprite.setTextureRect({                 intRect->left, intRect->top, intRect->width, intRect->height});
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

    drawBrotherBody(_brother, yOffset);
    drawBrotherShield(_brother, spriteName, yOffset);
    drawBrotherMainHandWeaponOrTool(_brother, spriteName, renderPose, yOffset);

    brotherSprite.setTexture(Atlas::textureOverlays.at(SpriteName::Protector));
    window.draw(brotherSprite);

    if (debugModeEnabled) {
        debugText.setString("(" + std::to_string(_brother->position) + ")");
        debugText.setPosition((float)(_brother->position - 50), 600.0f);
        window.draw(debugText);
        debugText.setString("activeOrder: " + convertOrderTypeToString(_brother->activeOrder));
        debugText.setPosition((float)(_brother->position - 50), 630.0f);
        window.draw(debugText);
    }
};

void C_Engine::drawBrotherBody(Brother* _brother, const float& _yOffset) {
    brotherSprite.setPosition((float)_brother->position, 445.0f + _yOffset);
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
};

void C_Engine::drawBrotherShield(Brother* _brother, const SpriteName& _spriteName, const float& _yOffset) {
    if (_brother->shield == NULL)
        return;
    if (_brother->shield->itemName == ItemName::WoodenBuckler) {
        sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(_spriteName)};
        if (_brother->facingRight) {
            woodenBucklerSprite.setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + _yOffset);
            woodenBucklerSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, 0,
                                                Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).height});
        } else {
            woodenBucklerSprite.setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + _yOffset);
            woodenBucklerSprite.setTextureRect({0, 0,
                                                Atlas::spriteBounds.at(SpriteName::WoodenBuckler).width, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).height});
        }
        window.draw(woodenBucklerSprite);
    }
    if (_brother->shield->itemName == ItemName::WoodenTowerShield) {
        sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(_spriteName)};
        if (_brother->facingRight) {
            woodenTowerShieldSprite.setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + _yOffset);
            woodenTowerShieldSprite.setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, 0,
                                                    Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).height});
        } else {
            woodenTowerShieldSprite.setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + _yOffset);
            woodenTowerShieldSprite.setTextureRect({0, 0,
                                                    Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).width, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).height});
        }
        window.draw(woodenTowerShieldSprite);
    }
};

void C_Engine::drawBrotherMainHandWeaponOrTool(Brother* _brother, const SpriteName& _spriteName, const RenderPose& _renderPose, const float& _yOffset) {
    if (_brother->mainHandWeaponOrTool == NULL)
        return;
    sf::Vector2i coords{Atlas::mainHandAttachmentCoordinates.at({_spriteName, _renderPose})};
    sf::Sprite* selectedSprite{determineSpriteByEquipmentAndOrderType(_brother->mainHandWeaponOrTool, _brother->activeOrder)};
    if (selectedSprite != NULL) {
        if (_brother->facingRight) {
            selectedSprite->setScale(-1.2f, 1.2f);
            selectedSprite->setPosition((float)_brother->position - (float)coords.x, 300.0f + (float)coords.y + _yOffset);
        } else {
            selectedSprite->setScale(1.2f, 1.2f);
            selectedSprite->setPosition((float)_brother->position + (float)coords.x, 300.0f + (float)coords.y + _yOffset);
        }
        selectedSprite->setRotation((_brother->facingRight ? -1.0f : 1.0f) * Atlas::mainHandAttachmentRotations.at({SpriteName::Protector, _renderPose}));
        window.draw(*selectedSprite);
        selectedSprite->setRotation(0.0f);
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
            arrowSprite.setPosition(selectedSprite->getPosition());
            arrowSprite.setRotation((_brother->facingRight ? -1.0f : 1.0f) * Atlas::mainHandAttachmentRotations.at({SpriteName::Protector, _renderPose}));
            arrowSprite.setScale(_brother->facingRight ? -1.0f : 1.0f, 1.0f);
            sf::Vector2f originalOrigin{arrowSprite.getOrigin()};
            if (   _brother->activeOrder == OrderType::SwingWeapon
                || _brother->activeOrder == OrderType::SwingWeaponFinish)
                arrowSprite.setOrigin(15.0f, 4.5f);
            else
                arrowSprite.setOrigin(91.5f, 4.5f);
            window.draw(arrowSprite);
            arrowSprite.setOrigin(originalOrigin);
        }
    }
};

sf::Sprite* C_Engine::determineSpriteByEquipmentAndOrderType(I_Equipment* _equipment, const OrderType& _orderType) {
    sf::Sprite* selectedSprite{NULL};
    if (_equipment->type == EquipmentType::ShortRangeMeleeWeapon)
        selectedSprite = &woodenSwordSprite;
    else if (_equipment->type == EquipmentType::LongRangeMeleeWeapon)
        selectedSprite = &woodenSpearSprite;
    else if (_equipment->type == EquipmentType::Bow) {
        selectedSprite = &woodenBowSprite;
        if (   _orderType == OrderType::SwingWeapon
            || _orderType == OrderType::SwingWeaponFinish)
            selectedSprite->setTextureRect({Atlas::spriteBounds.at(SpriteName::WoodenBow).width, 0, Atlas::spriteBounds.at(SpriteName::WoodenBow).width, Atlas::spriteBounds.at(SpriteName::WoodenBow).height});
        else
            selectedSprite->setTextureRect({0, 0, Atlas::spriteBounds.at(SpriteName::WoodenBow).width, Atlas::spriteBounds.at(SpriteName::WoodenBow).height});
    } else if (_equipment->type == EquipmentType::Tool) {
        I_Tool* tool{static_cast<I_Tool*>(_equipment)};
        if (tool->toolType == ToolType::Hammer)
            selectedSprite = &woodenHammerSprite;
        else if (tool->toolType == ToolType::Hatchet)
            selectedSprite = &woodenHatchetSprite;
        else if (tool->toolType == ToolType::Sickle)
            selectedSprite = &woodenSickleSprite;
    }
    return selectedSprite;
};

void C_Engine::drawHarvesterBrother(Brother* _brother, const int& _index) {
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

    drawBrotherBody(_brother, yOffset);
    drawBrotherShield(_brother, spriteName, yOffset);

    if (_brother->mainHandWeaponOrTool != NULL) {
        bool spriteFound{false};
        sf::Vector2i coords{Atlas::mainHandAttachmentCoordinatesOLD.at({_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon ? SpriteName::Spearman : spriteName, _brother->activeOrder})};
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
        debugText.setString("activeOrder: " + convertOrderTypeToString(_brother->activeOrder));
        debugText.setPosition((float)(_brother->position - 50), 630.0f);
        window.draw(debugText);
    }
};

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