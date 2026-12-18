#include "C_Engine.hpp"

void C_Engine::drawGUI() {
    window.setView(guiView);
    cursorSprite.setColor(sf::Color::White);

    if (brotherMenu.open) {
        bool openSubMenuFound{false};
        for (unsigned int i{0}; i < brotherMenu.subMenus.size() && !openSubMenuFound; i++) {
            if (brotherMenu.subMenus.at(i).open) {
                bool openSubSubMenuFound{false};
                for (unsigned int j{0}; j < brotherMenu.subMenus.at(i).subMenus.size() && !openSubSubMenuFound; j++) {
                    if (brotherMenu.subMenus.at(i).subMenus.at(j).open) {
                        brotherMenu.subMenus.at(i).subMenus.at(j).draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);
                        openSubSubMenuFound = true;
                    }
                }
                if (!openSubSubMenuFound)
                    brotherMenu.subMenus.at(i).draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);
                openSubMenuFound = true;
            }
        }
        if (!openSubMenuFound)
            brotherMenu.draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);    // I don't want buttons to be highlighted while the game is paused
    }

    if (inventoryMenu.open)
        inventoryMenu.draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);    // I don't want buttons to be highlighted while the game is paused
    if (spellBeadOrbMenu.open)
        spellBeadOrbMenu.draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);    // I don't want buttons to be highlighted while the game is paused
    if (workshopMenu.open)
        workshopMenu.draw(&window, gamePaused ? NULL : buttonUnderMouse, arrowHeadUnderMouse);    // I don't want buttons to be highlighted while the game is paused

    drawResourceIcons();
    drawHealConfigOrb();

    if (gamePaused) {
        rectangle.setPosition({0.0f, 0.0f});
        rectangle.setFillColor({0, 0, 0, 150});
        rectangle.setSize(guiView.getSize());
        window.draw(rectangle);
    }

    if (altModeActive) {
        rectangle.setFillColor(sf::Color::Black);
        rectangle.setPosition({0.0f, 0.0f});
        rectangle.setSize({45.0f, 35.0f});
        window.draw(rectangle);
        helpText.setPosition({5.0f, 0.0f});
        helpText.setString("Alt");
        helpText.setFillColor(sf::Color::Blue);
        window.draw(helpText);
    }

    if (   gamePaused
        && !travelMenu.open) {
        sf::RectangleShape rectangle{{400.0f, 200.0f}};
        rectangle.setPosition(guiView.getCenter().x - 200.0f, guiView.getCenter().y - 100.f);
        rectangle.setFillColor(sf::Color::Black);
        window.draw(rectangle);
        helpText.setFillColor(sf::Color::Blue);
        helpText.setString("Paused");
        helpText.setPosition(guiView.getCenter().x - 48.0f, guiView.getCenter().y - 17.0f);
        window.draw(helpText);
    }

    if (travelMenu.open) {
        travelMenu.draw(&window, buttonUnderMouse, arrowHeadUnderMouse);
    }

    if (!gamePaused) {
        drawZoneTitle();
        if (   inventoryCardUnderMouse != NULL
            && inventoryCardUnderMouse->textRenderMode == TextRenderMode::ScrollOverRectangle)
        {
            drawInventoryCardInfoWindow(inventoryCardUnderMouse);
        }
        for (std::vector<InteractibleDoodad*>::iterator it{interactibleDoodads.begin()}; it != interactibleDoodads.end(); it++) {
		    InteractibleDoodad* id{*it};
            if (   std::abs(relativeMousePosition.x - (int)id->position.x) < 130
                && relativeMousePosition.y > 300
                && relativeMousePosition.y < 575)
            {
                if (altModeActive)
                    drawInteractibleDoodadInfoWindow(id);
                cursorSprite.setColor(sf::Color::Blue);
            }
        }
        bool enemyFound{false};
        for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end() && !enemyFound; it++) {
		    Goblin* goblin{*it};
            if (   std::abs(relativeMousePosition.x - (int)goblin->position.x) < 80
                && relativeMousePosition.y > 400
                && relativeMousePosition.y < 600
                && goblin->hp > 0)
            {
                if (altModeActive)
                    drawGoblinInfoWindow(goblin);
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end() && !enemyFound; it++) {
		    GoblinMage* goblinMage{*it};
            if (   std::abs(relativeMousePosition.x - (int)goblinMage->position.x) < 80
                && relativeMousePosition.y > 400
                && relativeMousePosition.y < 600
                && goblinMage->hp > 0)
            {
                if (altModeActive)
                    drawGoblinMageInfoWindow(goblinMage);
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        for (std::vector<Webbing*>::iterator it{webbings.begin()}; it != webbings.end() && !enemyFound; it++) {
		    Webbing* webbing{*it};
            if (   std::abs(relativeMousePosition.x - (int)webbing->position.x) < 200
                && relativeMousePosition.y > 500
                && relativeMousePosition.y < 700
                && webbing->hp > 0)
            {
                if (altModeActive)
                    drawWebbingInfoWindow(webbing);
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end() && !enemyFound; it++) {
		    WebbingDevil* webbingDevil{*it};
            if (   std::abs(relativeMousePosition.x - (int)webbingDevil->position.x) < 200
                && relativeMousePosition.y > 400
                && relativeMousePosition.y < 600
                && webbingDevil->hp > 0)
            {
                if (altModeActive)
                    drawWebbingDevilInfoWindow(webbingDevil, "Webbing devil");
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        for (std::vector<CursingDevil*>::iterator it{cursingDevils.begin()}; it != cursingDevils.end() && !enemyFound; it++) {
		    CursingDevil* cursingDevil{*it};
            if (   calculateDistance(cursingDevil->position, relativeMousePosition) < 100.0f
                && cursingDevil->hp > 0)
            {
                if (altModeActive)
                    drawCursingDevilInfoWindow(cursingDevil);
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        for (std::vector<WebbingDevil*>::iterator it{eightLeggedDevils.begin()}; it != eightLeggedDevils.end() && !enemyFound; it++) {
		    WebbingDevil* eightLeggedDevil{*it};
            if (   std::abs(relativeMousePosition.x - (int)eightLeggedDevil->position.x) < 200
                && relativeMousePosition.y > 400
                && relativeMousePosition.y < 600
                && eightLeggedDevil->hp > 0)
            {
                if (altModeActive)
                    drawWebbingDevilInfoWindow(eightLeggedDevil, "Eight legged devil");
                cursorSprite.setColor(sf::Color::Red);
                enemyFound = true;
            }
        }
        if (   brotherUnderMouse != NULL
            && menuUnderMouse    == NULL)
        {
            cursorSprite.setColor(sf::Color::Blue);
            if (altModeActive)
                drawBrotherInfoWindow(brotherUnderMouse);
        }
        if (   brotherUnderMouse == NULL
            && menuUnderMouse == NULL
            && buildingUnderMouse != NULL)
        {
            if (buildingUnderMouse == workshop) {
                cursorSprite.setColor(sf::Color::Yellow);
                if (altModeActive)
                    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, {convertBuildingTypeToString(buildingUnderMouse->type), "click to open menu"}, sf::Color::Yellow, 275.0f);
            } else if (buildingUnderMouse == spellBeadOrb) {
                cursorSprite.setColor(sf::Color::Green);
                if (altModeActive)
                    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, {convertBuildingTypeToString(buildingUnderMouse->type), "click to open menu"}, sf::Color::Green, 275.0f);
            }
        }
        if (altModeActive) {
            std::vector<std::string> lines;
            lines.push_back("Equipment");
            for (unsigned int i{0}; i < inventory.size(); i++) {
                if (inventory.at(i) != NULL) {
                    std::string suffix{};
                    if (   inventory.at(i)->type == EquipmentType::Buckler
                        || inventory.at(i)->type == EquipmentType::TowerShield)
                        suffix = ", " + std::to_string(static_cast<Shield*>(inventory.at(i))->blockValue);
                    if (inventory.at(i)->brother != NULL)
                        suffix = suffix + ", " + inventory.at(i)->brother->name;
                    if (   inventory.at(i)->type == EquipmentType::Buckler
                        || inventory.at(i)->type == EquipmentType::TowerShield)
                        lines.push_back(convertEquipmentTypeToString(inventory.at(i)->type) + " (" + std::to_string(inventory.at(i)->durability) + suffix + ")");
                    else if (inventory.at(i)->type == EquipmentType::Tool)
                        lines.push_back(convertToolTypeToString(static_cast<I_Tool*>(inventory.at(i))->toolType) + " (" + std::to_string(inventory.at(i)->durability) + suffix + ")");
                    else if (inventory.at(i)->type == EquipmentType::ShortRangeMeleeWeapon)
                        lines.push_back("Sword (" + std::to_string(inventory.at(i)->durability) + suffix + ")");
                    else if (inventory.at(i)->type == EquipmentType::LongRangeMeleeWeapon)
                        lines.push_back("Spear (" + std::to_string(inventory.at(i)->durability) + suffix + ")");
                    else if (inventory.at(i)->type == EquipmentType::Bow)
                        lines.push_back("Bow (" + std::to_string(inventory.at(i)->durability) + suffix + ")");
                }
            }
            drawInfoWindow({-16, 130}, lines, sf::Color::Yellow, 400.0f);
            if (resourceIconUnderMouse != NULL) {
                drawInfoWindow(
                    mousePosRelativeToTopLeftCornerOfWindow,
                    {convertResourceTypeToString(resourceIconUnderMouse->resourceType),
                        "Stockpile: " + std::to_string(stockpileResources.at(resourceIconUnderMouse->resourceType)),
                        "Party: " + std::to_string(partyResources.at(resourceIconUnderMouse->resourceType))},
                    sf::Color::White, 300.0f);
            }
        }
    }

    if (debugModeEnabled) {
        debugText.setPosition((Vector2f)mousePosRelativeToTopLeftCornerOfWindow);
        debugText.setString("(" + std::to_string(mousePosRelativeToTopLeftCornerOfWindow.x) + " | " + std::to_string(mousePosRelativeToTopLeftCornerOfWindow.y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 20.0f);
        debugText.setString("relativeMousePosition: (" + std::to_string(relativeMousePosition.x) + " | " + std::to_string(relativeMousePosition.y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 50.0f);
        debugText.setString("gameWorldView.size: (" + std::to_string((int)gameWorldView.getSize().x) + " | " + std::to_string((int)gameWorldView.getSize().y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 80.0f);
        debugText.setString("gameWorldView.center: (" + std::to_string((int)gameWorldView.getCenter().x) + " | " + std::to_string((int)gameWorldView.getCenter().y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 110.0f);
        debugText.setString("secondsClock: (" + std::to_string(secondsClock) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 140.0f);
        debugText.setString("minuteClock: (" + std::to_string(minutesClock) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 170.0f);
        debugText.setString("inMissionSecondsClock: (" + std::to_string(inMissionSecondsClock) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 200.0f);
        debugText.setString("inMissionMinutesClock: (" + std::to_string(inMissionMinutesClock) + ")");
        window.draw(debugText);
    }

    drawNotifications();

    if (   !gamePaused
        && healConfigOrb.containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow))
    {
        cursorSprite.setColor(sf::Color::Green);
        if (altModeActive)
            drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow,
                {"Heal setting",
                    "Hit points: " + std::to_string(healingStrength) + " - left click to change",
                    "Speed: once every " + formCropStr(playerSpellOrbLaunchSpeed / (float)pow(2, (int)castingSpeedSetting)) + " seconds - right click to change",
                    "Spell bead cost: " + std::to_string(healingStrength - 1 + (int)castingSpeedSetting)},
                sf::Color::Green,
                750.0f);
    }

    drawEquipmentAttachedToCursor();
    cursorSprite.setPosition((Vector2f)mousePosRelativeToTopLeftCornerOfWindow);
    window.draw(cursorSprite);
};

void C_Engine::drawInteractibleDoodadInfoWindow(InteractibleDoodad* _id) {
    std::vector<std::string> lines;
    lines.push_back(convertInteractibleDoodadTypeToString(_id->interactibleDoodadType));
    lines.push_back("ResourceType: " + convertResourceTypeToString(_id->resourceType));
    lines.push_back("Quantity: " + std::to_string(_id->remainingHarvestAmount));
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Blue, -1.0f);
};

void C_Engine::drawGoblinInfoWindow(Goblin* _goblin) {
    std::vector<std::string> lines;
    lines.push_back("Goblin");
    lines.push_back("HP: " + std::to_string(_goblin->hp) + " / " + std::to_string(_goblin->maxHp));
    lines.push_back("Dmg: " + std::to_string(_goblin->attackDamage));
    lines.push_back("Chance to hit: " + std::to_string(_goblin->chanceToHit) + "%");
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Red, -1.0f);
};

void C_Engine::drawGoblinMageInfoWindow(GoblinMage* _goblinMage) {
    std::vector<std::string> lines;
    lines.push_back("Goblin mage");
    lines.push_back("HP: " + std::to_string(_goblinMage->hp) + " / " + std::to_string(_goblinMage->maxHp));
    lines.push_back("Dmg: " + std::to_string(_goblinMage->attackDamage));
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Red, -1.0f);
};

void C_Engine::drawWebbingInfoWindow(Webbing* _webbing) {
    std::vector<std::string> lines;
    lines.push_back("Webbing");
    lines.push_back("HP: " + std::to_string(_webbing->hp) + " / " + std::to_string(_webbing->maxHp));
    if (_webbing->webbedVictim != NULL) {
        std::string victimLine{"Webbed victim: " + convertAttackableTypeToString(_webbing->webbedVictim->attackableType)};
        if (_webbing->webbedVictim->attackableType == AttackableType::Brother)
            victimLine = victimLine + " " + static_cast<Brother*>(_webbing->webbedVictim)->name;
        lines.push_back(victimLine);
    }
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Red, 475.0f);
};

void C_Engine::drawWebbingDevilInfoWindow(WebbingDevil* _webbingDevil, const std::string& _name) {
    std::vector<std::string> lines;
    lines.push_back(_name);
    lines.push_back("HP: " + std::to_string(_webbingDevil->hp) + " / " + std::to_string(_webbingDevil->maxHp));
    lines.push_back("Dmg: " + std::to_string(_webbingDevil->attackDamage));
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Red, -1.0f);
};

void C_Engine::drawCursingDevilInfoWindow(CursingDevil* _cursingDevil) {
    std::vector<std::string> lines;
    lines.push_back("Cursing devil");
    lines.push_back("HP: " + std::to_string(_cursingDevil->hp) + " / " + std::to_string(_cursingDevil->maxHp));
    lines.push_back("Dmg: " + std::to_string(_cursingDevil->attackDamage));
    lines.push_back("Applies debuff >Slow<");
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Red, -1.0f);
};

