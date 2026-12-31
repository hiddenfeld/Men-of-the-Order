#include "C_Engine.hpp"

void C_Engine::drawBrothers() {
    if (currentLocation == TravelLocation::Campsite
        && brothers.size() > 0)
        for (int i{(int)brothers.size() - 1}; i >= 0; i--)
            if (!brothers.at(i)->inParty)
                drawBrother(brothers.at(i), i);
    for (int i{(int)party.size() - 1}; i >= 0; i--)
        drawBrother(party.at(i), i);
};

void C_Engine::drawBrother(Brother* _brother, const int& _index) {
    if (   _brother == NULL
        || _brother->webbed)
        return;
    if (   _brother->validateRoleExecution(BrotherRole::HerbHarvester)
        || _brother->validateRoleExecution(BrotherRole::WoodHarvester))
        drawHarvesterBrother(_brother, _index);
    else
        drawProtectorBrother(_brother, _index);
};

void C_Engine::drawProtectorBrother(Brother* _brother, const int& _index) {
    SpriteName spriteName{SpriteName::Protector};
    brotherSprite->setTexture(Atlas::textures.at(spriteName));
    EquipmentType equipmentType{EquipmentType::NONE};
    if (_brother->mainHandWeaponOrTool != NULL)
        equipmentType = _brother->mainHandWeaponOrTool->type;
    RenderPose renderPose{Atlas::animatedSpritePoses.at(spriteName).at(equipmentType).at(_brother->activeOrder)};
    IntRect* intRect{&Atlas::renderPoseIntRects.at(spriteName).at(renderPose)};
    if (_brother->facingRight)
        brotherSprite->setTextureRect({{intRect->size.x + intRect->position.x, intRect->position.y}, intRect->size});
    else
        brotherSprite->setTextureRect({intRect->position, intRect->size});
    float yOffset{0.0f};
    if (!_brother->inParty) {
        if (   _brother->activeOrder == OrderType::SwingBuildingHammer
            || _brother->activeOrder == OrderType::SwingCraftingHammer
            || _brother->activeOrder == OrderType::SwingSpellBeadCrafter)
            yOffset = -550.0f;
        else if (_brother->activeOrder == OrderType::ConstructBuilding) {
            float brothersDistanceToBuilding{std::abs(_brother->constructionTarget->position.x + 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftItem) {
            float brothersDistanceToBuilding{std::abs(workshop->position.x - 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftSpellBeads) {
            float brothersDistanceToBuilding{std::abs(spellBeadOrb->position.x - 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
    }

    drawBrotherBody(_brother, yOffset);
    if (_brother->buffs.at(BuffType::Slow) > 0.0f) {
        slowingWebSprite->setPosition({_brother->position.x, _brother->position.y - 20.0f});
        slowingWebSprite->setRotation(sf::degrees(_brother->restingPosition.x));
        window.draw(*slowingWebSprite);
    }
    drawBrotherShield(_brother, spriteName, yOffset);
    drawBrotherMainHandWeaponOrTool(_brother, spriteName, renderPose, yOffset);

    brotherSprite->setTexture(Atlas::textureOverlays.at(SpriteName::Protector));
    window.draw(*brotherSprite);

    if (debugModeEnabled)
        drawPositionAndOrderBelow(_brother);
};

void C_Engine::drawBrotherBody(Brother* _brother, const float& _yOffset) {
    brotherSprite->setPosition({_brother->position.x, _brother->position.y + _yOffset});
    if (   (   brotherMenu->open
            && _brother == brotherMenu->brother)
        || (   !gamePaused
            && altButtonDown
            && _brother == brotherUnderMouse))
        brotherSprite->setColor({195, 255, 195, 255});
    else
        brotherSprite->setColor({(uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 1.25f)),
                                 (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 2.50f)),
                                 (uint8_t)(255 - (int)((float)calculateMissingHealthPercentile(_brother->hp, _brother->maxHp) * 2.50f)),
                                 (uint8_t)255});
    window.draw(*brotherSprite);
};

void C_Engine::drawBrotherShield(Brother* _brother, const SpriteName& _spriteName, const float& _yOffset) {
    if (_brother->shield == NULL)
        return;
    if (_brother->shield->itemName == ItemName::WoodenBuckler) {
        sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(_spriteName)};
        if (_brother->facingRight) {
            woodenBucklerSprite->setPosition({_brother->position.x - (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
            woodenBucklerSprite->setTextureRect({{Atlas::spriteBounds.at(SpriteName::WoodenBuckler).size.x, 0},
                                                 {Atlas::spriteBounds.at(SpriteName::WoodenBuckler).size.x, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).size.y}});
        } else {
            woodenBucklerSprite->setPosition({_brother->position.x + (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
            woodenBucklerSprite->setTextureRect({{0, 0}, Atlas::spriteBounds.at(SpriteName::WoodenBuckler).size});
        }
        window.draw(*woodenBucklerSprite);
    }
    if (_brother->shield->itemName == ItemName::WoodenTowerShield) {
        sf::Vector2i coords{Atlas::shieldAttachmentCoordinates.at(_spriteName)};
        if (_brother->facingRight) {
            woodenTowerShieldSprite->setPosition({_brother->position.x - (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
            woodenTowerShieldSprite->setTextureRect({{Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).size.x, 0},
                                                     {Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).size.x, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).size.y}});
        } else {
            woodenTowerShieldSprite->setPosition({_brother->position.x + (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
            woodenTowerShieldSprite->setTextureRect({{0, 0},
                                                     {Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).size.x, Atlas::spriteBounds.at(SpriteName::WoodenTowerShield).size.y}});
        }
        window.draw(*woodenTowerShieldSprite);
    }
};

void C_Engine::drawBrotherMainHandWeaponOrTool(Brother* _brother, const SpriteName& _spriteName, const RenderPose& _renderPose, const float& _yOffset) {
    if (_brother->mainHandWeaponOrTool == NULL)
        return;
    sf::Vector2i coords{Atlas::mainHandAttachmentCoordinates.at({_spriteName, _renderPose})};
    sf::Sprite* selectedSprite{determineSpriteByEquipmentAndOrderType(_brother->mainHandWeaponOrTool, _brother->activeOrder)};
    if (selectedSprite != NULL) {
        if (_brother->facingRight) {
            selectedSprite->setScale({-1.2f, 1.2f});
            selectedSprite->setPosition({_brother->position.x - (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
        } else {
            selectedSprite->setScale({1.2f, 1.2f});
            selectedSprite->setPosition({_brother->position.x + (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + _yOffset});
        }
        selectedSprite->setRotation(sf::degrees((_brother->facingRight ? -1.0f : 1.0f) * Atlas::mainHandAttachmentRotations.at({SpriteName::Protector, _renderPose})));
        window.draw(*selectedSprite);
        selectedSprite->setRotation(sf::degrees(0));
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
            arrowSprite->setPosition(selectedSprite->getPosition());
            arrowSprite->setRotation(sf::degrees((_brother->facingRight ? -1.0f : 1.0f) * Atlas::mainHandAttachmentRotations.at({SpriteName::Protector, _renderPose})));
            arrowSprite->setScale({_brother->facingRight ? -1.0f : 1.0f, 1.0f});
            sf::Vector2f originalOrigin{arrowSprite->getOrigin()};
            if (   _brother->activeOrder == OrderType::SwingWeapon
                || _brother->activeOrder == OrderType::SwingWeaponFinish)
                arrowSprite->setOrigin({15.0f, 4.5f});
            else
                arrowSprite->setOrigin({91.5f, 4.5f});
            window.draw(*arrowSprite);
            arrowSprite->setOrigin(originalOrigin);
        }
    }
};

sf::Sprite* C_Engine::determineSpriteByEquipmentAndOrderType(I_Equipment* _equipment, const OrderType& _orderType) {
    sf::Sprite* selectedSprite{NULL};
    if (_equipment->type == EquipmentType::Bow) {
        if (_equipment->itemName == ItemName::ShadewoodShortBow)
            selectedSprite = shadewoodShortBowSprite;
        else
            selectedSprite = shadewoodLongBowSprite;
        SpriteName spriteName{Atlas::itemNameSpriteNames.at(_equipment->itemName)};
        if (   _orderType == OrderType::SwingWeapon
            || _orderType == OrderType::SwingWeaponFinish)
            selectedSprite->setTextureRect({{Atlas::spriteBounds.at(spriteName).size.x, 0}, Atlas::spriteBounds.at(spriteName).size});
        else
            selectedSprite->setTextureRect({{0, 0}, Atlas::spriteBounds.at(spriteName).size});
    } else if (_equipment->type == EquipmentType::LongRangeMeleeWeapon) {
        selectedSprite = woodenSpearSprite;
    } else if (_equipment->type == EquipmentType::MagicStaff) {
        selectedSprite = fireStaffSprite;
    } else if (_equipment->type == EquipmentType::ShortRangeMeleeWeapon) {
        selectedSprite = woodenSwordSprite;
    } else if (_equipment->type == EquipmentType::Tool) {
        I_Tool* tool{static_cast<I_Tool*>(_equipment)};
        if (tool->toolType == ToolType::Hammer)
            selectedSprite = woodenHammerSprite;
        else if (tool->toolType == ToolType::Hatchet)
            selectedSprite = woodenHatchetSprite;
        else if (tool->toolType == ToolType::Sickle)
            selectedSprite = woodenSickleSprite;
    }
    return selectedSprite;
};

void C_Engine::drawHarvesterBrother(Brother* _brother, const int& _index) {
    SpriteName spriteName{SpriteName::Harvester};
    brotherSprite->setTexture(Atlas::textures.at(spriteName));
    int textureRectXOffset{spriteName == SpriteName::Protector && _brother->mainHandWeaponOrTool != NULL && _brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon ? Atlas::spriteBounds.at(spriteName).size.x * 2 : 0};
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
        brotherSprite->setTextureRect({{Atlas::spriteBounds.at(spriteName).size.x + textureRectXOffset, textureRectYOffset}, Atlas::spriteBounds.at(spriteName).size});
    else
        brotherSprite->setTextureRect({{                                           textureRectXOffset, textureRectYOffset}, Atlas::spriteBounds.at(spriteName).size});
    float yOffset{0.0f};
    if (!_brother->inParty) {
        if (   _brother->activeOrder == OrderType::SwingBuildingHammer
            || _brother->activeOrder == OrderType::SwingCraftingHammer
            || _brother->activeOrder == OrderType::SwingSpellBeadCrafter)
            yOffset = -550.0f;
        else if (_brother->activeOrder == OrderType::ConstructBuilding) {
            float brothersDistanceToBuilding{std::abs((float)_brother->constructionTarget->position.x + 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftItem) {
            float brothersDistanceToBuilding{std::abs((float)workshop->position.x - 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
        else if (_brother->activeOrder == OrderType::CraftSpellBeads) {
            float brothersDistanceToBuilding{std::abs((float)spellBeadOrb->position.x - 50.0f - _brother->position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
    }

    drawBrotherBody(_brother, yOffset);
    if (_brother->buffs.at(BuffType::Slow) > 0.0f) {
        slowingWebSprite->setPosition({_brother->position.x, _brother->position.y - 20.0f});
        slowingWebSprite->setRotation(sf::degrees(_brother->restingPosition.x));
        window.draw(*slowingWebSprite);
    }
    drawBrotherShield(_brother, spriteName, yOffset);

    if (_brother->mainHandWeaponOrTool != NULL) {
        bool spriteFound{false};
        sf::Vector2i coords{Atlas::mainHandAttachmentCoordinatesOLD.at({_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon ? SpriteName::Harvester : spriteName, _brother->activeOrder})};
        sf::Sprite* selectedSprite{woodenSwordSprite};
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
            selectedSprite = woodenSpearSprite;
            if (   _brother->swingCountdown < 0.2f
                && _brother->activeOrder == OrderType::SwingWeapon) {
                if (_brother->facingRight)
                    coords.x -= 95;
                else
                    coords.x -= 95;
            }
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
                if (_brother->mainHandWeaponOrTool->itemName == ItemName::ShadewoodShortBow)
                    selectedSprite = shadewoodShortBowSprite;
                else
                    selectedSprite = shadewoodLongBowSprite;
                SpriteName spriteName{Atlas::itemNameSpriteNames.at(_brother->mainHandWeaponOrTool->itemName)};
                if (   _brother->activeOrder == OrderType::SwingWeapon
                    || _brother->activeOrder == OrderType::SwingWeaponFinish)
                    selectedSprite->setTextureRect({{Atlas::spriteBounds.at(spriteName).size.x, 0}, Atlas::spriteBounds.at(spriteName).size});
                else
                    selectedSprite->setTextureRect({{0, 0}, Atlas::spriteBounds.at(spriteName).size});
            spriteFound = true;
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::Tool) {
            I_Tool* tool{static_cast<I_Tool*>(_brother->mainHandWeaponOrTool)};
            if (tool->toolType == ToolType::Hammer) {
                selectedSprite = woodenHammerSprite;
                spriteFound = true;
            } else if (tool->toolType == ToolType::Hatchet) {
                selectedSprite = woodenHatchetSprite;
                spriteFound = true;
            } else if (tool->toolType == ToolType::Sickle) {
                selectedSprite = woodenSickleSprite;
                spriteFound = true;
            }
        }
        if (spriteFound) {
            if (_brother->facingRight) {
                selectedSprite->setScale({-1.2f, 1.2f});
                selectedSprite->setPosition({_brother->position.x - (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + yOffset});
            } else {
                selectedSprite->setScale({1.2f, 1.2f});
                selectedSprite->setPosition({_brother->position.x + (float)coords.x, _brother->position.y - 145.0f + (float)coords.y + yOffset});
            }
            if (   _brother->activeOrder == OrderType::SwingWeapon
                || _brother->activeOrder == OrderType::Harvest
                || _brother->activeOrder == OrderType::SwingBuildingHammer
                || _brother->activeOrder == OrderType::SwingCraftingHammer
                || _brother->activeOrder == OrderType::SwingSpellBeadCrafter
                || _brother->activeOrder == OrderType::Charge)
            {
                if (_brother->facingRight)
                    selectedSprite->setRotation(sf::degrees(-50));
                else
                    selectedSprite->setRotation(sf::degrees(50));
                window.draw(*selectedSprite);
                selectedSprite->setRotation(sf::degrees(0));
            } else
                window.draw(*selectedSprite);
        }
    }

    if (debugModeEnabled)
        drawPositionAndOrderBelow(_brother);
};

void C_Engine::drawSquire() {
    if (playerFacingRight)
        squireSprite->setTextureRect({{Atlas::spriteBounds.at(SpriteName::Squire).size.x, 0}, Atlas::spriteBounds.at(SpriteName::Squire).size});
    else
        squireSprite->setTextureRect({{                                               0, 0}, Atlas::spriteBounds.at(SpriteName::Squire).size});
    squireSprite->setPosition({playerPosition.x - 130.0f, 300.0f});
    window.draw(*squireSprite);
    if (debugModeEnabled) {
        debugText->setString("(" + std::to_string(playerPosition.x) + ")");
        debugText->setPosition({playerPosition.x - 50.0f, 600.0f});
        window.draw(*debugText);
    }
};