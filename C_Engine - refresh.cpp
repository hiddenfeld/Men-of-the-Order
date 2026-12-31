#include "C_Engine.hpp"

void C_Engine::refreshBrotherMenu(Brother* _brother) {
    brotherMenu->brother = _brother;
    brotherMenu->headline.setString("Brother " + _brother->name);
    brotherMenu->subMenus.at(0).headline.setString("Brother " + _brother->name + " - Equipment");
    brotherMenu->subMenus.at(0).subMenus.at(0).headline.setString("Brother " + _brother->name + " - Equipment - Autoequip main hand");
    brotherMenu->subMenus.at(0).subMenus.at(1).headline.setString("Brother " + _brother->name + " - Equipment - Autoequip shield hand");
    brotherMenu->subMenus.at(1).headline.setString("Brother " + _brother->name + " - Position");
    brotherMenu->subMenus.at(2).headline.setString("Brother " + _brother->name + " - Role");
    brotherMenu->subMenus.at(3).headline.setString("Brother " + _brother->name + " - Statistics");
    brotherMenu->subMenus.at(4).headline.setString("Brother " + _brother->name + " - Skills");

    refreshInventoryCardOntoInventorySlot(brotherMenu->subMenus.at(0).inventoryCards.at(0), brotherMenu->brother->mainHandWeaponOrTool, false);
    refreshInventoryCardOntoInventorySlot(brotherMenu->subMenus.at(0).inventoryCards.at(1), brotherMenu->brother->shield, false);
    if (_brother->mainHandWeaponOrTool != NULL)
        brotherMenu->subMenus.at(0).buttons.at(0)->enabled = true;
    else
        brotherMenu->subMenus.at(0).buttons.at(0)->enabled = false;
    if (_brother->shield != NULL)
        brotherMenu->subMenus.at(0).buttons.at(1)->enabled = true;
    else
        brotherMenu->subMenus.at(0).buttons.at(1)->enabled = false;
    std::string autoEquipMainHandInformation{""};
    if (   _brother->autoEquipMainHand == EquipmentType::NONE
        || _brother->autoEquipMainHand == EquipmentType::Bow
        || _brother->autoEquipMainHand == EquipmentType::ShortRangeMeleeWeapon
        || _brother->autoEquipMainHand == EquipmentType::LongRangeMeleeWeapon)
        autoEquipMainHandInformation = convertEquipmentTypeToShortString(_brother->autoEquipMainHand);
    else if (   _brother->autoEquipMainHand == EquipmentType::Tool)
        autoEquipMainHandInformation = convertToolTypeToString(_brother->autoEquipToolType);
    brotherMenu->subMenus.at(0).buttons.at(2)->text.setString("Autoequip: " + autoEquipMainHandInformation + "...");
    if (_brother->autoEquipMainHand != EquipmentType::NONE)
        brotherMenu->subMenus.at(0).buttons.at(2)->textColor = &Atlas::pleasentNotificationTextFillColor;
    else
        brotherMenu->subMenus.at(0).buttons.at(2)->textColor = &Atlas::buttonTextColor;
    brotherMenu->subMenus.at(0).buttons.at(3)->text.setString("Autoequip: " + convertEquipmentTypeToShortString(_brother->autoEquipShield) + "...");
    if (_brother->autoEquipShield != EquipmentType::NONE)
        brotherMenu->subMenus.at(0).buttons.at(3)->textColor = &Atlas::pleasentNotificationTextFillColor;
    else
        brotherMenu->subMenus.at(0).buttons.at(3)->textColor = &Atlas::buttonTextColor;

    int partyPosition{ascertainPartyPosition(_brother)};
    brotherMenu->subMenus.at(1).table.clear();
    brotherMenu->subMenus.at(1).table.push_back({"Current position:"     , convertPartyPositionToString(partyPosition)});

    brotherMenu->subMenus.at(2).checkboxes.at(0)->referenceBool = &_brother->roles.at(BrotherRole::HerbHarvester).second;
    brotherMenu->subMenus.at(2).checkboxes.at(1)->referenceBool = &_brother->roles.at(BrotherRole::WoodHarvester).second;
    brotherMenu->subMenus.at(2).checkboxes.at(2)->referenceBool = &_brother->roles.at(BrotherRole::Builder).second;
    brotherMenu->subMenus.at(2).checkboxes.at(3)->referenceBool = &_brother->roles.at(BrotherRole::WoodCrafter).second;
    brotherMenu->subMenus.at(2).checkboxes.at(4)->referenceBool = &_brother->roles.at(BrotherRole::SpellBeadCrafter).second;
    brotherMenu->subMenus.at(2).checkboxes.at(5)->referenceBool = &_brother->roles.at(BrotherRole::HerbHarvester).first;
    brotherMenu->subMenus.at(2).checkboxes.at(6)->referenceBool = &_brother->roles.at(BrotherRole::WoodHarvester).first;
    brotherMenu->subMenus.at(2).checkboxes.at(7)->referenceBool = &_brother->roles.at(BrotherRole::Builder).first;
    brotherMenu->subMenus.at(2).checkboxes.at(8)->referenceBool = &_brother->roles.at(BrotherRole::WoodCrafter).first;
    brotherMenu->subMenus.at(2).checkboxes.at(9)->referenceBool = &_brother->roles.at(BrotherRole::SpellBeadCrafter).first;

    brotherMenu->subMenus.at(3).table.clear();
    brotherMenu->subMenus.at(3).table.push_back({"Hit points"            , std::to_string(_brother->hp) + " / " + std::to_string(_brother->maxHp)});
    std::string attackDamage;
    if (_brother->attackDamageExtra == 0)
        attackDamage = std::to_string(_brother->attackDamage);
    else
        attackDamage = std::to_string(_brother->attackDamage + _brother->attackDamageExtra) + " (" + std::to_string(_brother->attackDamage) + " + " + std::to_string(_brother->attackDamageExtra) + ")";
    brotherMenu->subMenus.at(3).table.push_back({"Attack damage"         , attackDamage});
    std::string swingSpeed;
    if (_brother->swingSpeedExtra == 0.0f)
        swingSpeed = formCropStr(_brother->swingSpeed) + "s";
    else
        swingSpeed = formCropStr(_brother->swingSpeed + _brother->swingSpeedExtra) + "s (" + formCropStr(_brother->swingSpeed) + "s + " + formCropStr(_brother->swingSpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Swing speed"           , swingSpeed});
    std::string swingRecoverySpeed;
    if (_brother->swingRecoverySpeedExtra == 0.0f)
        swingRecoverySpeed = formCropStr(_brother->swingRecoverySpeed) + "s";
    else
        swingRecoverySpeed = formCropStr(_brother->swingRecoverySpeed + _brother->swingRecoverySpeedExtra) + "s (" + formCropStr(_brother->swingRecoverySpeed) + "s + " + formCropStr(_brother->swingRecoverySpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Swing recovery speed"  , swingRecoverySpeed});
        std::string attackRange;
    if (_brother->attackRangeExtra == 0)
        attackRange = std::to_string(_brother->attackRange);
    else
        attackRange = std::to_string(_brother->attackRange + _brother->attackRangeExtra) + " (" + std::to_string(_brother->attackRange) + " + " + std::to_string(_brother->attackRangeExtra) + ")";
    brotherMenu->subMenus.at(3).table.push_back({"Attack range"          , attackRange});
    brotherMenu->subMenus.at(3).table.push_back({"Chance to hit"         , std::to_string(_brother->getSkillLevel(SkillName::Hitting))});
    brotherMenu->subMenus.at(3).table.push_back({"Chance to block"       , std::to_string(_brother->getSkillLevel(SkillName::Blocking))});
    std::string movementSpeed;
    if (_brother->movementSpeedExtra == 0)
        movementSpeed = std::to_string(_brother->movementSpeed);
    else
        movementSpeed = std::to_string(_brother->movementSpeed + _brother->movementSpeedExtra) + " (" + std::to_string(_brother->movementSpeed) + " + " + std::to_string(_brother->movementSpeedExtra) + ")";
    brotherMenu->subMenus.at(3).table.push_back({"Movement speed"        , movementSpeed});
    std::string blockSpeed;
    if (_brother->blockSpeedExtra == 0.0f)
        blockSpeed = formCropStr(_brother->blockSpeed) + "s";
    else
        blockSpeed = formCropStr(_brother->blockSpeed + _brother->blockSpeedExtra) + "s (" + formCropStr(_brother->blockSpeed) + "s + " + formCropStr(_brother->blockSpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Block speed"           , blockSpeed});
    std::string harvestSpeed;
    if (_brother->harvestSpeedExtra == 0.0f)
        harvestSpeed = formCropStr(_brother->harvestSpeed) + "s";
    else
        harvestSpeed = formCropStr(_brother->harvestSpeed + _brother->harvestSpeedExtra) + "s (" + formCropStr(_brother->harvestSpeed) + "s + " + formCropStr(_brother->harvestSpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Harvest speed"         , harvestSpeed});
    std::string spellBeadCraftingSpeed;
    if (_brother->spellBeadCraftingSpeedExtra == 0.0f)
        spellBeadCraftingSpeed = formCropStr(_brother->spellBeadCraftingSpeed) + "s";
    else
        spellBeadCraftingSpeed = formCropStr(_brother->spellBeadCraftingSpeed + _brother->spellBeadCraftingSpeedExtra) + "s (" + formCropStr(_brother->spellBeadCraftingSpeed) + "s + " + formCropStr(_brother->spellBeadCraftingSpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Spell bead crafting speed", spellBeadCraftingSpeed});
    std::string spellBeadCraftingRecoverySpeed;
    if (_brother->spellBeadCraftingRecoverySpeedExtra == 0.0f)
        spellBeadCraftingRecoverySpeed = formCropStr(_brother->spellBeadCraftingRecoverySpeed) + "s";
    else
        spellBeadCraftingRecoverySpeed = formCropStr(_brother->spellBeadCraftingRecoverySpeed + _brother->spellBeadCraftingRecoverySpeedExtra) + "s (" + formCropStr(_brother->spellBeadCraftingRecoverySpeed) + "s + " + formCropStr(_brother->spellBeadCraftingRecoverySpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Spell bead crafting recovery speed", spellBeadCraftingRecoverySpeed});
    std::string hammerSwingSpeed;
    if (_brother->hammerSwingSpeedExtra == 0.0f)
        hammerSwingSpeed = formCropStr(_brother->hammerSwingSpeed) + "s";
    else
        hammerSwingSpeed = formCropStr(_brother->hammerSwingSpeed + _brother->hammerSwingSpeedExtra) + "s (" + formCropStr(_brother->hammerSwingSpeed) + "s + " + formCropStr(_brother->hammerSwingSpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Hammer swing speed", hammerSwingSpeed});
    std::string hammerSwingRecoverySpeed;
    if (_brother->hammerSwingRecoverySpeedExtra == 0.0f)
        hammerSwingRecoverySpeed = formCropStr(_brother->hammerSwingRecoverySpeed) + "s";
    else
        hammerSwingRecoverySpeed = formCropStr(_brother->hammerSwingRecoverySpeed + _brother->hammerSwingRecoverySpeedExtra) + "s (" + formCropStr(_brother->hammerSwingRecoverySpeed) + "s + " + formCropStr(_brother->hammerSwingRecoverySpeedExtra) + "s)";
    brotherMenu->subMenus.at(3).table.push_back({"Hammer swing recovery speed", hammerSwingRecoverySpeed});

    brotherMenu->subMenus.at(4).table.clear();
    for (std::map<SkillName, std::pair<int, int>>::iterator it{_brother->skills.begin()}; it != _brother->skills.end(); it++) {
        std::pair<SkillName, std::pair<int, int>> skill{*it};
        if (skill.second.second > 0)
            brotherMenu->subMenus.at(4).table.push_back({convertSkillNameToString(skill.first), std::to_string(skill.second.second)});
    }
    brotherMenu->realignAccordingToView(guiView);
};

void C_Engine::refreshInventoryMenu() {
    // Was an item destroyed and the inventory must be shrunk?
    if (inventoryMenu->scrollLimit + 1 > inventory.size()) {
        inventoryMenu->scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
        if (inventoryMenu->scrollUntil > inventoryMenu->scrollLimit) {
            inventoryMenu->scrollUntil--;
            if (inventoryMenu->scrollFrom > 0)
                inventoryMenu->scrollFrom--;
        }
        if (inventoryMenu->scrollUntil == inventoryMenu->scrollLimit)
            inventoryMenu->arrowHeads.at(1)->enabled = false;
        if (inventoryMenu->scrollFrom == 0)
            inventoryMenu->arrowHeads.at(0)->enabled = false;
    }
    // Was an item created and the inventory must be expanded?
    if (inventoryMenu->scrollLimit + 1 < inventory.size()) {
        inventoryMenu->scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
        if (inventoryMenu->scrollUntil < 23)
            inventoryMenu->scrollUntil++;
        if (inventoryMenu->scrollUntil < inventoryMenu->scrollLimit)
            inventoryMenu->arrowHeads.at(1)->enabled = true;
    }
    unsigned int j{0};
    for (unsigned int i{inventoryMenu->scrollFrom}; i < inventoryMenu->scrollFrom + 24; i++, j++) {
        if (i < inventory.size())
            refreshInventoryCardOntoInventorySlot(inventoryMenu->inventoryCards.at(j), inventory.at(i), true);
        else
            refreshInventoryCardOntoInventorySlot(inventoryMenu->inventoryCards.at(j), NULL, true);
    };
};

void C_Engine::refreshInventoryCardOntoInventorySlot(InventoryCard* _card, I_Equipment* _equipment, const bool& _calledFromInventoryMenu) {
    _card->lines.clear();
    _card->lineColors.clear();
    if (_equipment == NULL) {
        _card->spriteName = SpriteName::NONE;
        _card->rectangle.setOutlineColor(Atlas::inventoryCardRectangleOutlineColor);
    } else {
        _card->spriteName = Atlas::itemNameInventorySpriteNames.at(_equipment->itemName);
        _card->lines.push_back(convertItemNameToString(_equipment->itemName));
        _card->lineColors.push_back(sf::Color::Yellow);
        _card->lines.push_back("- Durability: " + std::to_string(_equipment->durability));
        _card->lineColors.push_back(sf::Color::Yellow);
        if (   _equipment->type == EquipmentType::Buckler
            || _equipment->type == EquipmentType::TowerShield)
        {
            Shield* shield{static_cast<Shield*>(_equipment)};
            _card->lines.push_back("- Block value: " + std::to_string(shield->blockValue));
            _card->lineColors.push_back(sf::Color::Yellow);
            if (shield->blockingAcceleration != 0.0f) {
                _card->lines.push_back("- Bock cooldown: " + std::to_string((int)(100.0f - shield->blockingAcceleration * 100.0f)) + "%");
                _card->lineColors.push_back(sf::Color::Yellow);
            }
            if (shield->slowDown != 0.0f) {
                _card->lines.push_back("- Slow: " + std::to_string((int)(shield->slowDown * 100.0f)) + "%");
                _card->lineColors.push_back(sf::Color::Yellow);
            }
        } else if (_equipment->type == EquipmentType::Bow) {
            _card->lines.push_back("- Bonus damage: " + std::to_string((static_cast<Bow*>(_equipment))->attackDamageExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
            _card->lines.push_back("- Bonus range: " + std::to_string((static_cast<Bow*>(_equipment))->attackRangeExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
            _card->lines.push_back("- Swing speed extra: " + formForcedCropStr(static_cast<Bow*>(_equipment)->swingSpeedExtra) + "s");
            _card->lineColors.push_back(sf::Color::Yellow);
            _card->lines.push_back("- Projectile speed extra: " + formForcedCropStr(static_cast<Bow*>(_equipment)->projectileSpeedExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
        } else if (_equipment->type == EquipmentType::MagicStaff) {
            _card->lines.push_back("- Bonus damage: " + std::to_string((static_cast<FireStaff*>(_equipment))->attackDamageExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
            _card->lines.push_back("- Bonus range: " + std::to_string((static_cast<FireStaff*>(_equipment))->attackRangeExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
        } else if (_equipment->type == EquipmentType::LongRangeMeleeWeapon) {
            _card->lines.push_back("- Bonus damage: " + std::to_string((static_cast<Spear*>(_equipment))->attackDamageExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
            _card->lines.push_back("- Bonus range: " + std::to_string((static_cast<Spear*>(_equipment))->attackRangeExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
        } else if (_equipment->type == EquipmentType::ShortRangeMeleeWeapon) {
            _card->lines.push_back("- Bonus damage: " + std::to_string((static_cast<Sword*>(_equipment))->attackDamageExtra));
            _card->lineColors.push_back(sf::Color::Yellow);
        } else if (_equipment->type == EquipmentType::Tool) {
            I_Tool* tool{static_cast<I_Tool*>(_equipment)};
            if (tool->toolType == ToolType::Hammer) {
                _card->lines.push_back("- Enables efficient building & crafting");
                _card->lineColors.push_back(sf::Color::Yellow);
            } else if (tool->toolType == ToolType::Hatchet) {
                _card->lines.push_back("- Enables efficient wood harvest");
                _card->lineColors.push_back(sf::Color::Yellow);
            } else if (tool->toolType == ToolType::Sickle) {
                _card->lines.push_back("- Enables efficient herb harvest");
                _card->lineColors.push_back(sf::Color::Yellow);
            }
        }
        if (   _equipment->brother != NULL
            && _calledFromInventoryMenu) {
            _card->lines.push_back("Equipped by " + _equipment->brother->name);
            _card->lineColors.push_back(sf::Color::Blue);
            _card->rectangle.setOutlineColor(sf::Color::Blue);
        } else {
            _card->rectangle.setOutlineColor(Atlas::inventoryCardRectangleOutlineColor);
        }
    }
};

void C_Engine::refreshSpellBeadOrbMenu() {
    spellBeadOrbMenu->table.clear();
    spellBeadOrbMenu->table.push_back({"Level", std::to_string(spellBeadOrb->level)});
    spellBeadOrbMenu->table.push_back({"Construction points", std::to_string(spellBeadOrb->constructionPoints) + " / " + std::to_string(spellBeadOrb->requiredConstructionPointsForLevelUp)});
    spellBeadOrbMenu->table.push_back({"Upgrade progress", std::to_string(spellBeadOrb->progress)});
    spellBeadOrbMenu->table.push_back({"Resources required for upgrade", std::to_string(Atlas::woodNeededPerConstruction) + " wood"});
    for (std::map<ResourceType, int>::iterator it{spellBeadOrb->depositedResourcesForConstruction.begin()}; it != spellBeadOrb->depositedResourcesForConstruction.end();it++) {
        if (it->second > 0)
            spellBeadOrbMenu->table.push_back({"Deposited " + convertResourceTypeToString(it->first), std::to_string(it->second)});
    }
    if (workshop->level == 0) {
        spellBeadOrbMenu->scrollFrom  = 0;
        spellBeadOrbMenu->scrollUntil = 7;
        spellBeadOrbMenu->scrollLimit = 7;
    } else
        spellBeadOrbMenu->scrollLimit = (unsigned int)Atlas::recipes.at(BuildingType::SpellBeadOrb).size();
    if (spellBeadOrbMenu->scrollFrom == 0)
        spellBeadOrbMenu->arrowHeads.at(0)->enabled = false;
    if (spellBeadOrbMenu->scrollUntil == spellBeadOrbMenu->scrollLimit)
        spellBeadOrbMenu->arrowHeads.at(1)->enabled = false;
    unsigned int j{0};
    for (unsigned int i{spellBeadOrbMenu->scrollFrom}; i < spellBeadOrbMenu->scrollFrom + 8; i++, j++) {
        if (   i < Atlas::recipes.at(BuildingType::SpellBeadOrb).size()
            && spellBeadOrb->level > 0)
        {
            std::map<ItemName, std::map<ResourceType, int>> map{Atlas::recipes.at(BuildingType::SpellBeadOrb)};
            std::map<ItemName, std::map<ResourceType, int>>::iterator it{map.begin()};
            for (unsigned int k{0}; k < i; k++)
                it++;
            refreshSpellBeadOrbCardOntoRecipe(spellBeadOrbMenu->inventoryCards.at(j), *it);
        } else
            refreshSpellBeadOrbCardWithoutRecipe(spellBeadOrbMenu->inventoryCards.at(j));
    }
    for (unsigned int i{0}; i < 8; i++) {
        if (i < spellBeadOrb->craftingDeque.size()) {
            CraftingProcess* cp{&spellBeadOrb->craftingDeque.at(i)};
            refreshSpellBeadOrbCardOntoRecipe(spellBeadOrbMenu->secondaryInventoryCards.at(i), {cp->itemName, Atlas::recipes.at(BuildingType::SpellBeadOrb).at(cp->itemName)});
            if (i == 0)
                spellBeadOrbMenu->secondaryInventoryCards.at(i)->craftingProcess = cp;
        } else
            refreshSpellBeadOrbCardWithoutRecipe(spellBeadOrbMenu->secondaryInventoryCards.at(i));
    }
    if (spellBeadOrb->craftingDeque.size() > spellBeadOrbMenu->secondaryInventoryCards.size()) {
        spellBeadOrbMenu->additionalUnrenderedCraftingProcessesInDeque = (int)(spellBeadOrb->craftingDeque.size() - spellBeadOrbMenu->secondaryInventoryCards.size());
    } else
        spellBeadOrbMenu->additionalUnrenderedCraftingProcessesInDeque = 0;
};

void C_Engine::refreshWorkshopMenu() {
    workshopMenu->table.clear();
    workshopMenu->table.push_back({"Level", std::to_string(workshop->level)});
    workshopMenu->table.push_back({"Construction points", std::to_string(workshop->constructionPoints) + " / " + std::to_string(workshop->requiredConstructionPointsForLevelUp)});
    workshopMenu->table.push_back({"Upgrade progress", std::to_string(workshop->progress)});
    workshopMenu->table.push_back({"Resources required for upgrade", std::to_string(Atlas::woodNeededPerConstruction) + " wood"});
    for (std::map<ResourceType, int>::iterator it{workshop->depositedResourcesForConstruction.begin()}; it != workshop->depositedResourcesForConstruction.end();it++) {
        if (it->second > 0)
            workshopMenu->table.push_back({"Deposited " + convertResourceTypeToString(it->first), std::to_string(it->second)});
    }

    workshopMenu->refreshArrowHeadControls(workshop->level, workshop->type);

    unsigned int j{0};
    for (unsigned int i{workshopMenu->scrollFrom}; i < workshopMenu->scrollFrom + 8; i++, j++) {
        if (   i < Atlas::recipes.at(BuildingType::Workshop).size()
            && workshop->level > 0)
        {
            std::map<ItemName, std::map<ResourceType, int>> map{Atlas::recipes.at(BuildingType::Workshop)};
            std::map<ItemName, std::map<ResourceType, int>>::iterator it{map.begin()};
            for (unsigned int k{0}; k < i; k++)
                it++;
            refreshWorkshopCardOntoRecipe(workshopMenu->inventoryCards.at(j), *it);
        } else
            refreshWorkshopCardWithoutRecipe(workshopMenu->inventoryCards.at(j));
    }
    for (unsigned int i{0}; i < 8; i++) {
        if (i < workshop->craftingDeque.size()) {
            CraftingProcess* cp{&workshop->craftingDeque.at(i)};
            refreshWorkshopCardOntoRecipe(workshopMenu->secondaryInventoryCards.at(i), {cp->itemName, Atlas::recipes.at(BuildingType::Workshop).at(cp->itemName)});
            if (i == 0)
                workshopMenu->secondaryInventoryCards.at(i)->craftingProcess = cp;
        } else
            refreshWorkshopCardWithoutRecipe(workshopMenu->secondaryInventoryCards.at(i));
    }
    if (workshop->craftingDeque.size() > workshopMenu->secondaryInventoryCards.size()) {
        workshopMenu->additionalUnrenderedCraftingProcessesInDeque = (int)(workshop->craftingDeque.size() - workshopMenu->secondaryInventoryCards.size());
    } else
        workshopMenu->additionalUnrenderedCraftingProcessesInDeque = 0;
};

void C_Engine::refreshWorkshopCardWithoutRecipe(InventoryCard* _card) {
    _card->lines.clear();
    _card->enabled = false;
    _card->itemName = ItemName::NONE;
    _card->spriteName = SpriteName::NONE;
};

void C_Engine::refreshWorkshopCardOntoRecipe(InventoryCard* _card, const std::pair<ItemName, std::map<ResourceType, int>>& _recipe) {
    _card->lines.clear();
    _card->enabled = true;
    _card->itemName = _recipe.first;
    _card->spriteName = Atlas::itemNameInventorySpriteNames.at(_recipe.first);
    _card->lines.push_back(convertItemNameToString(_recipe.first));
    switch (Atlas::itemNameEquipmentTypes.at(_recipe.first)) {
        case EquipmentType::Bow:
            _card->lines.push_back("- Two Hander");
            _card->lines.push_back("- Bonus damage: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
            _card->lines.push_back("- Bonus range: " + std::to_string(Atlas::itemNameAttackRangeExtra.at(_recipe.first)));
            _card->lines.push_back("- Swing speed extra: " + formForcedCropStr(Atlas::itemNameSwingSpeedExtra.at(_recipe.first)) + "s");
            _card->lines.push_back("- Projectile speed extra: " + formForcedCropStr(Atlas::itemNameProjectileSpeedExtra.at(_recipe.first)));
            break;
        case EquipmentType::LongRangeMeleeWeapon:
            _card->lines.push_back("- Two Hander");
            _card->lines.push_back("- Bonus damage: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
            _card->lines.push_back("- Bonus range: " + std::to_string(Atlas::itemNameAttackRangeExtra.at(_recipe.first)));
            break;
        case EquipmentType::MagicStaff:
            _card->lines.push_back("- Bonus damage: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
            _card->lines.push_back("- Bonus range: " + std::to_string(Atlas::itemNameAttackRangeExtra.at(_recipe.first)));
            break;
        case EquipmentType::ShortRangeMeleeWeapon:
            _card->lines.push_back("- Bonus damage: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
            break;
        case EquipmentType::Tool: {
            ToolType type{Atlas::itemNameToolTypes.at(_recipe.first)};
            if (type == ToolType::Hammer)
                _card->lines.push_back("- Enables efficient building & crafting");
            else if (type == ToolType::Hatchet)
                _card->lines.push_back("- Enables efficient wood harvest");
            else if (type == ToolType::Sickle)
                _card->lines.push_back("- Enables efficient herb harvest");
            break; }
        case EquipmentType::Buckler:
        case EquipmentType::TowerShield:
            _card->lines.push_back("- Block value: " + std::to_string(Atlas::itemNameStrength.at(_recipe.first)));
            if (Atlas::itemNameBlockAcceleration.at(_recipe.first) != 0.0f)
                _card->lines.push_back("- Bock cooldown: " + std::to_string((int)(100.0f - Atlas::itemNameBlockAcceleration.at(_recipe.first) * 100.0f)) + "%");
            if (Atlas::itemNameSlowDown.at(_recipe.first) != 0.0f)
                _card->lines.push_back("- Slow: " + std::to_string((int)(Atlas::itemNameSlowDown.at(_recipe.first) * 100.0f)) + "%");
            break;
        case EquipmentType::NONE: {
            ResourceType resourceType{Atlas::itemNameResourceTypes.at(_recipe.first)};
            if (resourceType == ResourceType::Arrows) {
                _card->lines.push_back("- Serve archers as ammunition");
            }
            break; }
        default:
            std::cout << "ERROR in C_Engine - refresh->C_Engine::refreshWorkshopCardOntoRecipe on line #" << __LINE__ << ". Unknown EquipmentType." << std::endl;
            break;
    }
    _card->lines.push_back("Costs:");
    for (std::map<ResourceType, int>::const_iterator it{_recipe.second.begin()}; it != _recipe.second.end(); it++)
        if (it->second > 0)
            _card->lines.push_back(" " + std::to_string(it->second) + " " + convertResourceTypeToString(it->first));
};

void C_Engine::refreshSpellBeadOrbCardWithoutRecipe(InventoryCard* _card) {
    _card->lines.clear();
    _card->enabled = false;
    _card->itemName = ItemName::NONE;
    _card->spriteName = SpriteName::NONE;
};

void C_Engine::refreshSpellBeadOrbCardOntoRecipe(InventoryCard* _card, const std::pair<ItemName, std::map<ResourceType, int>>& _recipe) {
    _card->lines.clear();
    _card->enabled = true;
    _card->itemName = _recipe.first;
    _card->spriteName = Atlas::itemNameInventorySpriteNames.at(_recipe.first);
    _card->lines.push_back(convertItemNameToString(_recipe.first));
    switch (Atlas::itemNameEquipmentTypes.at(_recipe.first)) {
        case EquipmentType::NONE: {
            ResourceType resourceType{Atlas::itemNameResourceTypes.at(_recipe.first)};
            if (resourceType == ResourceType::SpellBeads) {
                _card->lines.push_back("- enable spell");
                _card->lines.push_back("  casting");
            }
            break; }
        default:
            std::cout << "ERROR in C_Engine - refresh->C_Engine::refreshSpellBeadOrbCardOntoRecipe on line #" << __LINE__ << ". Unknown EquipmentType." << std::endl;
            break;
    }
    _card->lines.push_back("Costs:");
    for (std::map<ResourceType, int>::const_iterator it{_recipe.second.begin()}; it != _recipe.second.end(); it++)
        if (it->second > 0)
            _card->lines.push_back(" " + std::to_string(it->second) + " " + convertResourceTypeToString(it->first));
};