#include "C_Engine.hpp"

void C_Engine::input() {
    sf::Event event;
    window.pollEvent(event);
    if (event.type == sf::Event::Closed) {
        window.close();
    }
    if (event.type == sf::Event::Resized) {
        resetViewsAndRenderBounds();
    }
    if (window.hasFocus()) {
        if (Keyboard::isKeyPressed(Keyboard::Space)) {
            triggerEMP();
            spaceButtonDown = true;
        } else
            spaceButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::Escape)) {
            if (!escapeButtonDown)
                escape();
            escapeButtonDown = true;
        } else
            escapeButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::Pause)) {
            if (!pauseButtonDown)
                togglePaused();
            pauseButtonDown = true;
        } else
            pauseButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::T)) {
            if (   !tButtonDown
                && !gamePaused)
                toggleTravelMenu();
            tButtonDown = true;
        } else
            tButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::I)) {
            if (   !iButtonDown
                && !gamePaused)
                toggleInventoryMenu();
            iButtonDown = true;
        } else
            iButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::W)) {
            if (   !wButtonDown
                && !gamePaused)
                toggleWorkshopMenu();
            wButtonDown = true;
        } else
            wButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::O)) {
            if (   !oButtonDown
                && !gamePaused)
                toggleSpellBeadOrbMenu();
            oButtonDown = true;
        } else
            oButtonDown = false;
        if (Keyboard::isKeyPressed(Keyboard::LShift))
            leftShiftButtonDown = true;
        else
            leftShiftButtonDown = false;
        if (!gamePaused) {
            if (Keyboard::isKeyPressed(Keyboard::D)) {
                if (!dButtonPressed) {
                    if (doubleTapDButtonTimeWindow > 0.0f)
                        playerFacingRight = true;
                    doubleTapDButtonTimeWindow = 0.35f;
                }
                dButtonPressed = true;
                bool collisionToTheRightDetected{false};
                for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
		            I_Unit* goblin{*it};
		            if (goblin->hp > 0) {
			            int distanceBetweenThisAndTarget{std::abs(playerPosition - goblin->position)};
			            if (   distanceBetweenThisAndTarget <= 100 + goblin->attackRange - 50
                            && goblin->position > playerPosition)
				            collisionToTheRightDetected = true;
		            }
	            }
                if (   !collisionToTheRightDetected
                    && playerPosition > rightEdgeOfTheMap)
                    collisionToTheRightDetected = true;
	            if (!collisionToTheRightDetected) {
                    if (leftShiftButtonDown) {
                        if (playerFacingRight)
                            playerPosition += 12;
                        else 
                            playerPosition += 6;
                    } else {
                        if (playerFacingRight)
                            playerPosition += 6;
                        else 
                            playerPosition += 3;
                    }
                }
            } else {
                dButtonPressed = false;
            }
            if (Keyboard::isKeyPressed(Keyboard::A)) {
                if (!aButtonPressed) {
                    if (doubleTapAButtonTimeWindow > 0.0f)
                        playerFacingRight = false;
                    doubleTapAButtonTimeWindow = 0.35f;
                }
                aButtonPressed = true;
                bool collisionToTheLeftDetected{false};
                for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
		            I_Unit* goblin{*it};
		            if (goblin->hp > 0) {
			            int distanceBetweenThisAndTarget{std::abs(playerPosition - goblin->position)};
			            if (   distanceBetweenThisAndTarget <= 100 + goblin->attackRange - 50
                            && goblin->position < playerPosition)
				            collisionToTheLeftDetected = true;
		            }
	            }
                if (   !collisionToTheLeftDetected
                    && playerPosition < leftEdgeOfTheMap)
                    collisionToTheLeftDetected = true;
	            if (!collisionToTheLeftDetected)
                    if (leftShiftButtonDown)
                        if (playerFacingRight)
                            playerPosition -= 6;
                        else
                            playerPosition -= 12;
                    else
                        if (playerFacingRight)
                            playerPosition -= 3;
                        else
                            playerPosition -= 6;
            } else {
                aButtonPressed = false;
            }
        }
        if (Keyboard::isKeyPressed(Keyboard::LAlt)) {
            altModeActive = true;
        } else {
            altModeActive = false;
        }
        if (Keyboard::isKeyPressed(Keyboard::F2)) {
            if (f2Enabled) {
                if (debugModeEnabled)
                    debugModeEnabled = false;
                else
                    debugModeEnabled = true;
            }
            f2Enabled = false;
        } else {
            f2Enabled = true;
        }
        determineArrowHeadUnderMouse();
        determineButtonUnderMouse();
        determineBrotherUnderMouse();
        determineInventoryCardUnderMouse();
        determineMenuUnderMouse();
        determineBuildingUnderMouse();
        determineResourceIconUnderMouse();
        if (Mouse::isButtonPressed(Mouse::Left)) {
            if (!leftMouseButtonDown)
                leftClick();
            leftMouseButtonDown = true;
        } else
            leftMouseButtonDown = false;
        if (Mouse::isButtonPressed(Mouse::Right)) {
            if (!rightMouseButtonDown)
                rightClick();
            rightMouseButtonDown = true;
        } else
            rightMouseButtonDown = false;
        if (!gamePaused)
            if (   leftMouseButtonDown
                && rightMouseButtonDown)
                inputTriggersSpellOrbShot();
    }
	mousePosRelativeToTopLeftCornerOfWindow = ascertainMousePosRelativeToTopLeftCornerOfWindow(Mouse::getPosition());
};

