#include "C_Engine.hpp"

void C_Engine::spawnNewPlayer() {
    playerFacingRight = false;
    playerPosition = 0;
    Shield* shield1{new Shield(32, 1)};
    inventory.push_back(shield1);
    Shield* shield2{new Shield(28, 1)};
    inventory.push_back(shield2);
    Shield* shield3{new Shield(25, 1)};
    inventory.push_back(shield3);
    Sword* sword{new Sword(20, 1)};
    inventory.push_back(sword);
    Hatchet* hatchet{new Hatchet(10)};
    inventory.push_back(hatchet);
    Sickle* sickle{new Sickle(10)};
    inventory.push_back(sickle);
    Brother* hugo = new Brother(this, "Hugo", BrotherRole::Protector, 0, 250, false, 8, 8, OrderType::ProtectFront, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    hugo->improveSkill(SkillName::Blocking, 40);
    hugo->improveSkill(SkillName::HarvestHerbs, 10);
    hugo->improveSkill(SkillName::HarvestWood, 10);
    hugo->improveSkill(SkillName::Hitting, 40);
    marry(hugo, sword);
    marry(hugo, shield1);
    party.at(1) = hugo;
    brothers.push_back(hugo);
    Brother* dante = new Brother(this, "Dante", BrotherRole::Harvester, 0, 300, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    dante->improveSkill(SkillName::Blocking, 5);
    dante->improveSkill(SkillName::HarvestHerbs, 18);
    dante->improveSkill(SkillName::HarvestWood, 18);
    marry(dante, hatchet);
    marry(dante, shield2);
    party.at(5) = dante;
    brothers.push_back(dante);
};

void C_Engine::spawnPlayerIntoLevel() {
    playerFacingRight = false;
    playerPosition = 0;
    for (unsigned int i{0}; i <= 3; i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::ProtectFront;
            party.at(i)->attackTarget = NULL;
            party.at(i)->harvestTarget = NULL;
            party.at(i)->position = 0;
        }
    }
    for (unsigned int i{4}; i < party.size(); i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::Follow;
            party.at(i)->attackTarget = NULL;
            party.at(i)->harvestTarget = NULL;
            party.at(i)->position = 0;
        }
    }
};