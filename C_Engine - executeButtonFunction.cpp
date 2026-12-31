#include "C_Engine.hpp"

void C_Engine::executeButtonFunction(const ButtonFunction& _function) {
    SoundManager::playSound({SoundOrigin::Gui, SoundReason::ButtonPressed}, 2000.0f);
    switch (_function) {
        case ButtonFunction::NONE:
            break;
        case ButtonFunction::ChooseEasyDifficulty:
            difficulty = Difficulty::Easy;
            startNewGameOnEasy();
            break;
        case ButtonFunction::ChooseMediumDifficulty:
            difficulty = Difficulty::Medium;
            startNewGameOnMedium();
            break;
        case ButtonFunction::ChooseHardDifficulty:
            difficulty = Difficulty::Hard;
            startNewGameOnHard();
            break;
        case ButtonFunction::ChooseCampsiteForTravel:
            travelToCampsite();
            break;
        case ButtonFunction::ChooseWoodsForTravel:
            travelToEasyWoods();
            break;
        case ButtonFunction::ChooseHardWoodsForTravel:
            travelToHarderWoods();
            break;
        case ButtonFunction::ChooseWebbyWoodsForTravel:
            travelToWebbyWoods();
            break;
        case ButtonFunction::ChooseHardWebbyWoodsForTravel:
            travelToHardWebbyWoods();
            break;
        case ButtonFunction::ChooseMountainsForTravel:
            travelToMountains();
            break;
        case ButtonFunction::ChooseHardMountainsForTravel:
            travelToHardMountains();
            break;
        case ButtonFunction::Escape:
            if (   (   brotherMenu->open
                    && !gamePaused)
                || !brotherMenu->open)
            escape();
            break;
        case ButtonFunction::OpenSubMenu1:
            if (   brotherMenu->open
                && !gamePaused)
                brotherMenu->subMenus.at(0).open = true;
            break;
        case ButtonFunction::OpenSubMenu2:
            if (   brotherMenu->open
                && !gamePaused)
                brotherMenu->subMenus.at(1).open = true;
            break;
        case ButtonFunction::OpenSubMenu3:
            if (   brotherMenu->open
                && !gamePaused)
                brotherMenu->subMenus.at(2).open = true;
            break;
        case ButtonFunction::OpenSubMenu4:
            if (   brotherMenu->open
                && !gamePaused)
                brotherMenu->subMenus.at(3).open = true;
            break;
        case ButtonFunction::OpenSubMenu5:
            if (   brotherMenu->open
                && !gamePaused)
                brotherMenu->subMenus.at(4).open = true;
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
        case ButtonFunction::Load:
            mainMenu->subMenus.at(0).open = true;
            mainMenuTempFunction = ButtonFunction::Load;
            break;
        case ButtonFunction::NewGame:
            mainMenu->subMenus.at(0).open = true;
            mainMenuTempFunction = ButtonFunction::NewGame;
            break;
        case ButtonFunction::ChooseSaveSlot:
            if (menuUnderMouse == &mainMenu->subMenus.at(0))
            {
                saveSlot = buttonUnderMouse->functionFactor;
                if (mainMenuTempFunction == ButtonFunction::NewGame) {
                    menuUnderMouse->close();
                    mainMenu->subMenus.at(1).open = true; // Open choose difficulty subMenu
                } else if (mainMenuTempFunction == ButtonFunction::Load) {
                    mainMenu->close();
                    load();
                    notifications.push_back(new Notification("Game from slot " + std::to_string(saveSlot + 1) + " loaded.", &Atlas::pleasentNotificationTextFillColor));
                }
            }
            break;
        case ButtonFunction::CommitResourcesToConstruction:
            if (stockpileResources.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction) {
                if (workshopMenu->open) {
                    workshop->depositedResourcesForConstruction.at(ResourceType::Wood) += Atlas::woodNeededPerConstruction;
                    stockpileResources.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
                    refreshWorkshopMenu();
                } else if (spellBeadOrbMenu->open) {
                    spellBeadOrb->depositedResourcesForConstruction.at(ResourceType::Wood) += Atlas::woodNeededPerConstruction;
                    stockpileResources.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
                    refreshSpellBeadOrbMenu();
                }
            }
            break;
        case ButtonFunction::OpenInventoryMenuForBrotherEquipmentSubMenu:
            inventoryMenu->open = true;
            refreshInventoryMenu();
            break;
        case ButtonFunction::EnqueueItemRecipeIntoCraftingDeque:
            enqueueItemRecipeIntoCraftingQueue();
            break;
        case ButtonFunction::ChooseItemByInventoryCard:
            executeButtonFunctionEquipItem(inventoryCardUnderMouse->auxiliaryReferenceIndex);
            break;
        case ButtonFunction::ScrollLeft:
            scrollLeft();
            break;
        case ButtonFunction::ScrollUp:
            scrollUp();
            break;
        case ButtonFunction::ScrollRight:
            scrollRight();
            break;
        case ButtonFunction::ScrollDown:
            scrollDown();
            break;
        case ButtonFunction::UnequipShield:
            if (brotherMenu->brother->shield != NULL) {
                if (brotherMenu->brother->shield->type == brotherMenu->brother->autoEquipShield) {
                    brotherMenu->brother->autoEquipShield = EquipmentType::NONE;
                    notifications.push_back(new Notification("Automatic equipping of shields deactived for Brother " + brotherMenu->brother->name, &Atlas::warningNotificationTextFillColor));
                }
                divorce(brotherMenu->brother, brotherMenu->brother->shield);
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::UnequipWeaponOrTool:
            if (brotherMenu->brother->mainHandWeaponOrTool != NULL) {
                if (   brotherMenu->brother->mainHandWeaponOrTool->type == brotherMenu->brother->autoEquipMainHand
                    && (   brotherMenu->brother->mainHandWeaponOrTool->type != EquipmentType::Tool
                        || static_cast<I_Tool*>(brotherMenu->brother->mainHandWeaponOrTool)->toolType == brotherMenu->brother->autoEquipToolType))
                {
                    brotherMenu->brother->autoEquipMainHand = EquipmentType::NONE;
                    notifications.push_back(new Notification("Automatic equipping of weapon or tool deactived for Brother " + brotherMenu->brother->name, &Atlas::warningNotificationTextFillColor));
                }
                divorce(brotherMenu->brother, brotherMenu->brother->mainHandWeaponOrTool);
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::UnqueueItemRecipeFromCraftingDeque:
            unqueueItemRecipeFromCraftingQueue();
            break;
        case ButtonFunction::OpenSubMenuForChoosingMainHandEquipmentType:
            brotherMenu->subMenus.at(0).subMenus.at(0).open = true;
            break;
        case ButtonFunction::OpenSubMenuForChoosingShieldHandEquipmentType:
            brotherMenu->subMenus.at(0).subMenus.at(1).open = true;
            break;
        case ButtonFunction::ChooseEquipmentTypeNone:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::NONE;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
            } else if (brotherMenu->subMenus.at(0).subMenus.at(1).open) {
                brotherMenu->brother->autoEquipShield = EquipmentType::NONE;
                brotherMenu->subMenus.at(0).subMenus.at(1).close();
            }
            refreshBrotherMenu(brotherMenu->brother);
            break;
        case ButtonFunction::ChooseEquipmentTypeBow:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::Bow;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeShortRangeMeleeWeapon:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::ShortRangeMeleeWeapon;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeLongRangeMeleeWeapon:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::LongRangeMeleeWeapon;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeHammer:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::Tool;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                brotherMenu->brother->autoEquipToolType = ToolType::Hammer;
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeHatchet:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::Tool;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                brotherMenu->brother->autoEquipToolType = ToolType::Hatchet;
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeSickle:
            if (brotherMenu->subMenus.at(0).subMenus.at(0).open) {
                brotherMenu->brother->autoEquipMainHand = EquipmentType::Tool;
                brotherMenu->subMenus.at(0).subMenus.at(0).close();
                brotherMenu->brother->autoEquipToolType = ToolType::Sickle;
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeBuckler:
            if (brotherMenu->subMenus.at(0).subMenus.at(1).open) {
                brotherMenu->brother->autoEquipShield = EquipmentType::Buckler;
                brotherMenu->subMenus.at(0).subMenus.at(1).close();
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::ChooseEquipmentTypeTowerShield:
            if (brotherMenu->subMenus.at(0).subMenus.at(1).open) {
                brotherMenu->brother->autoEquipShield = EquipmentType::TowerShield;
                brotherMenu->subMenus.at(0).subMenus.at(1).close();
                refreshBrotherMenu(brotherMenu->brother);
            }
            break;
        case ButtonFunction::Save:
            save();
            notifications.push_back(new Notification("Game saved to slot " + std::to_string(saveSlot + 1) + ".", &Atlas::pleasentNotificationTextFillColor));
            mainMenu->close();
            break;
        case ButtonFunction::ExitGame:
            window.close();
            break;
        default:
            std::cout << "ERROR in input.cpp->C_Engine::executeButtonFunction on line #" << __LINE__ << ". Unknown buttonFunction." << std::endl;
            break;
    }
};

void C_Engine::executeButtonFunctionEquipItem(const int& _indexOffset) {
    if (   brotherMenu->open
        && brotherMenu->subMenus.at(0).open
        && inventoryMenu->open
        && brotherMenu->brother != NULL)
    {
        I_Equipment* equipment{inventory.at(inventoryMenu->scrollFrom + _indexOffset)};
        if (   brotherMenu->brother->mainHandWeaponOrTool == NULL
            || brotherMenu->brother->mainHandWeaponOrTool->twoHander == false
            || (   equipment->type != EquipmentType::Buckler
                && equipment->type != EquipmentType::TowerShield))
        {
            if (equipment->brother != brotherMenu->brother) {
                if (equipment->brother != NULL)
                    divorce(equipment->brother, equipment);
                marry(brotherMenu->brother, equipment);
                refreshBrotherMenu(brotherMenu->brother);
                inventoryMenu->close();
            } else {
                Notification* notification{new Notification(
                    {0.0f, 0.0f},
                    "Brother " + brotherMenu->brother->name +  " is already equipped with that.",
                    &Atlas::warningNotificationTextFillColor)};
                notification->age = 1.0f;
                notifications.push_back(notification);
            }
        } else {
            Notification* notification{new Notification(
                {0.0f, 0.0f},
                "Brother " + brotherMenu->brother->name +  " is wielding a two hander.",
                &Atlas::warningNotificationTextFillColor)};
            notification->age = 1.0f;
            notifications.push_back(notification);
        }
    }
    if (   !brotherMenu->open
        && inventoryMenu->open)
    
    {   
        int slotIndex{(int)inventoryMenu->scrollFrom + _indexOffset};
        if (   currentLocation == TravelLocation::Campsite
            || inventory.at(slotIndex)->wasUnequippedDuringAdventure
            || (   inventory.at(slotIndex)->brother != NULL
                && inventory.at(slotIndex)->brother->inParty))
        {
            inventoryMenu->close();
            inventorySlotAttachedToCursor = slotIndex;
            SoundManager::playSound({SoundOrigin::Gui, SoundReason::EquipPickUp}, 0.0f);
        } else {
            Notification* notification{new Notification(
                {0.0f, 0.0f},
                "That equipment is back at the campsite.",
                &Atlas::warningNotificationTextFillColor)};
            notification->age = 1.0f;
            notifications.push_back(notification);
        }
    }
};

void C_Engine::travelToCampsite() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateCampsiteLevel();
    stockpilePartyResourcesAndEquipment();
    reviveTheFallen();
    spawnPlayerIntoLevel();
    removeIncapacitatedBrothersFromParty();
    rePositionInactiveBrothersAtCampsite();
    rePositionPartyAtCampsite();
    travelMenu->open = false;
    currentLocation = TravelLocation::Campsite;
};

void C_Engine::travelToEasyWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::Woods;
};

void C_Engine::travelToHarderWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateHardForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::HardWoods;
};