Vector2i C_Engine::ascertainMousePosRelativeToTopLeftCornerOfWindow(const Vector2i& _mousePos) const {
	return {(int)(_mousePos.x - window.getPosition().x -  8),
			(int)(_mousePos.y - window.getPosition().y - 30)};
};

void C_Engine::resetViewsAndRenderBounds() {
    gameWorldView. reset(FloatRect(0.0f, 0.0f, (float)(window.getSize().x), (float)(window.getSize().y)));
    foregroundView.reset(FloatRect(0.0f, 0.0f, (float)(window.getSize().x), (float)(window.getSize().y)));
    guiView.       reset(FloatRect(0.0f, 0.0f, (float)(window.getSize().x), (float)(window.getSize().y)));
    xRenderBoundary = (int)(gameWorldView.getSize().x / 2) + 750;
    travelMenu.realignAccordingToView(guiView);
    brotherMenu.realignAccordingToView(guiView);
    inventoryMenu.realignAccordingToView(guiView);
    spellBeadOrbMenu.realignAccordingToView(guiView);
    workshopMenu.realignAccordingToView(guiView);
    healConfigOrb.realignAccordingToView(guiView);
};

void C_Engine::inputTriggersSpellOrbShot() {
    if (   !leftShiftButtonDown
        && playerSpellOrbLaunchCooldown <= 0.0f)
    {
        // read settings and prepare cost check and launching
        int effectiveHealingStrength{healingStrength};
        float effectiveplayerSpellOrbLaunchSpeed{playerSpellOrbLaunchSpeed / (float)pow(2, (int)castingSpeedSetting)};
        int effectiveSpellOrbLaunchSpellBeadCost{(healingStrength - 1) + (int)castingSpeedSetting};
        int* relevantResourcePool{currentLocation == TravelLocation::Campsite ?
                                    &stockpileResources.at(ResourceType::SpellBeads) :
                                    &partyResources.at(ResourceType::SpellBeads)};
        // if the player can't afford the boosted cast, do a regular one
        if (*relevantResourcePool < effectiveSpellOrbLaunchSpellBeadCost) {
            effectiveHealingStrength = 1;
            effectiveplayerSpellOrbLaunchSpeed = playerSpellOrbLaunchSpeed;
            effectiveSpellOrbLaunchSpellBeadCost = 0;
        }
        // do the launch with the determined values
        sf::Vector2f spellOrbMovement{(float)(relativeMousePosition.x) - (float)playerPosition,
                                      (float)(relativeMousePosition.y) - 400.0f};
        spellOrbs.push_back(new SpellOrb(Force::MenOfTheOrder,
                                         SpellOrbType::Heal,
                                         {(float)playerPosition, gameWorldView.getCenter().y},
                                         lengthenVector(normalizeVector(spellOrbMovement), 600.0f),
                                         5.0f,
                                         effectiveHealingStrength));
        playerSpellOrbLaunchCooldown = effectiveplayerSpellOrbLaunchSpeed;
        *relevantResourcePool -= effectiveSpellOrbLaunchSpellBeadCost;
        SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Spawn}, 3000.0f);
    }
};

void C_Engine::triggerEMP() {
    if (playerEMPCooldown <= 0.0f) {
        bool pricePaid{false};
        if (   currentLocation == TravelLocation::Campsite
            && stockpileResources.at(ResourceType::SpellBeads) >= 100) {
            stockpileResources.at(ResourceType::SpellBeads) -= 100;
            pricePaid = true;
        } else if (   currentLocation != TravelLocation::Campsite
                   && partyResources.at(ResourceType::SpellBeads) >= 100) {
            partyResources.at(ResourceType::SpellBeads) -= 100;
            pricePaid = true;
        }
        if (pricePaid) {
            emps.push_back(new EarieMagicPulse(Force::MenOfTheOrder, {(float)playerPosition, 400.0f}));
            playerEMPCooldown = playerEMPSpeed;
            SoundManager::playSound({SoundOrigin::EMP, SoundReason::Spawn}, 500.0f);
        }
    }
};

void C_Engine::togglePaused() {
    gamePaused = !gamePaused;
};

void C_Engine::toggleTravelMenu() {
    if (travelMenu.open) {
        travelMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
    } else {
        I_Menu* openIMenu{determineDominantMenu()};
        if (openIMenu != NULL)
            openIMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
        travelMenu.open = true;
        inventorySlotAttachedToCursor = -1;
    }
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
};

