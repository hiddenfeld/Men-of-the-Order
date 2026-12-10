#pragma once
#include <cmath>
#include "I_Engine.hpp"
#include "I_Tool.hpp"
#include "I_Unit.hpp"
#include "Arrow.hpp"
#include "Atlas.hpp"
#include "AttackTargetDeterminationMode.hpp"
#include "Bow.hpp"
#include "BrotherRole.hpp"
#include "Building.hpp"
#include "CollisionType.hpp"
#include "Goblin.hpp"
#include "GoblinMage.hpp"
#include "InteractibleDoodad.hpp"
#include "OrderType.hpp"
#include "Shield.hpp"
#include "SkillName.hpp"
#include "SoundManager.hpp"
#include "Spear.hpp"
#include "Sword.hpp"

struct Goblin;

struct Brother : public I_Unit {
	bool inParty{true};
	std::string name;
	float blockCooldown;
	float blockSpeed;
	float blockSpeedExtra{0.0f};
	float harvestCountdown;
	float harvestSpeed;
	float harvestSpeedExtra{0.0f};
	InteractibleDoodad* harvestTarget{NULL};
	std::map<BrotherRole, bool> roles;
	I_Equipment* mainHandWeaponOrTool{NULL};
	Shield* shield{NULL};
	std::map<SkillName, int> skills;
	int restingPosition{0};
	I_Unit* kitingTarget{NULL};
	float spellBeadCraftingCountdown{0.0f};
	float spellBeadCraftingSpeed{2.0f};
	float spellBeadCraftingSpeedExtra{0.0f};
	float spellBeadCraftingRecoveryCountdown{0.0f};
	float spellBeadCraftingRecoverySpeed{0.5f};
	float spellBeadCraftingRecoverySpeedExtra{0.0f};

	Brother(I_Engine*, const std::string&, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const float&, const float&);

	void update(I_Engine*, const float&, const int&, const bool&, const bool&);
	void countDownCountdowns(const float&);
	void move(I_Engine*, const float&, const int&, const bool&, I_Unit*);
	CollisionType checkCollision(I_Engine*);
	void checkAggro(I_Engine*, const float&, const bool&);
	bool checkSwitchToBuild(I_Engine*);
	bool checkSwitchToWoodCraft(I_Engine*);
	bool checkSwitchToSpellBeadCraft(I_Engine*);
	void checkCharge(I_Engine*, const float&, const int&, const bool&);
	void checkSwing(I_Engine*, const float&, const bool&);
	void checkBuildingHammerSwing(I_Engine*, const float&);
	void checkCraftingHammerSwing(I_Engine*, const float&);
	void checkSwingSpellBeadCrafter(I_Engine*, const float&);
	void checkInitiateHarvest(I_Engine*, const int&);
	void checkOngoingConstruction(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight);
	void checkOngoingCrafting(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight);
	void checkOngoingSpellBeadCrafting(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight);
	void checkOngoingHarvest();
	I_Unit* determineAttackTargetWithinAttackRange(const AttackTargetDeterminationMode&);
	bool theLineOfFireIsClear(I_Unit*);
	bool theOtherBrotherIsInLineOfFire(I_Unit*, Brother*);
	int determineHarvestAmount();
	void getHurt(const int&, const int&);
	void getHealed(const int&);
	bool containsMouseAt(const sf::Vector2i&);
	void improveSkill(const SkillName&, const int&);
	int getSkillLevel(const SkillName&);
	bool checkIfRoleForResourceIsActive(InteractibleDoodad*);
	void toggleRole(const BrotherRole&);
	void equipShield(Shield*);
	void unequipShield();
	void equipMainHandWeaponOrTool(I_Equipment*);
	void unequipMainHandWeaponOrTool();
	bool heCouldAttack();
};