void C_Engine::drawBrotherInfoWindow(Brother* _brother) {
    if (_brother->webbed)
        return;
    std::vector<std::string> lines;
    lines.push_back("Brother " + _brother->name);
    lines.push_back("- Hitpoints: " + std::to_string(_brother->hp) + " / " + std::to_string(_brother->maxHp));
    lines.push_back("- Damage: " + std::to_string(_brother->attackDamage + _brother->attackDamageExtra));
    lines.push_back("- Chance to hit: " + std::to_string(_brother->getSkillLevel(SkillName::Hitting)) + "%");
    if (_brother->shield != NULL)
        lines.push_back("- Chance to block: " + std::to_string(_brother->getSkillLevel(SkillName::Blocking)) + "%");
    if (_brother->roles.at(BrotherRole::WoodHarvester).first)
        lines.push_back("- Harvest wood: " + std::to_string(_brother->getSkillLevel(SkillName::HarvestWood)));
    if (_brother->roles.at(BrotherRole::HerbHarvester).first)
        lines.push_back("- Harvest herbs: " + std::to_string(_brother->getSkillLevel(SkillName::HarvestHerbs)));
    if (_brother->getSkillLevel(SkillName::Toughness) > 0)
        lines.push_back("- Toughness: " + std::to_string(_brother->getSkillLevel(SkillName::Toughness)));
    if (   _brother->getSkillLevel(SkillName::Building) > 0
        && _brother->roles.at(BrotherRole::Builder).first)
        lines.push_back("- Building: " + std::to_string(_brother->getSkillLevel(SkillName::Building)));
    if (   _brother->getSkillLevel(SkillName::WoodCrafting) > 0
        && _brother->roles.at(BrotherRole::WoodCrafter).first)
        lines.push_back("- Wood craft: " + std::to_string(_brother->getSkillLevel(SkillName::WoodCrafting)));
    if (   _brother->getSkillLevel(SkillName::SpellBeadCrafting) > 0
        && _brother->roles.at(BrotherRole::SpellBeadCrafter).first)
        lines.push_back("- Spell bead crafting: " + std::to_string(_brother->getSkillLevel(SkillName::SpellBeadCrafting)));
    if (_brother->mainHandWeaponOrTool != NULL) {
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::Bow) {
            lines.push_back("- Archer: " + std::to_string(_brother->getSkillLevel(SkillName::Archer)));
            lines.push_back("Bow:");
            lines.push_back("- Bonus damage: " + std::to_string(static_cast<Bow*>(_brother->mainHandWeaponOrTool)->attackDamageExtra));
            lines.push_back("- Bonus range: " + std::to_string(static_cast<Bow*>(_brother->mainHandWeaponOrTool)->attackRangeExtra));
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
            lines.push_back("- Swordsman: " + std::to_string(_brother->getSkillLevel(SkillName::Swordsman)));
            lines.push_back("Sword:");
            lines.push_back("- Bonus damage: " + std::to_string(static_cast<Sword*>(_brother->mainHandWeaponOrTool)->attackDamageExtra));
        } else if (_brother->mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
            lines.push_back("- Lancer: " + std::to_string(_brother->getSkillLevel(SkillName::Lancer)));
            lines.push_back("Spear:");
            lines.push_back("- Bonus damage: " + std::to_string(static_cast<Spear*>(_brother->mainHandWeaponOrTool)->attackDamageExtra));
            lines.push_back("- Bonus range: " + std::to_string(static_cast<Spear*>(_brother->mainHandWeaponOrTool)->attackRangeExtra));
        } else
            lines.push_back(convertToolTypeToString(static_cast<I_Tool*>(_brother->mainHandWeaponOrTool)->toolType) + ":");
        lines.push_back("- Durability: " + std::to_string(_brother->mainHandWeaponOrTool->durability));
    }
    if (_brother->shield != NULL) {
        lines.push_back("Shield:");
        lines.push_back("- BlockValue: " + std::to_string(_brother->shield->blockValue));
        lines.push_back("- Durability: " + std::to_string(_brother->shield->durability));
    }
    for (unsigned int i{1}; i < (int)BuffType::COUNT; i++)
        if (_brother->buffs.at(static_cast<BuffType>(i)) > 0.0f)
            lines.push_back("Buff - " + convertBuffTypeToString(static_cast<BuffType>(i)) + ": " + formForcedCropStr(_brother->buffs.at(static_cast<BuffType>(i))) + "s");
    drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, lines, sf::Color::Blue, -1.0f);
};