void C_Engine::toggleInventoryMenu() {
    if (inventoryMenu.open)
        inventoryMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
    else {
        I_Menu* openIMenu{determineDominantMenu()};
        if (openIMenu != NULL)
            openIMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
        inventoryMenu.open = true;
        refreshInventoryMenu();
        inventorySlotAttachedToCursor = -1;
    }
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
};

void C_Engine::toggleSpellBeadOrbMenu() {
    if (spellBeadOrbMenu.open)
        spellBeadOrbMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
    else {
        I_Menu* openIMenu{determineDominantMenu()};
        if (openIMenu != NULL)
            openIMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
        spellBeadOrbMenu.open = true;
        refreshSpellBeadOrbMenu();
        inventorySlotAttachedToCursor = -1;
    }
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
};

void C_Engine::toggleWorkshopMenu() {
    if (workshopMenu.open)
        workshopMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
    else {
        I_Menu* openIMenu{determineDominantMenu()};
        if (openIMenu != NULL)
            openIMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
        workshopMenu.open = true;
        refreshWorkshopMenu();
        inventorySlotAttachedToCursor = -1;
    }
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
};

void C_Engine::determineArrowHeadUnderMouse() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        Menu* menu{static_cast<Menu*>(openMenu)};
        for (unsigned int i{0}; i < menu->arrowHeads.size(); i++) {
            if (menu->arrowHeads.at(i)->containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow)) {
                arrowHeadUnderMouse = menu->arrowHeads.at(i);
                return;
            }
        }
    }
    arrowHeadUnderMouse = NULL;
};

void C_Engine::determineButtonUnderMouse() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        Menu* menu{static_cast<Menu*>(openMenu)};
        for (unsigned int i{0}; i < menu->buttons.size(); i++) {
            if (menu->buttons.at(i)->containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow)) {
                buttonUnderMouse = menu->buttons.at(i);
                return;
            }
        }
    }
    buttonUnderMouse = NULL;
};

void C_Engine::determineBrotherUnderMouse() {
    for (unsigned int i{0}; i < brothers.size(); i++) {
        if (   brothers.at(i)->containsMouseAt(relativeMousePosition)
            && (   brothers.at(i)->inParty
                || currentLocation == TravelLocation::Campsite)) {
            brotherUnderMouse = brothers.at(i);
            return;
        }
    }
    brotherUnderMouse = NULL;
};

void C_Engine::determineInventoryCardUnderMouse() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        Menu* menu{static_cast<Menu*>(openMenu)};
        for (unsigned int i{0}; i < menu->inventoryCards.size(); i++) {
            if (menu->inventoryCards.at(i)->containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow)) {
                inventoryCardUnderMouse = menu->inventoryCards.at(i);
                return;
            }
        }
        if (   menu == &workshopMenu
            || menu == &spellBeadOrbMenu)
        {
            CraftingBuildingMenu* workshopMenu{static_cast<CraftingBuildingMenu*>(menu)};
            for (unsigned int i{0}; i < workshopMenu->secondaryInventoryCards.size(); i++) {
                if (workshopMenu->secondaryInventoryCards.at(i)->containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow)) {
                    inventoryCardUnderMouse = workshopMenu->secondaryInventoryCards.at(i);
                    return;
                }
            }
        }
    }
    inventoryCardUnderMouse = NULL;
};

void C_Engine::determineMenuUnderMouse() {
    menuUnderMouse = NULL;
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL)
        if (openMenu->containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow))
            menuUnderMouse = static_cast<Menu*>(openMenu);
};

void C_Engine::determineBuildingUnderMouse() {
    if (   currentLocation == TravelLocation::Campsite
        && workshop->containsMouseAt(relativeMousePosition)
        && (   workshop->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || workshop->constructionPoints > 0
            || workshop->level > 0))
        buildingUnderMouse = workshop;
    else if (   currentLocation == TravelLocation::Campsite
        && spellBeadOrb->containsMouseAt(relativeMousePosition)
        && (   spellBeadOrb->depositedResourcesForConstruction.at(ResourceType::Wood) > 0
            || spellBeadOrb->constructionPoints > 0
            || spellBeadOrb->level > 0))
        buildingUnderMouse = spellBeadOrb;
    else
        buildingUnderMouse = NULL;
};

void C_Engine::determineResourceIconUnderMouse() {
    for (unsigned int i{0}; i < resourceIcons.size(); i++) {
        if (resourceIcons.at(i).containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow)) {
            resourceIconUnderMouse = &resourceIcons.at(i);
            return;
        }
    }
    resourceIconUnderMouse = NULL;
};

