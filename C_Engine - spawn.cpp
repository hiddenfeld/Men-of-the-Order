#include "C_Engine.hpp"

void C_Engine::spawnNewPlayer() {
    playerFacingRight = false;
    playerPosition = 0;
    Shield* shield1{new Shield(ItemName::WoodenShield, 32, 1)};
    inventory.push_back(shield1);
    Shield* shield2{new Shield(ItemName::WoodenShield, 28, 1)};
    inventory.push_back(shield2);
    Shield* shield3{new Shield(ItemName::WoodenShield, 25, 1)};
    inventory.push_back(shield3);
    Sword* sword{new Sword(ItemName::WoodenSword, 40, 1)};
    inventory.push_back(sword);
    Hatchet* hatchet{new Hatchet(ItemName::WoodenHatchet, 10)};
    inventory.push_back(hatchet);
    Sickle* sickle{new Sickle(ItemName::WoodenSickle, 10)};
    inventory.push_back(sickle);
    Hammer* hammer{new Hammer(ItemName::WoodenHammer, 20)};
    inventory.push_back(hammer);
    Brother* hugo = new Brother(this, "Hugo", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    hugo->improveSkill(SkillName::Blocking, 40);
    hugo->improveSkill(SkillName::HarvestHerbs, 10);
    hugo->improveSkill(SkillName::HarvestWood, 10);
    hugo->improveSkill(SkillName::Hitting, 40);
    marry(hugo, sword);
    marry(hugo, shield1);
    party.at(1) = hugo;
    brothers.push_back(hugo);
    Brother* dante = new Brother(this, "Dante", 0, 375, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    dante->improveSkill(SkillName::Blocking, 5);
    dante->improveSkill(SkillName::HarvestHerbs, 18);
    dante->improveSkill(SkillName::HarvestWood, 18);
    dante->roles.at(BrotherRole::HerbHarvester) = true;
    dante->roles.at(BrotherRole::WoodHarvester) = true;
    marry(dante, hatchet);
    marry(dante, shield2);
    party.at(5) = dante;
    brothers.push_back(dante);
};

void C_Engine::spawnPlayerIntoLevel() {
    playerFacingRight = false;
    playerPosition = 0;
    for (unsigned int i{0}; i < party.size(); i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::Follow;
            party.at(i)->attackTarget = NULL;
            party.at(i)->harvestTarget = NULL;
            party.at(i)->position = 0;
        }
    }
};