void C_Engine::drawInfoWindow(
    const Vector2i& _pos,
    const std::vector<std::string>& _lines,
    const sf::Color& _textFillColor,
    const float& _width)
{
    float width{_width >= 0.0f ? _width : 330.0f};
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(_pos.x + 15), (float)(_pos.y + 15)});
    rectangle.setSize({width, 10.0f + (float)_lines.size() * 35.0f});
    float distanceToLowerEdgeOfScreen{rectangle.getPosition().y + rectangle.getSize().y - guiView.getSize().y};
    if (distanceToLowerEdgeOfScreen > 0.0f)
        rectangle.setPosition(rectangle.getPosition().x, rectangle.getPosition().y - distanceToLowerEdgeOfScreen);
    float distanceToRightEdgeOfScreen{rectangle.getPosition().x + rectangle.getSize().x - guiView.getSize().x};
    if (distanceToRightEdgeOfScreen > 0.0f)
        rectangle.setPosition(rectangle.getPosition().x - distanceToRightEdgeOfScreen, rectangle.getPosition().y);
    window.draw(rectangle);
    helpText.setFillColor(_textFillColor);
    for (unsigned int i{0}; i < _lines.size(); i++) {
        helpText.setString(_lines.at(i));
        helpText.setPosition({rectangle.getPosition().x + 10.0f, rectangle.getPosition().y + (float)(i * 35)});
        window.draw(helpText);
    }
};

