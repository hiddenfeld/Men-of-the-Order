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
#include "CursingDevil.hpp"
#include "FireStaff.hpp"
#include "Goblin.hpp"
#include "GoblinMage.hpp"
#include "InteractibleDoodad.hpp"
#include "Line.hpp"
#include "OrderType.hpp"
#include "Shield.hpp"
#include "SkillName.hpp"
#include "SoundManager.hpp"
#include "Spear.hpp"
#include "Sword.hpp"
#include "Webbing.hpp"
#include "WebbingDevil.hpp"

struct Goblin;

struct Brother : public I_Unit {
	static const float antiAirbornArcherArrowOriginYOffset;
	static const float antiGroundArcherArrowOriginYOffset;

	bool inParty{true};
	std::string name;
	float blockCooldown;
	float blockSpeed;
	float blockSpeedExtra{0.0f};
	float harvestCountdown;
	float harvestSpeed;
	float harvestSpeedExtra{0.0f};
	InteractibleDoodad* harvestTarget{NULL};
	std::map<BrotherRole, std::pair<bool, bool>> roles;	// First bool: Role active or not? Second bool: Allowed to execute role without tool?
	I_Equipment* mainHandWeaponOrTool{NULL};
	Shield* shield{NULL};
	std::map<SkillName, std::pair<int, int>> skills;	// XP and skill level, XP is only used by incremental learning
	sf::Vector2f restingPosition{0.0f, 0.0f};
	I_Unit* kitingTarget{NULL};
	float spellBeadCraftingCountdown{0.0f};
	float spellBeadCraftingSpeed{2.0f};
	float spellBeadCraftingSpeedExtra{0.0f};
	float spellBeadCraftingRecoveryCountdown{0.0f};
	float spellBeadCraftingRecoverySpeed{0.5f};
	float spellBeadCraftingRecoverySpeedExtra{0.0f};
	EquipmentType autoEquipMainHand{EquipmentType::NONE};
	EquipmentType autoEquipShield{EquipmentType::NONE};
	ToolType autoEquipToolType{ToolType::Hammer};

	Brother(I_Engine*, const std::string&, const sf::Vector2f&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const float&, const float&);

	void update(const float&, const float&, const bool&);
	void countDownCountdowns(const float&);
	void move(const float&, const float&, I_Attackable*);
	CollisionType checkCollision();
	void checkAggro(const float&, const float&);
	bool checkSwitchToBuild();
	bool checkSwitchToWoodCraft();
	bool checkSwitchToSpellBeadCraft();
	void checkCharge(const float&, const float&);
	void checkWeaponSwing(const float&);
	void checkWeaponSwingFinish(const float&);
	void checkBuildingHammerSwing(const float&);
	void checkCraftingHammerSwing(const float&);
	void checkSwingSpellBeadCrafter(const float&);
	void checkInitiateHarvest(const float&);
	void checkOngoingConstruction(const float&);
	void checkOngoingCrafting(const float&);
	void checkOngoingSpellBeadCrafting(const float&);
	void checkOngoingHarvest();
	I_Attackable* determineAttackTargetWithinAttackRange(const AttackTargetDeterminationMode&);
	bool validateAttackable(I_Attackable*, const AttackTargetDeterminationMode&);
	bool theLineOfFireIsClear(I_Attackable*);
	bool theOtherBrotherIsInLineOfFire(I_Attackable*, Brother*);
	int determineHarvestAmount();
	void getHurt(const int&, const sf::Vector2f&);
	void getHealed(const int&);
	bool containsMouseAt(const sf::Vector2i&);
	void improveSkillExperience(const SkillName&, const int&);
	void improveSkillLevel(const SkillName&, const int&);
	void reduceSkill(const SkillName&, const int&);
	int getExperiencePoints(const SkillName&);
	int getSkillLevel(const SkillName&);
	bool checkIfRoleForResourceIsActive(InteractibleDoodad*);
	void equipShield(Shield*);
	void unequipShield();
	void equipMainHandWeaponOrTool(I_Equipment*);
	void unequipMainHandWeaponOrTool();
	bool heCouldAttack();
	void die();
	void attemptToLearn(const SkillName&);
	void getWebbed();
	bool validateRoleExecution(const BrotherRole&);
	void executeAutoEquip();
};