void C_Engine::travelToWebbyWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateWebbyForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::WebbyWoods;
};

void C_Engine::travelToHardWebbyWoods() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateHardWebbyForestLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::HardWebbyWoods;
};

void C_Engine::travelToMountains() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateMountainLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::Mountains;
};

void C_Engine::travelToHardMountains() {
    clearLevel();
    resetLevelCooldowns();
    killAndDisarmWebbedBrothers();
    generateHardMountainLevel();
    takeResourcesOntoAdventure();
    spawnPlayerIntoLevel();
    travelMenu->open = false;
    currentLocation = TravelLocation::HardMountains;
};

void C_Engine::choosePositionForBrotherInMenu(const int& _posNum) {
    int partyPos{ascertainPartyPosition(brotherMenu->brother)};
    if (_posNum == -99) {
        brotherMenu->brother->inParty = false;
        brotherMenu->brother->activeOrder = OrderType::Rest;
        if (partyPos != -99)
            party.at(partyPos) = NULL;
    } else {
        if (party.at(_posNum) != NULL) {
            if (partyPos != -99)
                party.at(partyPos) = party.at(_posNum);
            else {
                party.at(_posNum)->inParty = false;
                party.at(_posNum)->activeOrder = OrderType::Rest;
            }
            party.at(_posNum) = brotherMenu->brother;
        } else {
            party.at(_posNum) = brotherMenu->brother;
            if (partyPos != -99)
                party.at(partyPos) = NULL;
        }
        brotherMenu->brother->inParty = true;
    }
    rePositionInactiveBrothersAtCampsite();
    rePositionPartyAtCampsite();
    openBrotherMenu(brotherMenu->brother);
};

