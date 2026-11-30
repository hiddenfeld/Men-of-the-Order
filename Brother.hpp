#pragma once
#include <cmath>
#include "I_Engine.hpp"
#include "I_Tool.hpp"
#include "I_Unit.hpp"
#include "Atlas.hpp"
#include "BrotherRole.hpp"
#include "CollisionType.hpp"
#include "Goblin.hpp"
#include "InteractibleDoodad.hpp"
#include "OrderType.hpp"
#include "Shield.hpp"
#include "SoundManager.hpp"
#include "Sword.hpp"

struct Goblin;

struct Brother : public I_Unit {
	std::string name;
	float blockCooldown;
	float blockSpeed;
	int chanceToBlock;
	float harvestCountdown;
	float harvestSpeed;
	InteractibleDoodad* harvestTarget{NULL};
	int toughnessSkill{0};
	int harvestSkill;
	BrotherRole currentRole;
	I_Equipment* mainHandWeaponOrTool{NULL};
	Shield* shield{NULL};

	Brother(I_Engine*, const std::string&, const BrotherRole&, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&, const float&, const int&, const float&, const int&);

	void update(I_Engine*, const float&, const int&, const bool&);
	void countDownCountdowns(const float&);
	void move(I_Engine*, const float&, const int&, const bool&);
	CollisionType checkCollision(I_Engine*);
	void checkAggro(I_Engine*);
	void checkCharge(I_Engine*, const float&, const int&, const bool&);
	void checkSwing(I_Engine*, const float&);
	void checkInitiateHarvest(I_Engine*, const int&);
	void checkOngoingHarvest(I_Engine*);
	int determineHarvestAmount();
	void getHurt(const int&);
	void getHealed(const int&);
	int getTotalAttackDamage();
	bool containsMouseAt(const sf::Vector2i&);
};