void C_Engine::drawInfoWindow(
    const Vector2i& _pos,
    const std::vector<std::string>& _lines,
    const std::vector<sf::Color>& _lineColors,
    const float& _width)
{
    float width{_width >= 0.0f ? _width : 330.0f};
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(_pos.x + 15), (float)(_pos.y + 15)});
    rectangle.setSize({width, 10.0f + (float)_lines.size() * 35.0f});
    float distanceToLowerEdgeOfScreen{rectangle.getPosition().y + rectangle.getSize().y - guiView.getSize().y};
    if (distanceToLowerEdgeOfScreen > 0.0f)
        rectangle.setPosition(rectangle.getPosition().x, rectangle.getPosition().y - distanceToLowerEdgeOfScreen);
    float distanceToRightEdgeOfScreen{rectangle.getPosition().x + rectangle.getSize().x - guiView.getSize().x};
    if (distanceToRightEdgeOfScreen > 0.0f)
        rectangle.setPosition(rectangle.getPosition().x - distanceToRightEdgeOfScreen, rectangle.getPosition().y);
    window.draw(rectangle);
    for (unsigned int i{0}; i < _lines.size(); i++) {
        helpText.setString(_lines.at(i));
        helpText.setFillColor(_lineColors.at(i));
        helpText.setPosition({rectangle.getPosition().x + 10.0f, rectangle.getPosition().y + (float)(i * 35)});
        window.draw(helpText);
    }
};

