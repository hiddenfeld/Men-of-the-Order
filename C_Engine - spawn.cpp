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
    protector = new Brother(this, "Hugo", BrotherRole::Protector, 0, 250, false, 8, 8, OrderType::ProtectFront, 110, 600, NULL, 1.0f, 2.0f, 1, 40, 2.0f, 40, 2.5f, 10);
    marry(protector, sword);
    marry(protector, shield1);
    harvester = new Brother(this, "Dante", BrotherRole::Harvester, 0, 300, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 0, 2.0f, 40, 2.5f, 10);
    marry(harvester, hatchet);
    marry(harvester, shield2);
    brothers.push_back(protector);
    brothers.push_back(harvester);
};

void C_Engine::spawnPlayerIntoLevel() {
    playerFacingRight = false;
    playerPosition = 0;
    protector->activeOrder = OrderType::ProtectFront;
    protector->attackTarget = NULL;
    protector->position = 0;
    harvester->activeOrder = OrderType::Follow;
    harvester->attackTarget = NULL;
    harvester->harvestTarget = NULL;
    harvester->position = 0;
};