void C_Engine::leftClick() {
    if (   inventoryCardUnderMouse != NULL
        && inventoryCardUnderMouse->enabled) {
        executeButtonFunction(inventoryCardUnderMouse->buttonFunction);
        return;
    }
    if (   buttonUnderMouse != NULL
        && buttonUnderMouse->enabled) {
        executeButtonFunction(buttonUnderMouse->function);
        return;
    }
    if (   arrowHeadUnderMouse != NULL
        && arrowHeadUnderMouse->enabled) {
        executeButtonFunction(arrowHeadUnderMouse->function);
        return;
    }
    if (   brotherUnderMouse != NULL
        && inventorySlotAttachedToCursor >= 0
        && inventorySlotAttachedToCursor < inventory.size())
    
    {
        I_Equipment* equipment{inventory.at(inventorySlotAttachedToCursor)};
        if (   brotherUnderMouse->mainHandWeaponOrTool == NULL
            || brotherUnderMouse->mainHandWeaponOrTool->twoHander == false
            || equipment->type != EquipmentType::Shield)
        {
            if (equipment->brother != brotherUnderMouse) {
                if (equipment->brother != NULL)
                    divorce(equipment->brother, equipment);
                marry(brotherUnderMouse, equipment);
                SoundManager::playSound({SoundOrigin::Gui, SoundReason::EquipPutDown}, 0.0f);
            }
            inventorySlotAttachedToCursor = -1;
            return;
        } else {
            Notification* notification{new Notification(
                {0.0f, 0.0f},
                "Brother " + brotherUnderMouse->name +  " is wielding a two hander.",
                &Atlas::warningNotificationTextFillColor)};
            notification->age = 1.0f;
            notifications.push_back(notification);
            SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 0.0f);
            return;
        }
    }
    if (   currentLocation == TravelLocation::Campsite
        && !gamePaused
        && (   brotherMenu.open
            || determineDominantMenu() == NULL)
        && menuUnderMouse == NULL
        && brotherUnderMouse != NULL
        && !rightMouseButtonDown) {
        openBrotherMenu(brotherUnderMouse);
        return;
    }
    if (   currentLocation == TravelLocation::Campsite
        && buildingUnderMouse == workshop
        && menuUnderMouse == NULL)
    {
        I_Menu* openMenu{determineDominantMenu()};
        if (openMenu == NULL)
            workshopMenu.open = true;
        else {
            if (openMenu == &workshopMenu)
                workshopMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
            else {
                openMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
                workshopMenu.open = true;
            }
        }
    }
    if (   currentLocation == TravelLocation::Campsite
        && buildingUnderMouse == spellBeadOrb
        && menuUnderMouse == NULL)
    {
        I_Menu* openMenu{determineDominantMenu()};
        if (openMenu == NULL)
            spellBeadOrbMenu.open = true;
        else {
            if (openMenu == &workshopMenu)
                spellBeadOrbMenu.recursiveClose(RecursiveMenuCloseMode::SubMenues);
            else {
                openMenu->recursiveClose(RecursiveMenuCloseMode::BothSubAndParentMenues);
                spellBeadOrbMenu.open = true;
            }
        }
    }
    if (   !gamePaused
        && healConfigOrb.containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow))
    {
        if (healingStrength < 3)
            healingStrength++;
        else
            healingStrength = 1;
        SoundManager::playSound({SoundOrigin::Gui, SoundReason::TweakSetting}, 800.0f);
    }
};

void C_Engine::rightClick() {
    inventorySlotAttachedToCursor = -1;
    if (   !gamePaused
        && healConfigOrb.containsMouseAt(mousePosRelativeToTopLeftCornerOfWindow))
    {
        if (castingSpeedSetting == CastingSpeedSetting::Slow)
            castingSpeedSetting = CastingSpeedSetting::Medium;
        else if (castingSpeedSetting == CastingSpeedSetting::Medium)
            castingSpeedSetting = CastingSpeedSetting::Fast;
        else if (castingSpeedSetting == CastingSpeedSetting::Fast)
            castingSpeedSetting = CastingSpeedSetting::Slow;
        SoundManager::playSound({SoundOrigin::Gui, SoundReason::TweakSetting}, 800.0f);
    }
};