void C_Engine::drawNotifications() {
    for (unsigned int i{0}; i < notifications.size(); i++) {
        Notification* notification{notifications.at(i)};
        helpText.setString(notification->text);
        if (   notification->position.x != 0
            || notification->position.y != 0)
            helpText.setPosition(notification->position);
        else {
            helpText.setPosition({15.0f, window.getSize().y - Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height - 50.0f - 45.0f * i});
            rectangle.setPosition({5.0f, window.getSize().y - Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height - 50.0f - 45.0f * i});
            rectangle.setSize({12.0f + helpText.getString().getSize() * 15.0f, 40.0f});
            rectangle.setFillColor(sf::Color::Black);
            window.draw(rectangle);
        }
        helpText.setFillColor(*notification->textFillColor);
        window.draw(helpText);
    }
};

void C_Engine::drawEquipmentAttachedToCursor() {
    if (   inventorySlotAttachedToCursor >= 0
        && inventorySlotAttachedToCursor < inventory.size())
    {
        SpriteName spriteName{Atlas::itemNameSpriteNames.at(inventory.at(inventorySlotAttachedToCursor)->itemName)};
        equipmentSprite.setTexture(Atlas::textures.at(spriteName));
        equipmentSprite.setTextureRect(Atlas::spriteBounds.at(spriteName));
        equipmentSprite.setOrigin((float)equipmentSprite.getTextureRect().width  / 2.0f,
                                  (float)equipmentSprite.getTextureRect().height / 2.0f);
        float factorNeededToMorphItsWidth {160.0f / (float)equipmentSprite.getTextureRect().width};
        float factorNeededToMorphItsHeight{160.0f / (float)equipmentSprite.getTextureRect().height};
        float smallest{factorNeededToMorphItsWidth < factorNeededToMorphItsHeight ? factorNeededToMorphItsWidth : factorNeededToMorphItsHeight};
        equipmentSprite.setScale(smallest, smallest);
        equipmentSprite.setPosition((float)mousePosRelativeToTopLeftCornerOfWindow.x, (float)mousePosRelativeToTopLeftCornerOfWindow.y);
        window.draw(equipmentSprite);
    }
};