void C_Engine::scrollLeft() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        openMenu->scrollLeft();
        if (openMenu == inventoryMenu)
            refreshInventoryMenu();
        else if (openMenu == workshopMenu)
            refreshWorkshopMenu();
    }
};

void C_Engine::scrollUp() {
    I_Menu* openMenu{determineDominantMenu()};
    if (   openMenu != NULL
        && openMenu == inventoryMenu)
    {
        openMenu->scrollUp();
        refreshInventoryMenu();
    }
};

void C_Engine::scrollRight() {
    I_Menu* openMenu{determineDominantMenu()};
    if (openMenu != NULL) {
        openMenu->scrollRight();
        if (openMenu == inventoryMenu)
            refreshInventoryMenu();
        else if (openMenu == workshopMenu)
            refreshWorkshopMenu();
    }
};

void C_Engine::scrollDown() {
    I_Menu* openMenu{determineDominantMenu()};
    if (   openMenu != NULL
        && openMenu == inventoryMenu)
    {
        openMenu->scrollDown();
        refreshInventoryMenu();
    }
};

void C_Engine::enqueueItemRecipeIntoCraftingQueue() {
    if (   inventoryCardUnderMouse != NULL
        && inventoryCardUnderMouse->buildingType != BuildingType::NONE
        && inventoryCardUnderMouse->itemName != ItemName::NONE)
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
        && inventoryCardUnderMouse->buildingType != BuildingType::NONE
        && inventoryCardUnderMouse->itemName != ItemName::NONE)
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