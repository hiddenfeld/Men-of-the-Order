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
        && inventorySlotAttachedToCursor < inventory.size()) {
        I_Equipment* equipment{inventory.at(inventorySlotAttachedToCursor)};
        if (equipment->brother != brotherUnderMouse) {
            if (equipment->brother != NULL)
                divorce(equipment->brother, equipment);
            marry(brotherUnderMouse, equipment);
            SoundManager::playSound({SoundOrigin::Gui, SoundReason::EquipPutDown}, 0.0f);
        }
        inventorySlotAttachedToCursor = -1;
        return;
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
        case ButtonFunction::EnqueueItemRecipeIntoCraftingQueue:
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
                loadBrotherMenu(brotherMenu.brother);
            }
            break;
        case ButtonFunction::UnequipWeaponOrTool:
            if (brotherMenu.brother->mainHandWeaponOrTool != NULL) {
                divorce(brotherMenu.brother, brotherMenu.brother->mainHandWeaponOrTool);
                loadBrotherMenu(brotherMenu.brother);
            }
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
        if (equipment->brother != NULL)
            divorce(equipment->brother, equipment);
        marry(brotherMenu.brother, equipment);
        loadBrotherMenu(brotherMenu.brother);
        inventoryMenu.close();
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
    generateHarderForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu.open = false;
    currentLocation = TravelLocation::HarderWoods;
    inMissionSecondsClock = 0.0f;
    inMissionMinutesClock = 0;
    respawnTriggeredAt = 0;
};

void C_Engine::travelToCampsite() {
    clearLevel();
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
    stockpileResources.at(ResourceType::Herbs     ) += partyResources.at(ResourceType::Herbs     );
    stockpileResources.at(ResourceType::SpellBeads) += partyResources.at(ResourceType::SpellBeads);
    stockpileResources.at(ResourceType::Wood      ) += partyResources.at(ResourceType::Wood      );
    partyResources.at(ResourceType::Herbs     ) = 0;
    partyResources.at(ResourceType::SpellBeads) = 0;
    partyResources.at(ResourceType::Wood      ) = 0;
};

void C_Engine::takeResourcesOntoAdventure() {
    if (currentLocation == TravelLocation::Campsite) {
        partyResources.at(ResourceType::SpellBeads) = (int)((float)stockpileResources.at(ResourceType::SpellBeads) * 0.9f);
        stockpileResources.at(ResourceType::SpellBeads) -= partyResources.at(ResourceType::SpellBeads);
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
            && brothers.at(i)->activeOrder != OrderType::ConstructBuilding)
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
    loadBrotherMenu(_brother);
    brotherMenu.open = true;
};