void C_Engine::drawInventoryCardInfoWindow(InventoryCard* _card) {
    if (_card->lines.size() > 0) {
        if (_card->buildingType == BuildingType::None)
            drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, _card->lines, _card->lineColors, 510.0f);
        else if (_card->buildingType == BuildingType::Workshop)
            drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, _card->lines, sf::Color::Yellow, 510.0f);
        else if (_card->buildingType == BuildingType::SpellBeadOrb)
            drawInfoWindow(mousePosRelativeToTopLeftCornerOfWindow, _card->lines, sf::Color::Green, 510.0f);
    }
};

void C_Engine::drawResourceIcons() {
    for (unsigned int i{0}; i < resourceIcons.size(); i++) {
        if (   partyResources    .at(resourceIcons.at(i).resourceType) > 0
            || stockpileResources.at(resourceIcons.at(i).resourceType) > 0)
        {
            resourceIcons.at(i).draw(&window);
            helpText.setPosition(resourceIcons.at(i).position.x + 20.0f, resourceIcons.at(i).position.y +  80.0f);
            helpText.setString(std::to_string(stockpileResources.at(resourceIcons.at(i).resourceType)));
            helpText.setFillColor(sf::Color::White);
            window.draw(helpText);
            helpText.setPosition(resourceIcons.at(i).position.x + 20.0f, resourceIcons.at(i).position.y + 110.0f);
            helpText.setString(std::to_string(partyResources.at(resourceIcons.at(i).resourceType)));
            window.draw(helpText);
        }
    }
};

