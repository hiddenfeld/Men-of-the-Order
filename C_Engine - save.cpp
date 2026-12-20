#include "C_Engine.hpp"

void C_Engine::save() {
    if (   saveSlot >= 0
        && saveSlot <= 8)
    {
        saveGame();
    }
};

void C_Engine::saveGame() {
    _mkdir("./saveFiles/");
    std::ofstream saveFile{createFileName()};

    savePlayerSettings(saveFile);
    saveWorkshop(saveFile);
    saveSpellBeadOrb(saveFile);
    saveResources(saveFile);
    saveInventory(saveFile);
    saveBrothers(saveFile);

    saveFile.close();
};

std::string C_Engine::createFileName() const {
    return "saveFiles\\savedGame" + std::to_string(saveSlot) + ".mosav";
};

void C_Engine::savePlayerSettings(std::ofstream& _saveFile) {
    _saveFile << "healingStrength;" << healingStrength << ";\n";
    _saveFile << "castingSpeedSetting;" << (int)castingSpeedSetting << ";\n";
    _saveFile << "difficulty;" << (int)difficulty << ";\n";
};

void C_Engine::saveWorkshop(std::ofstream& _saveFile) {
    saveBuilding(_saveFile, "workshop", workshop);
};

void C_Engine::saveSpellBeadOrb(std::ofstream& _saveFile) {
    saveBuilding(_saveFile, "spellBeadOrb", spellBeadOrb);
};

void C_Engine::saveBuilding(std::ofstream& _saveFile, const std::string& _name, Building* _building) {
    _saveFile << _name << ";construction;"  << _building->level << ","
                                            << _building->progress << ","
                                            << _building->constructionPoints << ","
                                            << _building->constructionPointsAccu << ","
                                            << _building->requiredConstructionPointsForLevelUp << ";\n";
    for (std::map<ResourceType, int>::iterator it{_building->depositedResourcesForConstruction.begin()}; it != _building->depositedResourcesForConstruction.end(); it++)
        _saveFile << _name << ";r4Const;" << (int)it->first  << ","
                                          <<      it->second << ";\n";
    for (std::map<ResourceType, int>::iterator it{_building->depositedResourcesForCrafting.begin()}; it != _building->depositedResourcesForCrafting.end(); it++)
        _saveFile << _name << ";r4Craft;" << (int)it->first  << ","
                                          <<      it->second << ";\n";
    for (unsigned int i{0}; i < _building->craftingDeque.size(); i++)
        _saveFile << _name << ";craftDequeRec;" << (int)_building->craftingDeque.at(i).itemName << ","
                                                << _building->craftingDeque.at(i).overAllProgress << ","
                                                << _building->craftingDeque.at(i).overAllAccumulatedDurability << ","
                                                << _building->craftingDeque.at(i).craftingStepProgress << ","
                                                << _building->craftingDeque.at(i).craftingStepAccumulatedDurability << ";\n";
};

void C_Engine::saveResources(std::ofstream& _saveFile) {
    for (unsigned int i{0}; i < (unsigned int)ResourceType::COUNT; i++)
        _saveFile << "stockResource;" << std::to_string(i) << "," << std::to_string(stockpileResources.at(static_cast<ResourceType>(i)) + partyResources.at(static_cast<ResourceType>(i))) << ";\n";
};

void C_Engine::saveInventory(std::ofstream& _saveFile) {
    for (unsigned int i{0}; i < inventory.size(); i++)
        saveEquipment(_saveFile, inventory.at(i));
};

void C_Engine::saveEquipment(std::ofstream& _saveFile, I_Equipment* _equipment) {
    _saveFile << "inv;" << (int)_equipment->itemName << "," << _equipment->durability << ";\n";
};

void C_Engine::saveBrothers(std::ofstream& _saveFile) {
    std::map<I_Equipment*, int> inventoryIndices;
    for (unsigned int i{0}; i < inventory.size(); i++)
        inventoryIndices.insert({inventory.at(i), i});
    for (unsigned int i{0}; i < party.size(); i++)
        saveBrother(_saveFile, party.at(i), &inventoryIndices, i);
    for (unsigned int i{0}; i < brothers.size(); i++)
        if (!brothers.at(i)->inParty)
            saveBrother(_saveFile, brothers.at(i), &inventoryIndices, -1);
};

void C_Engine::saveBrother(std::ofstream& _saveFile, Brother* _brother, std::map<I_Equipment*, int>* _inventoryIndices, const int& _partyIndex) {
    _saveFile << "bro;" << _brother->name                   << ","
                        << _partyIndex                      << ","
                        << _brother->hp                     << ","
                        << _brother->maxHp                  << ","
                        << (int)_brother->autoEquipMainHand << ","
                        << (int)_brother->autoEquipShield   << ","
                        << (int)_brother->autoEquipToolType << ";\n";
    for (unsigned int i{1}; i < (int)BrotherRole::COUNT; i++)
        _saveFile << "brotherRole;" << std::to_string(i) << ","
                                    << _brother->roles.at(static_cast<BrotherRole>(i)).first << ","
                                    << _brother->roles.at(static_cast<BrotherRole>(i)).second << ";\n";
    for (unsigned int i{0}; i < (int)SkillName::COUNT; i++) {
        _saveFile << "skill;"   << std::to_string(i) << ","
                                << _brother->getExperiencePoints(static_cast<SkillName>(i)) << ","
                                << _brother->getSkillLevel(static_cast<SkillName>(i)) << ";\n";
    }
    if (_brother->mainHandWeaponOrTool != NULL)
        _saveFile << "main;" << _inventoryIndices->at(_brother->mainHandWeaponOrTool) << ";\n";
    if (_brother->shield != NULL)
        _saveFile << "shield;" << _inventoryIndices->at(_brother->shield) << ";\n";
    _saveFile << "restingPosition;" << std::to_string((int)_brother->restingPosition.x) << "," << std::to_string((int)_brother->restingPosition.y) << ";\n";
};