void C_Engine::executeButtonFunction(const ButtonFunction& _function) {
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
    switch (_function) {
        case ButtonFunction::None:
            break;
        case ButtonFunction::ChooseCampsiteForTravel:
            travelToCampsite();
            break;
        case ButtonFunction::ChooseEasyWoodsForTravel:
            travelToEasyWoods();
            break;
        case ButtonFunction::ChooseHarderWoodsForTravel:
            travelToHarderWoods();
            break;
        case ButtonFunction::ChooseWebbyWoodsForTravel:
            travelToWebbyWoods();
            break;
        case ButtonFunction::Escape:
            if (   (   brotherMenu.open
                    && !gamePaused)
                || !brotherMenu.open)
            escape();
            break;
        case ButtonFunction::OpenSubMenu1:
            if (   brotherMenu.open
                && !gamePaused)
                brotherMenu.subMenus.at(0).open = true;
            break;
        case ButtonFunction::OpenSubMenu2:
            if (   brotherMenu.open
                && !gamePaused)
                brotherMenu.subMenus.at(1).open = true;
            break;
        case ButtonFunction::OpenSubMenu3:
            if (   brotherMenu.open
                && !gamePaused)
                brotherMenu.subMenus.at(2).open = true;
            break;
        case ButtonFunction::OpenSubMenu4:
            if (   brotherMenu.open
                && !gamePaused)
                brotherMenu.subMenus.at(3).open = true;
            break;
        case ButtonFunction::OpenSubMenu5:
            if (   brotherMenu.open
                && !gamePaused)
                brotherMenu.subMenus.at(4).open = true;
            break;
        case ButtonFunction::ChooseNoPosition:
            choosePositionForBrotherInMenu(-99);
            break;
        case ButtonFunction::ChoosePositionFront1:
            choosePositionForBrotherInMenu(0);
            break;
        case ButtonFunction::ChoosePositionFront2:
            choosePositionForBrotherInMenu(1);
            break;
        case ButtonFunction::ChoosePositionFront3:
            choosePositionForBrotherInMenu(2);
            break;
        case ButtonFunction::ChoosePositionFront4:
            choosePositionForBrotherInMenu(3);
            break;
        case ButtonFunction::ChoosePositionBack1:
            choosePositionForBrotherInMenu(4);
            break;
        case ButtonFunction::ChoosePositionBack2:
            choosePositionForBrotherInMenu(5);
            break;
        case ButtonFunction::ChoosePositionBack3:
            choosePositionForBrotherInMenu(6);
            break;
        case ButtonFunction::CommitResourcesToConstruction:
            if (stockpileResources.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction) {
                if (workshopMenu.open) {
                    workshop->depositedResourcesForConstruction.at(ResourceType::Wood) += Atlas::woodNeededPerConstruction;
                    stockpileResources.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
                    refreshWorkshopMenu();
                } else if (spellBeadOrbMenu.open) {
                    spellBeadOrb->depositedResourcesForConstruction.at(ResourceType::Wood) += Atlas::woodNeededPerConstruction;
                    stockpileResources.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
                    refreshSpellBeadOrbMenu();
                }
            }
            break;
        case ButtonFunction::OpenInventoryMenuForBrotherEquipmentSubMenu:
            inventoryMenu.open = true;
            refreshInventoryMenu();
            break;
        case ButtonFunction::EnqueueItemRecipeIntoCraftingDeque:
            enqueueItemRecipeIntoCraftingQueue();
            break;
        case ButtonFunction::EquipItem1:
            executeButtonFunctionEquipItem(0);
            break;
        case ButtonFunction::EquipItem2:
            executeButtonFunctionEquipItem(1);
            break;
        case ButtonFunction::EquipItem3:
            executeButtonFunctionEquipItem(2);
            break;
        case ButtonFunction::EquipItem4:
            executeButtonFunctionEquipItem(3);
            break;
        case ButtonFunction::ToggleRoleBuilder:
            brotherMenu.brother->toggleRole(BrotherRole::Builder);
            openBrotherMenu(brotherMenu.brother);
            break;
        case ButtonFunction::ToggleRoleHerbHarvester:
            brotherMenu.brother->toggleRole(BrotherRole::HerbHarvester);
            openBrotherMenu(brotherMenu.brother);
            break;
        case ButtonFunction::ToggleRoleWoodCrafter:
            brotherMenu.brother->toggleRole(BrotherRole::WoodCrafter);
            openBrotherMenu(brotherMenu.brother);
            break;
        case ButtonFunction::ToggleRoleWoodHarvester:
            brotherMenu.brother->toggleRole(BrotherRole::WoodHarvester);
            openBrotherMenu(brotherMenu.brother);
            break;
        case ButtonFunction::ToggleRoleSpellBeadCrafter:
            brotherMenu.brother->toggleRole(BrotherRole::SpellBeadCrafter);
            openBrotherMenu(brotherMenu.brother);
            break;
        case ButtonFunction::ScrollLeft:
            scrollLeft();
            break;
        case ButtonFunction::ScrollRight:
            scrollRight();
            break;
        case ButtonFunction::UnequipShield:
            if (brotherMenu.brother->shield != NULL) {
                divorce(brotherMenu.brother, brotherMenu.brother->shield);
                refreshBrotherMenu(brotherMenu.brother);
            }
            break;
        case ButtonFunction::UnequipWeaponOrTool:
            if (brotherMenu.brother->mainHandWeaponOrTool != NULL) {
                divorce(brotherMenu.brother, brotherMenu.brother->mainHandWeaponOrTool);
                refreshBrotherMenu(brotherMenu.brother);
            }
            break;
        case ButtonFunction::UnqueueItemRecipeFromCraftingDeque:
            unqueueItemRecipeFromCraftingQueue();
            break;
        default:
            std::cout << "ERROR in input.cpp->C_Engine::executeButtonFunction on line #" << __LINE__ << ". Unknown buttonFunction." << std::endl;
            break;
    }
};

