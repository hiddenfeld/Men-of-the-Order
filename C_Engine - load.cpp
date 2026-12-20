#include "C_Engine.hpp"

void C_Engine::load() {
    resetProgress();
    std::ifstream saveFile{createFileName()};
    loadSavedGameFromFile(saveFile);
    adjustIndices();
    travelToCampsite();
    gameWorldInitiated = true;
    mainMenu->close();
    mainMenu->buttons.at(1)->enabled = true;
    mainMenu->buttons.at(mainMenu->buttons.size() - 1)->enabled = true;
};

void C_Engine::loadSavedGameFromFile(std::ifstream& _saveFile) {
    std::string line{""};
    Brother* brother{NULL};
    while (   getline(_saveFile, line)
           && line.size() > 0)
    {
        std::stringstream ss{line};
        std::string subString{""};
        getline(ss, subString, ';');
        if (subString == "healingStrength") {
            getline(ss, subString, ';');
            healingStrength = stoi(subString);
        } else if (subString == "castingSpeedSetting") {
            getline(ss, subString, ';');
            castingSpeedSetting = static_cast<CastingSpeedSetting>(stoi(subString));
        } else if (subString == "difficulty") {
            getline(ss, subString, ';');
            difficulty = static_cast<Difficulty>(stoi(subString));
        } else if (subString == "workshop") {
            loadBuilding(ss, subString, workshop);
        } else if (subString == "spellBeadOrb") {
            loadBuilding(ss, subString, spellBeadOrb);
        } else if (subString == "stockResource") {
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            ResourceType resourceType{static_cast<ResourceType>(stoi(subSubString))};
            getline(subss, subSubString, ',');
            stockpileResources.at(resourceType) = stoi(subSubString);
        } else if (subString == "inv") {
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            ItemName itemName{static_cast<ItemName>(stoi(subSubString))};
            getline(subss, subSubString, ',');
            int durability{stoi(subSubString)};
            inventory.push_back(createItem(itemName, durability));
        } else if (subString == "bro") {
            if (brother != NULL)
                brothers.push_back(brother);
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            brother = newDefaultBrother(subSubString);
            getline(subss, subSubString, ',');
            int partyIndex{stoi(subSubString)};
            if (partyIndex == -1) {
                brother->activeOrder = OrderType::Rest;
                brother->inParty = false;
            } else {
                party.at(partyIndex) = brother;
                brother->activeOrder = OrderType::Follow;
                brother->inParty = true;
            }
            getline(subss, subSubString, ',');
            brother->hp = stoi(subSubString);
            getline(subss, subSubString, ',');
            brother->maxHp = stoi(subSubString);
            getline(subss, subSubString, ',');
            brother->autoEquipMainHand = static_cast<EquipmentType>(stoi(subSubString));
            getline(subss, subSubString, ',');
            brother->autoEquipShield = static_cast<EquipmentType>(stoi(subSubString));
            getline(subss, subSubString, ',');
            brother->autoEquipToolType = static_cast<ToolType>(stoi(subSubString));
        } else if (subString == "brotherRole" && brother != NULL) {
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            BrotherRole role{static_cast<BrotherRole>(stoi(subSubString))};
            getline(subss, subSubString, ',');
            bool active{subSubString == "1"};
            getline(subss, subSubString, ',');
            bool allowedWithoutTool{subSubString == "1"};
            brother->roles[role] = {active, allowedWithoutTool};
        } else if (subString == "skill" && brother != NULL) {
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            SkillName skillName{static_cast<SkillName>(stoi(subSubString))};
            getline(subss, subSubString, ',');
            int exp{stoi(subSubString)};
            getline(subss, subSubString, ',');
            int skillLevel{stoi(subSubString)};
            brother->skills[skillName] = {exp, skillLevel};
        } else if ((   subString == "main"
                    || subString == "shield")
            && brother != NULL)
        {
            getline(ss, subString, ';');
            marry(brother, inventory.at(stoi(subString)));
        } else if (subString == "restingPosition") {
            getline(ss, subString, ';');
            std::stringstream subss(subString);
            std::string subSubString{""};
            getline(subss, subSubString, ',');
            int restingX{stoi(subSubString)};
            getline(subss, subSubString, ',');
            int restingY{stoi(subSubString)};
            brother->restingPosition = {(float)restingX, (float)restingY};
        }
    }
    if (brother != NULL)
        brothers.push_back(brother);
};

