#include "C_Engine.hpp"

void C_Engine::spawnNewPlayer() {
    stockpileResources.at(ResourceType::Wood) = 750;

    stockpileResources.at(ResourceType::Wood) = 2000;
    stockpileResources.at(ResourceType::Herbs) = 1000;
    stockpileResources.at(ResourceType::SpellBeads) = 2000;

    playerFacingRight = false;
    playerPosition = 0;
    Shield* shield1{new Shield(ItemName::WoodenBuckler, 32, 1)};
    inventory.push_back(shield1);
    Shield* shield2{new Shield(ItemName::WoodenTowerShield, 28, 2, 0.5f, 0.2f)};
    inventory.push_back(shield2);
    Shield* shield3{new Shield(ItemName::WoodenBuckler, 25, 1)};
    inventory.push_back(shield3);
    Sword* sword{new Sword(ItemName::WoodenSword, 40, 1)};
    inventory.push_back(sword);
    Hatchet* hatchet{new Hatchet(ItemName::WoodenHatchet, 10)};
    inventory.push_back(hatchet);
    Sickle* sickle{new Sickle(ItemName::WoodenSickle, 10)};
    inventory.push_back(sickle);
    Hammer* hammer{new Hammer(ItemName::WoodenHammer, 50)};
    inventory.push_back(hammer);
    Brother* hugo = new Brother(this, "Hugo", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    hugo->improveSkill(SkillName::Blocking, 40);
    hugo->improveSkill(SkillName::HarvestHerbs, 10);
    hugo->improveSkill(SkillName::HarvestWood, 10);
    hugo->improveSkill(SkillName::Hitting, 40);
    marry(hugo, sword);
    marry(hugo, shield1);
    party.at(0) = hugo;
    hugo->restingPosition = -800;
    brothers.push_back(hugo);
    Brother* krill = new Brother(this, "Krill", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(1) = krill;
    krill->restingPosition = -575;
    brothers.push_back(krill);
    Brother* dante = new Brother(this, "Dante", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    dante->improveSkill(SkillName::Blocking, 5);
    dante->improveSkill(SkillName::HarvestWood, 18);
    dante->roles.at(BrotherRole::HerbHarvester) = false;
    dante->roles.at(BrotherRole::WoodHarvester) = true;
    dante->roles.at(BrotherRole::Builder) = false;
    marry(dante, hatchet);
    marry(dante, shield2);
    party.at(3) = dante;
    dante->restingPosition = -350;
    brothers.push_back(dante);
    Brother* fiono = new Brother(this, "Fiono", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    fiono->improveSkill(SkillName::Building, 35);
    fiono->improveSkill(SkillName::HarvestWood, 10);
    fiono->roles.at(BrotherRole::HerbHarvester) = false;
    fiono->roles.at(BrotherRole::WoodHarvester) = false;
    fiono->roles.at(BrotherRole::Builder) = true;
    marry(fiono, hammer);
    party.at(5) = fiono;
    fiono->restingPosition = -125;
    brothers.push_back(fiono);
    Brother* gallo = new Brother(this, "Gallo", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    gallo->improveSkill(SkillName::Building, 5);
    gallo->improveSkill(SkillName::HarvestHerbs, 12);
    gallo->roles.at(BrotherRole::HerbHarvester) = true;
    gallo->roles.at(BrotherRole::WoodHarvester) = false;
    gallo->roles.at(BrotherRole::Builder) = false;
    marry(gallo, sickle);
    party.at(6) = gallo;
    gallo->restingPosition = 100;
    brothers.push_back(gallo);
};

void C_Engine::spawnNewTestingPlayer() {
    stockpileResources.at(ResourceType::Wood) = 750;

    stockpileResources.at(ResourceType::Wood) = 2000;
    stockpileResources.at(ResourceType::Herbs) = 1000;
    stockpileResources.at(ResourceType::SpellBeads) = 2000;

    playerFacingRight = false;
    playerPosition = 0;
    Shield* shield1{new Shield(ItemName::WoodenTowerShield, 228, 2, 0.5f, 0.2f)};
    inventory.push_back(shield1);
    Sword* sword{new Sword(ItemName::WoodenSword, 140, 1)};
    inventory.push_back(sword);
    Hatchet* hatchet{new Hatchet(ItemName::WoodenHatchet, 10)};
    inventory.push_back(hatchet);
    Sickle* sickle{new Sickle(ItemName::WoodenSickle, 10)};
    inventory.push_back(sickle);
    Hammer* hammer{new Hammer(ItemName::WoodenHammer, 500)};
    inventory.push_back(hammer);
    Brother* hugo = new Brother(this, "Hugo", 0, 400, false, 8000, 8000, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    hugo->improveSkill(SkillName::Blocking, 100);
    hugo->improveSkill(SkillName::HarvestHerbs, 100);
    hugo->improveSkill(SkillName::HarvestWood, 100);
    hugo->improveSkill(SkillName::Hitting, 100);
    hugo->improveSkill(SkillName::Toughness, 100);
    hugo->improveSkill(SkillName::Building, 100);
    hugo->improveSkill(SkillName::SpellBeadCrafting, 100);
    hugo->improveSkill(SkillName::WoodCrafting, 100);
    hugo->roles.at(BrotherRole::HerbHarvester) = true;
    hugo->roles.at(BrotherRole::WoodHarvester) = true;
    marry(hugo, sword);
    marry(hugo, shield1);
    party.at(0) = hugo;
    hugo->restingPosition = -800;
    brothers.push_back(hugo);
    Brother* grand = new Brother(this, "Grand", 0, 400, false, 8000, 8000, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    grand->improveSkill(SkillName::Blocking, 100);
    grand->improveSkill(SkillName::HarvestHerbs, 100);
    grand->improveSkill(SkillName::HarvestWood, 100);
    grand->improveSkill(SkillName::Hitting, 100);
    grand->improveSkill(SkillName::Toughness, 100);
    grand->improveSkill(SkillName::Building, 100);
    grand->improveSkill(SkillName::SpellBeadCrafting, 100);
    grand->improveSkill(SkillName::WoodCrafting, 100);
    grand->roles.at(BrotherRole::Builder) = true;
    grand->roles.at(BrotherRole::SpellBeadCrafter) = true;
    grand->roles.at(BrotherRole::WoodCrafter) = true;
    grand->inParty = false;
    marry(grand, hammer);
    grand->restingPosition = -350;
    brothers.push_back(grand);
    grand->hammerSwingSpeedExtra = -2.4f;
    grand->hammerSwingRecoverySpeedExtra = -0.45f;
};

void C_Engine::spawnNewPlayerRockBottomBlankSlate() {
    playerFacingRight = false;
    playerPosition = 0;
    Brother* hugo = new Brother(this, "Hugo", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(0) = hugo;
    hugo->restingPosition = -800;
    brothers.push_back(hugo);
    Brother* krill = new Brother(this, "Krill", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(1) = krill;
    krill->restingPosition = -575;
    brothers.push_back(krill);
    Brother* zing = new Brother(this, "Zing", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(2) = zing;
    zing->restingPosition = -350;
    brothers.push_back(zing);
    Brother* dante = new Brother(this, "Dante", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(3) = dante;
    dante->restingPosition = -125;
    brothers.push_back(dante);
    Brother* fiono = new Brother(this, "Fiono", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(4) = fiono;
    fiono->restingPosition = 100;
    brothers.push_back(fiono);
    Brother* gallo = new Brother(this, "Gallo", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(5) = gallo;
    gallo->restingPosition = 325;
    brothers.push_back(gallo);
    Brother* joggle = new Brother(this, "Joggle", 0, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(6) = joggle;
    joggle->restingPosition = 550;
    brothers.push_back(joggle);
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