void C_Engine::executeButtonFunctionEquipItem(const int& _indexOffset) {
    if (   brotherMenu.open
        && brotherMenu.subMenus.at(0).open
        && inventoryMenu.open
        && brotherMenu.brother != NULL)
    {
        I_Equipment* equipment{inventory.at(inventoryMenu.scrollFrom + _indexOffset)};
        if (   brotherMenu.brother->mainHandWeaponOrTool == NULL
            || brotherMenu.brother->mainHandWeaponOrTool->twoHander == false
            || equipment->type != EquipmentType::Shield)
        {
            if (equipment->brother != brotherMenu.brother) {
                if (equipment->brother != NULL)
                    divorce(equipment->brother, equipment);
                marry(brotherMenu.brother, equipment);
                refreshBrotherMenu(brotherMenu.brother);
                inventoryMenu.close();
            } else {
                Notification* notification{new Notification(
                    {0.0f, 0.0f},
                    "Brother " + brotherMenu.brother->name +  " is already equipped with that.",
                    &Atlas::warningNotificationTextFillColor)};
                notification->age = 1.0f;
                notifications.push_back(notification);
            }
        } else {
            Notification* notification{new Notification(
                {0.0f, 0.0f},
                "Brother " + brotherMenu.brother->name +  " is wielding a two hander.",
                &Atlas::warningNotificationTextFillColor)};
            notification->age = 1.0f;
            notifications.push_back(notification);
        }
    }
    if (   !brotherMenu.open
        && inventoryMenu.open) {
        inventoryMenu.close();
        inventorySlotAttachedToCursor = inventoryMenu.scrollFrom + _indexOffset;
        SoundManager::playSound({SoundOrigin::Gui, SoundReason::EquipPickUp}, 0.0f);
    }
};

void C_Engine::escape() {
    if (gamePaused) {
        gamePaused = false;
        return;
    }
    I_Menu* menu{determineDominantMenu()};
    if (menu != NULL)
        menu->close();
};

void C_Engine::travelToEasyWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateEasyForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu.open = false;
    currentLocation = TravelLocation::EasyWoods;
    inMissionSecondsClock = 0.0f;
    inMissionMinutesClock = 0;
    respawnTriggeredAt = 0;
};

void C_Engine::travelToHarderWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateHarderForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu.open = false;
    currentLocation = TravelLocation::HarderWoods;
    inMissionSecondsClock = 0.0f;
    inMissionMinutesClock = 0;
    respawnTriggeredAt = 0;
};

void C_Engine::travelToWebbyWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateWebbyForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu.open = false;
    currentLocation = TravelLocation::WebbyWoods;
    inMissionSecondsClock = 0.0f;
    inMissionMinutesClock = 0;
    respawnTriggeredAt = 0;
};

void C_Engine::travelToCampsite() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateCampsiteLevel();
    stockpilePartyResources();
    reviveTheFallen();
    spawnPlayerIntoLevel();
    removeIncapacitatedBrothersFromParty();
    rePositionInactiveBrothersAtCampsite();
    rePositionPartyAtCampsite();
    travelMenu.open = false;
    currentLocation = TravelLocation::Campsite;
};

void C_Engine::stockpilePartyResources() {
    stockpileResources.at(ResourceType::Arrows    ) += partyResources.at(ResourceType::Arrows    );
    stockpileResources.at(ResourceType::Herbs     ) += partyResources.at(ResourceType::Herbs     );
    stockpileResources.at(ResourceType::SpellBeads) += partyResources.at(ResourceType::SpellBeads);
    stockpileResources.at(ResourceType::Wood      ) += partyResources.at(ResourceType::Wood      );
    partyResources.at(ResourceType::Arrows    ) = 0;
    partyResources.at(ResourceType::Herbs     ) = 0;
    partyResources.at(ResourceType::SpellBeads) = 0;
    partyResources.at(ResourceType::Wood      ) = 0;
};

void C_Engine::takeResourcesOntoAdventure() {
    if (currentLocation == TravelLocation::Campsite) {
        partyResources.at(ResourceType::SpellBeads) = (int)((float)stockpileResources.at(ResourceType::SpellBeads) * 0.9f);
        stockpileResources.at(ResourceType::SpellBeads) -= partyResources.at(ResourceType::SpellBeads);
        partyResources.at(ResourceType::Arrows) = (int)((float)stockpileResources.at(ResourceType::Arrows) * 0.9f);
        stockpileResources.at(ResourceType::Arrows) -= partyResources.at(ResourceType::Arrows);
    }
};

void C_Engine::removeIncapacitatedBrothersFromParty() {
    for (unsigned int i{0}; i < party.size(); i++) {
        if (   party.at(i) != NULL
            && party.at(i)->hp == 0) {
            party.at(i)->inParty = false;
            party.at(i) = NULL;
        }
    }
};