void C_Engine::adjustIndices() {
    inventoryMenu->scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
    inventoryMenu->scrollUntil = inventoryMenu->scrollLimit;
    if (inventoryMenu->scrollUntil > 23)
        inventoryMenu->scrollUntil = 23;
};

void C_Engine::loadBuilding(std::stringstream& _ss, std::string& _subString, Building* _building) {
    getline(_ss, _subString, ';');
    if (_subString == "construction") {
        getline(_ss, _subString, ';');
        std::stringstream subss(_subString);
        std::string subSubString{""};
        getline(subss, subSubString, ',');
        _building->level = stoi(subSubString);
        getline(subss, subSubString, ',');
        _building->progress = stoi(subSubString);
        getline(subss, subSubString, ',');
        _building->constructionPoints = stoi(subSubString);
        getline(subss, subSubString, ',');
        _building->constructionPointsAccu = stoi(subSubString);
        getline(subss, subSubString, ',');
        _building->requiredConstructionPointsForLevelUp = stoi(subSubString);
    } else if (_subString == "r4Const") {
        getline(_ss, _subString, ';');
        std::stringstream subss(_subString);
        std::string subSubString{""};
        getline(subss, subSubString, ',');
        ResourceType loadedResourceType{static_cast<ResourceType>(stoi(subSubString))};
        getline(subss, subSubString, ',');
        _building->depositedResourcesForConstruction[loadedResourceType] = stoi(subSubString);
    } else if (_subString == "r4Craft") {
        getline(_ss, _subString, ';');
        std::stringstream subss(_subString);
        std::string subSubString{""};
        getline(subss, subSubString, ',');
        ResourceType loadedResourceType{static_cast<ResourceType>(stoi(subSubString))};
        getline(subss, subSubString, ',');
        _building->depositedResourcesForCrafting[loadedResourceType] = stoi(subSubString);
    } else if (_subString == "craftDequeRec") {
        getline(_ss, _subString, ';');
        std::stringstream subss(_subString);
        std::string subSubString{""};
        getline(subss, subSubString, ',');
        ItemName itemName{static_cast<ItemName>(stoi(subSubString))};
        CraftingProcess cp{_building, itemName};
        getline(subss, subSubString, ',');
        cp.overAllProgress = stoi(subSubString);
        getline(subss, subSubString, ',');
        cp.overAllAccumulatedDurability = stoi(subSubString);
        getline(subss, subSubString, ',');
        cp.craftingStepProgress = stoi(subSubString);
        getline(subss, subSubString, ',');
        cp.craftingStepAccumulatedDurability = stoi(subSubString);
        _building->craftingDeque.push_back(cp);
    }
};

Brother* C_Engine::newDefaultBrother(const std::string& _name) {
    return new Brother(this,
        _name,
        {0.0f, 445.0f},
        Atlas::difficultyAttackableMovementSpeed.at(difficulty).at(AttackableType::Brother),
        false,
        Atlas::difficultyAttackableHp.at(difficulty).at(AttackableType::Brother),
        Atlas::difficultyAttackableHp.at(difficulty).at(AttackableType::Brother),
        OrderType::NONE,
        Atlas::difficultyAttackableAttackRange.at(difficulty).at(AttackableType::Brother),
        600,
        NULL,
        Atlas::difficultyAttackableSwingSpeed.at(difficulty).at(AttackableType::Brother),
        Atlas::difficultyAttackableSwingRecoverySpeed.at(difficulty).at(AttackableType::Brother),
        1,
        Atlas::difficultyAttackableBlockSpeed.at(difficulty).at(AttackableType::Brother),
        Atlas::difficultyAttackableHarvestSpeed.at(difficulty).at(AttackableType::Brother));
};