void C_Engine::loadBrotherMenu(Brother* _brother) {
    brotherMenu.brother = _brother;
    brotherMenu.headline.setString("Brother " + _brother->name);
    brotherMenu.subMenus.at(0).headline.setString("Brother " + _brother->name + " - Equipment");
    brotherMenu.subMenus.at(1).headline.setString("Brother " + _brother->name + " - Position");
    brotherMenu.subMenus.at(2).headline.setString("Brother " + _brother->name + " - Role");
    brotherMenu.subMenus.at(3).headline.setString("Brother " + _brother->name + " - Statistics");
    brotherMenu.subMenus.at(4).headline.setString("Brother " + _brother->name + " - Skills");

    brotherMenu.subMenus.at(0).table.clear();
    brotherMenu.subMenus.at(0).table.push_back({"Main hand - - - - - - - - - - - - -", ""});
    if (_brother->mainHandWeaponOrTool != NULL) {
        brotherMenu.subMenus.at(0).table.push_back({"- " + convertEquipmentTypeToString(_brother->mainHandWeaponOrTool->type) + " - " + convertItemNameToString(_brother->mainHandWeaponOrTool->itemName), ""});
        brotherMenu.subMenus.at(0).table.push_back({"- " + Atlas::itemDescriptions.at(_brother->mainHandWeaponOrTool->itemName), ""});
        brotherMenu.subMenus.at(0).table.push_back({"- Durability", std::to_string(_brother->mainHandWeaponOrTool->durability)});
        if (_brother->mainHandWeaponOrTool->type == EquipmentType::Weapon)
            brotherMenu.subMenus.at(0).table.push_back({"- Damage", std::to_string(static_cast<Sword*>(_brother->mainHandWeaponOrTool)->damage)});
        brotherMenu.subMenus.at(0).buttons.at(0)->enabled = true;
    } else {
        brotherMenu.subMenus.at(0).table.push_back({" - none - ", ""});
        brotherMenu.subMenus.at(0).buttons.at(0)->enabled = false;
    }
    brotherMenu.subMenus.at(0).table.push_back({"", ""});
    brotherMenu.subMenus.at(0).table.push_back({"Shield hand - - - - - - - - - - - - -", ""});
    if (_brother->shield != NULL) {
        brotherMenu.subMenus.at(0).table.push_back({"- " + convertEquipmentTypeToString(_brother->shield->type) + " - " + convertItemNameToString(_brother->shield->itemName), ""});
        brotherMenu.subMenus.at(0).table.push_back({"- " + Atlas::itemDescriptions.at(_brother->shield->itemName), ""});
        brotherMenu.subMenus.at(0).table.push_back({"- Durability", std::to_string(_brother->shield->durability)});
        brotherMenu.subMenus.at(0).table.push_back({"- Block value", std::to_string(_brother->shield->blockValue)});
        if (_brother->shield->blockingAcceleration != 0.0f)
            brotherMenu.subMenus.at(0).table.push_back({"- Block cooldown", std::to_string((int)(100.0f - 100.0f * _brother->shield->blockingAcceleration)) + "%"});
        if (_brother->shield->slowDown != 0.0f)
            brotherMenu.subMenus.at(0).table.push_back({"- Slow down", std::to_string((int)(_brother->shield->slowDown * 100.0f)) + "%"});
        brotherMenu.subMenus.at(0).buttons.at(1)->enabled = true;
    } else {
        brotherMenu.subMenus.at(0).table.push_back({" - none - ", ""});
        brotherMenu.subMenus.at(0).buttons.at(1)->enabled = false;
    }

    int partyPosition{ascertainPartyPosition(_brother)};
    brotherMenu.subMenus.at(1).table.clear();
    brotherMenu.subMenus.at(1).table.push_back({"Current position:"     , convertPartyPositionToString(partyPosition)});

    brotherMenu.subMenus.at(2).table.clear();
    brotherMenu.subMenus.at(2).table.push_back({"Herb harvester:"       , _brother->roles.at(BrotherRole::HerbHarvester)    ? "Yes" : "No"});
    brotherMenu.subMenus.at(2).table.push_back({"Wood harvester:"       , _brother->roles.at(BrotherRole::WoodHarvester)    ? "Yes" : "No"});
    brotherMenu.subMenus.at(2).table.push_back({"Builder:"              , _brother->roles.at(BrotherRole::Builder)          ? "Yes" : "No"});
    brotherMenu.subMenus.at(2).table.push_back({"Wood crafter:"         , _brother->roles.at(BrotherRole::WoodCrafter)      ? "Yes" : "No"});
    brotherMenu.subMenus.at(2).table.push_back({"Spell bead crafter:"   , _brother->roles.at(BrotherRole::SpellBeadCrafter) ? "Yes" : "No"});

    brotherMenu.subMenus.at(3).table.clear();
    brotherMenu.subMenus.at(3).table.push_back({"Hit points"            , std::to_string(_brother->hp) + " / " + std::to_string(_brother->maxHp)});
    brotherMenu.subMenus.at(3).table.push_back({"Base melee damage"     , std::to_string(_brother->attackDamage)});
    brotherMenu.subMenus.at(3).table.push_back({"Total melee damage"    , std::to_string(_brother->getTotalAttackDamage())});
    std::string swingSpeed;
    if (_brother->swingSpeedExtra == 0.0f)
        swingSpeed = formCropStr(_brother->swingSpeed) + "s";
    else
        swingSpeed = formCropStr(_brother->swingSpeed + _brother->swingSpeedExtra) + "s (" + formCropStr(_brother->swingSpeed) + "s + " + formCropStr(_brother->swingSpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Swing speed"           , swingSpeed});
    std::string swingRecoverySpeed;
    if (_brother->swingRecoverySpeedExtra == 0.0f)
        swingRecoverySpeed = formCropStr(_brother->swingRecoverySpeed) + "s";
    else
        swingRecoverySpeed = formCropStr(_brother->swingRecoverySpeed + _brother->swingRecoverySpeedExtra) + "s (" + formCropStr(_brother->swingRecoverySpeed) + "s + " + formCropStr(_brother->swingRecoverySpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Swing recovery speed"  , swingRecoverySpeed});
    brotherMenu.subMenus.at(3).table.push_back({"Attack range"          , std::to_string(_brother->attackRange)});
    brotherMenu.subMenus.at(3).table.push_back({"Chance to hit"         , std::to_string(_brother->getSkillLevel(SkillName::Hitting))});
    brotherMenu.subMenus.at(3).table.push_back({"Chance to block"       , std::to_string(_brother->getSkillLevel(SkillName::Blocking))});
    std::string movementSpeed;
    if (_brother->movementSpeedExtra == 0)
        movementSpeed = std::to_string(_brother->movementSpeed);
    else
        movementSpeed = std::to_string(_brother->movementSpeed + _brother->movementSpeedExtra) + " (" + std::to_string(_brother->movementSpeed) + " + " + std::to_string(_brother->movementSpeedExtra) + ")";
    brotherMenu.subMenus.at(3).table.push_back({"Movement speed"        , movementSpeed});
    std::string blockSpeed;
    if (_brother->blockSpeedExtra == 0.0f)
        blockSpeed = formCropStr(_brother->blockSpeed) + "s";
    else
        blockSpeed = formCropStr(_brother->blockSpeed + _brother->blockSpeedExtra) + "s (" + formCropStr(_brother->blockSpeed) + "s + " + formCropStr(_brother->blockSpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Block speed"           , blockSpeed});
    std::string harvestSpeed;
    if (_brother->harvestSpeedExtra == 0.0f)
        harvestSpeed = formCropStr(_brother->harvestSpeed) + "s";
    else
        harvestSpeed = formCropStr(_brother->harvestSpeed + _brother->harvestSpeedExtra) + "s (" + formCropStr(_brother->harvestSpeed) + "s + " + formCropStr(_brother->harvestSpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Harvest speed"         , harvestSpeed});
    std::string spellBeadCraftingSpeed;
    if (_brother->spellBeadCraftingSpeedExtra == 0.0f)
        spellBeadCraftingSpeed = formCropStr(_brother->spellBeadCraftingSpeed) + "s";
    else
        spellBeadCraftingSpeed = formCropStr(_brother->spellBeadCraftingSpeed + _brother->spellBeadCraftingSpeedExtra) + "s (" + formCropStr(_brother->spellBeadCraftingSpeed) + "s + " + formCropStr(_brother->spellBeadCraftingSpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Spell bead crafting speed", spellBeadCraftingSpeed});
    std::string spellBeadCraftingRecoverySpeed;
    if (_brother->spellBeadCraftingRecoverySpeedExtra == 0.0f)
        spellBeadCraftingRecoverySpeed = formCropStr(_brother->spellBeadCraftingRecoverySpeed) + "s";
    else
        spellBeadCraftingRecoverySpeed = formCropStr(_brother->spellBeadCraftingRecoverySpeed + _brother->spellBeadCraftingRecoverySpeedExtra) + "s (" + formCropStr(_brother->spellBeadCraftingRecoverySpeed) + "s + " + formCropStr(_brother->spellBeadCraftingRecoverySpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Spell bead crafting recovery speed", spellBeadCraftingRecoverySpeed});
    std::string hammerSwingSpeed;
    if (_brother->hammerSwingSpeedExtra == 0.0f)
        hammerSwingSpeed = formCropStr(_brother->hammerSwingSpeed) + "s";
    else
        hammerSwingSpeed = formCropStr(_brother->hammerSwingSpeed + _brother->hammerSwingSpeedExtra) + "s (" + formCropStr(_brother->hammerSwingSpeed) + "s + " + formCropStr(_brother->hammerSwingSpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Hammer swing speed", hammerSwingSpeed});
    std::string hammerSwingRecoverySpeed;
    if (_brother->hammerSwingRecoverySpeedExtra == 0.0f)
        hammerSwingRecoverySpeed = formCropStr(_brother->hammerSwingRecoverySpeed) + "s";
    else
        hammerSwingRecoverySpeed = formCropStr(_brother->hammerSwingRecoverySpeed + _brother->hammerSwingRecoverySpeedExtra) + "s (" + formCropStr(_brother->hammerSwingRecoverySpeed) + "s + " + formCropStr(_brother->hammerSwingRecoverySpeedExtra) + "s)";
    brotherMenu.subMenus.at(3).table.push_back({"Hammer swing recovery speed", hammerSwingRecoverySpeed});

    brotherMenu.subMenus.at(4).table.clear();
    for (std::map<SkillName, int>::iterator it{_brother->skills.begin()}; it != _brother->skills.end(); it++) {
        std::pair<SkillName, int> skill{*it};
        brotherMenu.subMenus.at(4).table.push_back({convertSkillNameToString(skill.first), std::to_string(skill.second)});
    }
    brotherMenu.realignAccordingToView(guiView);
};

void C_Engine::refreshInventoryMenu() {
    // Was an item destroyed and the inventory must be shrunk?
    if (inventoryMenu.scrollLimit + 1 > inventory.size()) {
        inventoryMenu.scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
        if (inventoryMenu.scrollUntil > inventoryMenu.scrollLimit) {
            inventoryMenu.scrollUntil--;
            if (inventoryMenu.scrollFrom > 0)
                inventoryMenu.scrollFrom--;
        }
        if (inventoryMenu.scrollUntil == inventoryMenu.scrollLimit)
            inventoryMenu.arrowHeads.at(1)->enabled = false;
        if (inventoryMenu.scrollFrom == 0)
            inventoryMenu.arrowHeads.at(0)->enabled = false;
    }
    // Was an item created and the inventory must be expanded?
    if (inventoryMenu.scrollLimit + 1 < inventory.size()) {
        inventoryMenu.scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
        if (inventoryMenu.scrollUntil < 3)
            inventoryMenu.scrollUntil++;
        if (inventoryMenu.scrollUntil < inventoryMenu.scrollLimit)
            inventoryMenu.arrowHeads.at(1)->enabled = true;
    }
    unsigned int j{0};
    for (unsigned int i{inventoryMenu.scrollFrom}; i < inventoryMenu.scrollFrom + 4; i++, j++) {
        if (i < inventory.size()) {
            if (currentLocation != TravelLocation::Campsite) {
                inventoryMenu.buttons.at(j)->enabled = false;
                inventoryMenu.buttons.at(j)->disabledRectangleColor = &Atlas::disabledButtonRectangleColor;
                inventoryMenu.buttons.at(j)->disabledTextColor = &Atlas::disabledButtonTextColor;
            } else
                inventoryMenu.buttons.at(j)->enabled = true;
            refreshInventoryCardOntoInventorySlot(inventoryMenu.inventoryCards.at(j), inventory.at(i));
        } else {
            inventoryMenu.buttons.at(j)->enabled = false;
            inventoryMenu.buttons.at(j)->disabledRectangleColor = &Atlas::invisibleColor;
            inventoryMenu.buttons.at(j)->disabledTextColor = &Atlas::invisibleColor;
            refreshInventoryCardOntoInventorySlot(inventoryMenu.inventoryCards.at(j), NULL);
        }
    };
};

void C_Engine::refreshInventoryCardOntoInventorySlot(InventoryCard* _card, I_Equipment* _equipment) {
    _card->lines.clear();
    if (_equipment == NULL) {
        _card->spriteName = SpriteName::None;
    } else {
        _card->spriteName = Atlas::itemNameSpriteNames.at(_equipment->itemName);
        _card->lines.push_back(convertItemNameToString(_equipment->itemName));
        _card->lines.push_back("- Durability: " + std::to_string(_equipment->durability));
        if (_equipment->type == EquipmentType::Shield) {
            Shield* shield{static_cast<Shield*>(_equipment)};
            _card->lines.push_back("- Block value: " + std::to_string(shield->blockValue));
            if (shield->blockingAcceleration != 0.0f)
                _card->lines.push_back("- Bock cooldown: " + std::to_string((int)(100.0f - shield->blockingAcceleration * 100.0f)) + "%");
            if (shield->slowDown != 0.0f)
                _card->lines.push_back("- Slow: " + std::to_string((int)(shield->slowDown * 100.0f)) + "%");
        }
        if (_equipment->type == EquipmentType::Weapon)
            _card->lines.push_back("- Damage: " + std::to_string((static_cast<Sword*>(_equipment))->damage));
        if (_equipment->type == EquipmentType::Tool) {
            I_Tool* tool{static_cast<I_Tool*>(_equipment)};
            _card->lines.push_back("- Enables efficient");
            if (tool->toolType == ToolType::Hammer) {
                _card->lines.push_back("  building");
                _card->lines.push_back("& crafting");
            }
            if (tool->toolType == ToolType::Hatchet)
                _card->lines.push_back("  wood harvest");
            if (tool->toolType == ToolType::Sickle)
                _card->lines.push_back("  herb harvest");
        }
        if (_equipment->brother != NULL) {
            _card->lines.push_back("Equipped by");
            _card->lines.push_back("> " + _equipment->brother->name);
        }
    }
};

void C_Engine::refreshSpellBeadOrbMenu() {
    spellBeadOrbMenu.table.clear();
    spellBeadOrbMenu.table.push_back({"Level", std::to_string(spellBeadOrb->level)});
    spellBeadOrbMenu.table.push_back({"Construction points", std::to_string(spellBeadOrb->constructionPoints) + " / " + std::to_string(spellBeadOrb->requiredConstructionPointsForLevelUp)});
    spellBeadOrbMenu.table.push_back({"Upgrade progress", std::to_string(spellBeadOrb->progress)});
    spellBeadOrbMenu.table.push_back({"Resources required for upgrade", std::to_string(Atlas::woodNeededPerConstruction) + " wood"});
    for (std::map<ResourceType, int>::iterator it{spellBeadOrb->depositedResourcesForConstruction.begin()}; it != spellBeadOrb->depositedResourcesForConstruction.end();it++) {
        if (it->second > 0)
            spellBeadOrbMenu.table.push_back({"Deposited " + convertResourceTypeToString(it->first), std::to_string(it->second)});
    }
    /*
    if (workshop->level == 0) {
        spellBeadOrbMenu.scrollFrom  = 0;
        spellBeadOrbMenu.scrollUntil = 7;
        spellBeadOrbMenu.scrollLimit = 7;
    } else
        spellBeadOrbMenu.scrollLimit = (unsigned int)Atlas::recipes.at(BuildingType::Workshop).size();
    if (spellBeadOrbMenu.scrollFrom == 0)
        spellBeadOrbMenu.arrowHeads.at(0)->enabled = false;
    if (spellBeadOrbMenu.scrollUntil == spellBeadOrbMenu.scrollLimit)
        spellBeadOrbMenu.arrowHeads.at(1)->enabled = false;
    unsigned int j{0};
    for (unsigned int i{spellBeadOrbMenu.scrollFrom}; i < spellBeadOrbMenu.scrollFrom + 8; i++, j++) {
        if (   i < Atlas::recipes.at(BuildingType::SpellBeadOrb).size()
            && spellBeadOrb->level > 0)
        {
            std::map<ItemName, std::map<ResourceType, int>> map{Atlas::recipes.at(BuildingType::SpellBeadOrb)};
            std::map<ItemName, std::map<ResourceType, int>>::iterator it{map.begin()};
            for (unsigned int k{0}; k < i; k++)
                it++;
            refreshSpellBeadOrbCardOntoRecipe(spellBeadOrbMenu.inventoryCards.at(j), *it);
        } else
            refreshSpellBeadOrbCardWithoutRecipe(spellBeadOrbMenu.inventoryCards.at(j));
    };
    */
};

void C_Engine::refreshWorkshopMenu() {
    workshopMenu.table.clear();
    workshopMenu.table.push_back({"Level", std::to_string(workshop->level)});
    workshopMenu.table.push_back({"Construction points", std::to_string(workshop->constructionPoints) + " / " + std::to_string(workshop->requiredConstructionPointsForLevelUp)});
    workshopMenu.table.push_back({"Upgrade progress", std::to_string(workshop->progress)});
    workshopMenu.table.push_back({"Resources required for upgrade", std::to_string(Atlas::woodNeededPerConstruction) + " wood"});
    for (std::map<ResourceType, int>::iterator it{workshop->depositedResourcesForConstruction.begin()}; it != workshop->depositedResourcesForConstruction.end();it++) {
        if (it->second > 0)
            workshopMenu.table.push_back({"Deposited " + convertResourceTypeToString(it->first), std::to_string(it->second)});
    }

    if (workshop->level == 0) {
        workshopMenu.scrollFrom  = 0;
        workshopMenu.scrollUntil = 7;
        workshopMenu.scrollLimit = 7;
    } else
        workshopMenu.scrollLimit = (unsigned int)Atlas::recipes.at(BuildingType::Workshop).size();
    if (workshopMenu.scrollFrom == 0)
        workshopMenu.arrowHeads.at(0)->enabled = false;
    if (workshopMenu.scrollUntil == workshopMenu.scrollLimit)
        workshopMenu.arrowHeads.at(1)->enabled = false;
    unsigned int j{0};
    for (unsigned int i{workshopMenu.scrollFrom}; i < workshopMenu.scrollFrom + 8; i++, j++) {
        if (   i < Atlas::recipes.at(BuildingType::Workshop).size()
            && workshop->level > 0)
        {
            /*
            if (currentLocation != TravelLocation::Campsite) {
                workshopMenu.buttons.at(j)->enabled = false;
                workshopMenu.buttons.at(j)->disabledRectangleColor = &Atlas::disabledButtonRectangleColor;
                workshopMenu.buttons.at(j)->disabledTextColor = &Atlas::disabledButtonTextColor;
            } else
                workshopMenu.buttons.at(j)->enabled = true;
            */
            std::map<ItemName, std::map<ResourceType, int>> map{Atlas::recipes.at(BuildingType::Workshop)};
            std::map<ItemName, std::map<ResourceType, int>>::iterator it{map.begin()};
            for (unsigned int k{0}; k < i; k++)
                it++;
            refreshWorkshopCardOntoRecipe(workshopMenu.inventoryCards.at(j), *it);
        } else
            refreshWorkshopCardWithoutRecipe(workshopMenu.inventoryCards.at(j));
    };
};

void C_Engine::refreshWorkshopCardWithoutRecipe(InventoryCard* _card) {
    _card->lines.clear();
    _card->enabled = false;
    _card->itemName = ItemName::None;
    _card->spriteName = SpriteName::None;
};

void C_Engine::refreshWorkshopCardOntoRecipe(InventoryCard* _card, const std::pair<ItemName, std::map<ResourceType, int>>& _recipe) {
    _card->lines.clear();
    _card->enabled = true;
    _card->itemName = _recipe.first;
    _card->spriteName = Atlas::itemNameSpriteNames.at(_recipe.first);
    _card->lines.push_back(convertItemNameToString(_recipe.first));
    if (Atlas::itemNameEquipmentTypes.at(_recipe.first) == EquipmentType::Shield) {
        _card->lines.push_back("- Block value: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
        if (Atlas::itemNameBlockAcceleration.at(_recipe.first) != 0.0f)
            _card->lines.push_back("- Bock cooldown: " + std::to_string((int)(100.0f - Atlas::itemNameBlockAcceleration.at(_recipe.first) * 100.0f)) + "%");
        if (Atlas::itemNameSlowDown.at(_recipe.first) != 0.0f)
            _card->lines.push_back("- Slow: " + std::to_string((int)(Atlas::itemNameSlowDown.at(_recipe.first) * 100.0f)) + "%");
    }
    if (Atlas::itemNameEquipmentTypes.at(_recipe.first) == EquipmentType::Weapon)
        _card->lines.push_back("- Damage: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
    if (Atlas::itemNameEquipmentTypes.at(_recipe.first) == EquipmentType::Tool) {
        ToolType type{Atlas::itemNameToolTypes.at(_recipe.first)};
        _card->lines.push_back("- Enables efficient");
        if (type == ToolType::Hammer)
            _card->lines.push_back("  building");
        else if (type == ToolType::Hatchet)
            _card->lines.push_back("  wood harvest");
        else if (type == ToolType::Sickle)
            _card->lines.push_back("  herb harvest");
    }
    _card->lines.push_back("Costs:");
    for (std::map<ResourceType, int>::const_iterator it{_recipe.second.begin()}; it != _recipe.second.end(); it++)
        if (it->second > 0)
            _card->lines.push_back(" " + std::to_string(it->second) + " " + convertResourceTypeToString(it->first));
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
            if (stockpileResources.at(it->first) < it->second)
                return;
        }
        bool enqueued{false};
        if (inventoryCardUnderMouse->buildingType == BuildingType::Workshop) {
            workshop->craftingQueue.push({workshop, inventoryCardUnderMouse->itemName});
            enqueued = true;
        }
        if (enqueued)
            for (std::map<ResourceType, int>::iterator it{recipe->begin()}; it != recipe->end(); it++) {
                stockpileResources.at(it->first) -= it->second;
                workshop->depositedResourcesForCrafting.at(it->first) += it->second;
            }
    }
};