void C_Engine::rePositionInactiveBrothersAtCampsite() {
    for (unsigned int i{0}; i < brothers.size(); i++) {
        if (   brothers.at(i) != NULL
            && !brothers.at(i)->inParty
            && brothers.at(i)->activeOrder != OrderType::SwingBuildingHammer
            && brothers.at(i)->activeOrder != OrderType::SwingCraftingHammer
            && brothers.at(i)->activeOrder != OrderType::SwingSpellBeadCrafter
            && brothers.at(i)->activeOrder != OrderType::ConstructBuilding
            && brothers.at(i)->activeOrder != OrderType::CraftItem
            && brothers.at(i)->activeOrder != OrderType::CraftSpellBeads)
        {
            brothers.at(i)->activeOrder = OrderType::Rest;
            brothers.at(i)->position = brothers.at(i)->restingPosition;
            if (brothers.at(i)->position < 0)
                brothers.at(i)->facingRight = true;
            else
                brothers.at(i)->facingRight = false;
        }
    }
};

void C_Engine::rePositionPartyAtCampsite() {
    for (unsigned int i{0}; i <= 3; i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::None;
            party.at(i)->position = ((-4 + (int)i) * Atlas::distanceBetweenPositions);
            if (party.at(i)->position < 0)
                party.at(i)->facingRight = true;
            else
                party.at(i)->facingRight = false;
        }
    }
    for (unsigned int i{4}; i < party.size(); i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::None;
            party.at(i)->position = ((-3 + (int)i) * Atlas::distanceBetweenPositions);
            if (party.at(i)->position < 0)
                party.at(i)->facingRight = true;
            else
                party.at(i)->facingRight = false;
        }
    }
};

void C_Engine::reviveTheFallen() {
    for (unsigned int i{0}; i < party.size(); i++) {
        if (   party.at(i) != NULL
            && party.at(i)->hp == 0)
            reviveFallenBrother(party.at(i));
    }
};

void C_Engine::reviveFallenBrother(Brother* _brother) {
    if (stockpileResources.at(ResourceType::Herbs) >= revivalCost) {
        _brother->hp++;
        stockpileResources.at(ResourceType::Herbs) -= revivalCost;
        notifications.push_back(new Notification({0.0f, 0.0f}, "Brother " + _brother->name +  " was revived for " + std::to_string(revivalCost) + " herbs.", &Atlas::pleasentNotificationTextFillColor));
    }
};

void C_Engine::choosePositionForBrotherInMenu(const int& _posNum) {
    int partyPos{ascertainPartyPosition(brotherMenu.brother)};
    if (partyPos != -99)
        party.at(partyPos) = NULL;
    if (_posNum == -99) {
        brotherMenu.brother->inParty = false;
        brotherMenu.brother->activeOrder = OrderType::Rest;
    } else {
        if (party.at(_posNum) != NULL)
            party.at(_posNum)->inParty = false;
        party.at(_posNum) = brotherMenu.brother;
        brotherMenu.brother->inParty = true;
    }
    rePositionInactiveBrothersAtCampsite();
    rePositionPartyAtCampsite();
    openBrotherMenu(brotherMenu.brother);
};

void C_Engine::openBrotherMenu(Brother* _brother) {
    refreshBrotherMenu(_brother);
    brotherMenu.open = true;
};

int C_Engine::ascertainPartyPosition(Brother* _brother) {
    for (unsigned int i{0}; i < party.size(); i++) {
        if (party.at(i) == _brother)
            return i;
    }
    return -99;
};

String C_Engine::convertPartyPositionToString(const int& _position) {
    switch (_position) {
        case -99:
            return "- none -";
        case 0:
            return "Front 1";
        case 1:
            return "Front 2";
        case 2:
            return "Front 3";
        case 3:
            return "Front 4";
        case 4:
            return "Back 1";
        case 5:
            return "Back 2";
        case 6:
            return "Back 3";
        default:
            std::cout << "ERROR in input.cpp -> C_Engine::convertPartyPositionToString on line #" << __LINE__ << ". Unknown partyPosition." << std::endl;
            break;
    }
    return "<Unknown>";
};

void C_Engine::scrollLeft() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        openMenu->scrollLeft();
        if (openMenu == &inventoryMenu)
            refreshInventoryMenu();
        else if (openMenu == &workshopMenu)
            refreshWorkshopMenu();
    }
};

void C_Engine::scrollRight() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        openMenu->scrollRight();
        if (openMenu == &inventoryMenu)
            refreshInventoryMenu();
        else if (openMenu == &workshopMenu)
            refreshWorkshopMenu();
    }
};

I_Menu* C_Engine::determineDominantMenu() {
    I_Menu* openMenu{travelMenu.getOpenMenu()};
    if (openMenu != NULL)
        return openMenu;
    openMenu = inventoryMenu.getOpenMenu();
    if (openMenu != NULL)
        return openMenu;
    openMenu = brotherMenu.getOpenMenu();
    if (openMenu != NULL)
        return openMenu;
    openMenu = spellBeadOrbMenu.getOpenMenu();
    if (openMenu != NULL)
        return openMenu;
    return workshopMenu.getOpenMenu();
};