void C_Engine::drawHealConfigOrb() {
    int xOffset{xOffset = Atlas::spriteBounds.at(SpriteName::HealConfigOrb).width * (healingStrength - 1)};
    int yOffset{0};
    healConfigOrbSprite.setPosition(healConfigOrb.position);
    healConfigOrbSprite.setTextureRect({xOffset,
                                        yOffset,
                                        Atlas::spriteBounds.at(SpriteName::HealConfigOrb).width,
                                        Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height});
    window.draw(healConfigOrbSprite);
    if (castingSpeedSetting != CastingSpeedSetting::Slow) {
        xOffset = Atlas::spriteBounds.at(SpriteName::HealConfigOrb).width * ((int)castingSpeedSetting - 1);
        yOffset = Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height;
        healConfigOrbSprite.setPosition(healConfigOrb.position);
        healConfigOrbSprite.setTextureRect({xOffset,
                                            yOffset,
                                            Atlas::spriteBounds.at(SpriteName::HealConfigOrb).width,
                                            Atlas::spriteBounds.at(SpriteName::HealConfigOrb).height});
        window.draw(healConfigOrbSprite);
    }
};

void C_Engine::drawZoneTitle() {
    zoneTitleText.setString(convertTravelLocationToString(currentLocation));
    zoneTitleText.setOrigin(zoneTitleText.getLocalBounds().left + zoneTitleText.getLocalBounds().width, 0.0f);
    zoneTitleText.setPosition(guiView.getSize().x - 8.0f, 0.0f);
    window.draw(zoneTitleText);
};