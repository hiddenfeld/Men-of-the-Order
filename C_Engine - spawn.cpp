#include "C_Engine.hpp"

void C_Engine::spawnNewPlayerRockBottomBlankSlate() {
    playerFacingRight = false;
    playerPosition.x = 0.0f;
    Brother* hugo = new Brother(this, "Hugo", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(0) = hugo;
    brothers.push_back(hugo);
    Brother* krill = new Brother(this, "Krill", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(1) = krill;
    brothers.push_back(krill);
    Brother* zing = new Brother(this, "Zing", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(2) = zing;
    brothers.push_back(zing);
    Brother* dante = new Brother(this, "Dante", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(3) = dante;
    brothers.push_back(dante);
    Brother* fiono = new Brother(this, "Fiono", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(4) = fiono;
    brothers.push_back(fiono);
    Brother* gallo = new Brother(this, "Gallo", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(5) = gallo;
    brothers.push_back(gallo);
    Brother* joggle = new Brother(this, "Joggle", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Follow, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    party.at(6) = joggle;
    brothers.push_back(joggle);
    Brother* glee = new Brother(this, "Glee", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    glee->inParty = false;
    brothers.push_back(glee);
    Brother* randal = new Brother(this, "Randal", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    randal->inParty = false;
    brothers.push_back(randal);
    Brother* tuc = new Brother(this, "Tuc", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    tuc->inParty = false;
    brothers.push_back(tuc);
    Brother* ray = new Brother(this, "Ray", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    ray->inParty = false;
    brothers.push_back(ray);
    Brother* luke = new Brother(this, "Luke", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    luke->inParty = false;
    brothers.push_back(luke);
    Brother* aigo = new Brother(this, "Aigo", {0.0f, 445.0f}, 400, false, 8, 8, OrderType::Rest, 110, 600, NULL, 1.0f, 2.0f, 1, 2.0f, 2.5f);
    aigo->inParty = false;
    brothers.push_back(aigo);

    for (int i{0}; i < brothers.size(); i++)
        brothers.at(i)->restingPosition = {-1350.0f + (float)i * 225.0f, 845.0f};
};

void C_Engine::spawnPlayerIntoLevel() {
    playerFacingRight = false;
    playerPosition.x = 0.0f;
    for (unsigned int i{0}; i < party.size(); i++) {
        if (party.at(i) != NULL) {
            party.at(i)->activeOrder = OrderType::Follow;
            party.at(i)->attackTarget = NULL;
            party.at(i)->harvestTarget = NULL;
            party.at(i)->position = {0.0f, 445.0f};
        }
    }
};

void C_Engine::startNewGameWithCheatPlayer() {
    difficulty = Difficulty::Easy;
    startNewGameOnEasy();
    for (unsigned int i{0}; i < (unsigned int)ResourceType::COUNT; i++)
        stockpileResources.at(static_cast<ResourceType>(i)) = 50000;
    for (unsigned int i{0}; i < brothers.size(); i++) {
        brothers.at(i)->maxHp = 5000;
        brothers.at(i)->hp = 5000;
    }
    Sword* sword{new Sword(ItemName::WoodenSword, 1000, Atlas::itemNameStrength.at(ItemName::WoodenSword))};
    inventory.push_back(sword);
    marry(brothers.at(0), sword);
    brothers.at(0)->autoEquipMainHand = EquipmentType::ShortRangeMeleeWeapon;
    Shield* towerShield{new Shield(ItemName::WoodenTowerShield, 1000, Atlas::itemNameStrength.at(ItemName::WoodenTowerShield), Atlas::itemNameBlockAcceleration.at(ItemName::WoodenTowerShield), Atlas::itemNameSlowDown.at(ItemName::WoodenTowerShield))};
    inventory.push_back(towerShield);
    marry(brothers.at(0), towerShield);
    brothers.at(0)->autoEquipShield = EquipmentType::TowerShield;
    Spear* spear{new Spear(ItemName::WoodenSpear, 1000, Atlas::itemNameStrength.at(ItemName::WoodenSpear), Atlas::itemNameAttackRangeExtra.at(ItemName::WoodenSpear))};
    inventory.push_back(spear);
    marry(brothers.at(1), spear);
    brothers.at(1)->autoEquipMainHand = EquipmentType::LongRangeMeleeWeapon;
    Spear* spear2{new Spear(ItemName::WoodenSpear, 1000, Atlas::itemNameStrength.at(ItemName::WoodenSpear), Atlas::itemNameAttackRangeExtra.at(ItemName::WoodenSpear))};
    inventory.push_back(spear2);
    marry(brothers.at(2), spear2);
    brothers.at(2)->autoEquipMainHand = EquipmentType::LongRangeMeleeWeapon;
    Bow* bow{new Bow(ItemName::ShadewoodShortBow, 1000, Atlas::itemNameStrength.at(ItemName::ShadewoodShortBow), Atlas::itemNameAttackRangeExtra.at(ItemName::ShadewoodShortBow), Atlas::itemNameSwingSpeedExtra.at(ItemName::ShadewoodShortBow), Atlas::itemNameProjectileSpeedExtra.at(ItemName::ShadewoodShortBow))};
    inventory.push_back(bow);
    marry(brothers.at(3), bow);
    brothers.at(3)->autoEquipMainHand = EquipmentType::Bow;
    Bow* bow2{new Bow(ItemName::ShadewoodShortBow, 1000, Atlas::itemNameStrength.at(ItemName::ShadewoodShortBow), Atlas::itemNameAttackRangeExtra.at(ItemName::ShadewoodShortBow), Atlas::itemNameSwingSpeedExtra.at(ItemName::ShadewoodShortBow), Atlas::itemNameProjectileSpeedExtra.at(ItemName::ShadewoodShortBow))};
    inventory.push_back(bow2);
    marry(brothers.at(4), bow2);
    brothers.at(4)->autoEquipMainHand = EquipmentType::Bow;
    Hatchet* hatchet{new Hatchet(ItemName::WoodenHatchet, 1000)};
    inventory.push_back(hatchet);
    marry(brothers.at(5), hatchet);
    brothers.at(5)->autoEquipMainHand = EquipmentType::Tool;
    brothers.at(5)->autoEquipToolType = ToolType::Hatchet;
    Shield* buckler1{new Shield(ItemName::WoodenBuckler, 1000, Atlas::itemNameStrength.at(ItemName::WoodenBuckler), Atlas::itemNameBlockAcceleration.at(ItemName::WoodenBuckler), Atlas::itemNameSlowDown.at(ItemName::WoodenBuckler))};
    inventory.push_back(buckler1);
    marry(brothers.at(5), buckler1);
    brothers.at(5)->autoEquipShield = EquipmentType::Buckler;
    brothers.at(5)->roles.at(BrotherRole::WoodHarvester).first = true;
    Sickle* sickle{new Sickle(ItemName::WoodenSickle, 1000)};
    inventory.push_back(sickle);
    marry(brothers.at(6), sickle);
    brothers.at(6)->autoEquipMainHand = EquipmentType::Tool;
    brothers.at(6)->autoEquipToolType = ToolType::Sickle;
    Shield* buckler2{new Shield(ItemName::WoodenBuckler, 1000, Atlas::itemNameStrength.at(ItemName::WoodenBuckler), Atlas::itemNameBlockAcceleration.at(ItemName::WoodenBuckler), Atlas::itemNameSlowDown.at(ItemName::WoodenBuckler))};
    inventory.push_back(buckler2);
    marry(brothers.at(6), buckler2);
    brothers.at(6)->autoEquipShield = EquipmentType::Buckler;
    brothers.at(6)->roles.at(BrotherRole::HerbHarvester).first = true;
    Hammer* hammer{new Hammer(ItemName::WoodenHammer, 10000)};
    inventory.push_back(hammer);
    marry(brothers.at(7), hammer);
    brothers.at(7)->autoEquipMainHand = EquipmentType::Tool;
    brothers.at(7)->autoEquipToolType = ToolType::Hammer;
    brothers.at(7)->hammerSwingRecoverySpeedExtra = brothers.at(7)->hammerSwingRecoverySpeed * -0.95f;
    brothers.at(7)->hammerSwingSpeedExtra = brothers.at(7)->hammerSwingSpeed * -0.95f;
    brothers.at(7)->roles.at(BrotherRole::Builder).first = true;
    brothers.at(7)->roles.at(BrotherRole::WoodCrafter).first = true;
};

void C_Engine::startNewGameOnEasy() {
    startNewGameOnHard();
    for (unsigned int i{0}; i < brothers.size(); i++) {
        for (unsigned int j{0}; j < (unsigned int)SkillName::COUNT; j++) {
            brothers.at(i)->skills.insert({static_cast<SkillName>(j), {0, 100}});
        }
        brothers.at(i)->maxHp += 10;
        brothers.at(i)->hp += 10;
    }
};

void C_Engine::startNewGameOnMedium() {
    startNewGameOnHard();
    for (unsigned int i{0}; i < brothers.size(); i++) {
        for (unsigned int j{0}; j < (unsigned int)SkillName::COUNT; j++) {
            brothers.at(i)->skills.insert({static_cast<SkillName>(j), {0, 50}});
        }
        brothers.at(i)->maxHp += 5;
        brothers.at(i)->hp += 5;
    }
};

void C_Engine::startNewGameOnHard() {
    resetProgress();
    spawnNewPlayerRockBottomBlankSlate();
    travelToCampsite();
    gameWorldInitiated = true;
    mainMenu->close();
    mainMenu->buttons.at(1)->enabled = true;
    mainMenu->buttons.at(mainMenu->buttons.size() - 1)->enabled = true;
};

void C_Engine::resetProgress() {
    for (unsigned int i{0}; i < (unsigned int)ResourceType::COUNT; i++) {
        stockpileResources.at(static_cast<ResourceType>(i)) = 0;
        partyResources.at(static_cast<ResourceType>(i)) = 0;
    }
	for (unsigned int i{0}; i < brothers.size(); i++) {
		delete(brothers.at(i));
	};
	brothers.clear();
	for (unsigned int i{0}; i < inventory.size(); i++) {
		delete(inventory.at(i));
	};
    inventory.clear();
    healingStrength = 1;
    castingSpeedSetting = CastingSpeedSetting::Slow;
    resetBuilding(workshop);
    resetBuilding(spellBeadOrb);
};

void C_Engine::resetBuilding(Building* _building) {
    _building->level = 0;
    _building->constructionPoints = 0;
    _building->constructionPointsAccu = 0;
    _building->progress = 0;
    _building->requiredConstructionPointsForLevelUp = 25;
    for (unsigned int i{0}; i < (unsigned int)ResourceType::COUNT; i++) {
        _building->depositedResourcesForConstruction.at(static_cast<ResourceType>(i)) = 0;
        _building->depositedResourcesForCrafting.at(static_cast<ResourceType>(i)) = 0;
    }
    _building->craftingDeque.clear();
};