void C_Engine::enqueueItemRecipeIntoCraftingQueue() {
    if (   inventoryCardUnderMouse != NULL
        && inventoryCardUnderMouse->buildingType != BuildingType::None
        && inventoryCardUnderMouse->itemName != ItemName::None)
    {
        std::map<ResourceType, int>* recipe{&Atlas::recipes.at(inventoryCardUnderMouse->buildingType)
                                                           .at(inventoryCardUnderMouse->itemName)};
        for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
            if (stockpileResources.at(it->first) < it->second) {
                notifications.push_back(new Notification({0.0f, 0.0f}, "Insufficient " + convertResourceTypeToString(it->first), &Atlas::warningNotificationTextFillColor));
                return;
            }
        }
        if (inventoryCardUnderMouse->buildingType == BuildingType::Workshop) {
            workshop->craftingDeque.push_back({workshop, inventoryCardUnderMouse->itemName});
            for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
                stockpileResources.at(it->first) -= it->second;
                workshop->depositedResourcesForCrafting.at(it->first) += it->second;
            }
            refreshWorkshopMenu();
        } else if (inventoryCardUnderMouse->buildingType == BuildingType::SpellBeadOrb) {
            spellBeadOrb->craftingDeque.push_back({spellBeadOrb, inventoryCardUnderMouse->itemName});
            for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
                stockpileResources.at(it->first) -= it->second;
                spellBeadOrb->depositedResourcesForCrafting.at(it->first) += it->second;
            }
            refreshSpellBeadOrbMenu();
        }
    }
};

void C_Engine::unqueueItemRecipeFromCraftingQueue() {
    if (   inventoryCardUnderMouse != NULL
        && inventoryCardUnderMouse->buildingType != BuildingType::None
        && inventoryCardUnderMouse->itemName != ItemName::None)
    {
        std::map<ResourceType, int>* recipe{&Atlas::recipes.at(inventoryCardUnderMouse->buildingType)
                                                           .at(inventoryCardUnderMouse->itemName)};
        bool unqueued{false};
        if (   inventoryCardUnderMouse->buildingType == BuildingType::Workshop
            && inventoryCardUnderMouse->auxiliaryReferenceIndex == 0
            && workshop->craftingDeque.front().craftingStepProgress == 0
            && workshop->craftingDeque.front().overAllProgress == 0
            && thereAreNoBrothersCurrentlyWithThisOrder(OrderType::SwingCraftingHammer)) {
            workshop->craftingDeque.erase(workshop->craftingDeque.begin() + inventoryCardUnderMouse->auxiliaryReferenceIndex);
            unqueued = true;
        } else if (   inventoryCardUnderMouse->buildingType == BuildingType::SpellBeadOrb
            && inventoryCardUnderMouse->auxiliaryReferenceIndex == 0
            && spellBeadOrb->craftingDeque.front().craftingStepProgress == 0
            && spellBeadOrb->craftingDeque.front().overAllProgress == 0
            && thereAreNoBrothersCurrentlyWithThisOrder(OrderType::SwingSpellBeadCrafter)) {
            spellBeadOrb->craftingDeque.erase(spellBeadOrb->craftingDeque.begin() + inventoryCardUnderMouse->auxiliaryReferenceIndex);
            unqueued = true;
        }
        if (   inventoryCardUnderMouse->buildingType == BuildingType::Workshop
            && inventoryCardUnderMouse->auxiliaryReferenceIndex > 0
            && inventoryCardUnderMouse->auxiliaryReferenceIndex < workshop->craftingDeque.size())
        {
            workshop->craftingDeque.erase(workshop->craftingDeque.begin() + inventoryCardUnderMouse->auxiliaryReferenceIndex);
            unqueued = true;
        } else if (   inventoryCardUnderMouse->buildingType == BuildingType::SpellBeadOrb
                   && inventoryCardUnderMouse->auxiliaryReferenceIndex > 0
                   && inventoryCardUnderMouse->auxiliaryReferenceIndex < spellBeadOrb->craftingDeque.size())
        {
            spellBeadOrb->craftingDeque.erase(spellBeadOrb->craftingDeque.begin() + inventoryCardUnderMouse->auxiliaryReferenceIndex);
            unqueued = true;
        }
        if (unqueued) {
            if (inventoryCardUnderMouse->buildingType == BuildingType::Workshop) {
                for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
                    stockpileResources.at(it->first) += it->second;
                    workshop->depositedResourcesForCrafting.at(it->first) -= it->second;
                }
                refreshWorkshopMenu();
            } else if (inventoryCardUnderMouse->buildingType == BuildingType::SpellBeadOrb) {
                for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
                    stockpileResources.at(it->first) += it->second;
                    spellBeadOrb->depositedResourcesForCrafting.at(it->first) -= it->second;
                }
                refreshSpellBeadOrbMenu();
            }
        }
    }
};

bool C_Engine::thereAreNoBrothersCurrentlyWithThisOrder(const OrderType& _orderType) {
    for (unsigned int i{0}; i < brothers.size(); i++) {
        if (brothers.at(i)->activeOrder == _orderType)
            return false;
    }
    return true;
};