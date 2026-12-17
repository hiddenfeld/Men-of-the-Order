#pragma once
#include "I_Attackable.hpp"
#include "CountDownByUtility.cpp"
#include "OrderType.hpp"

struct Building;

struct I_Unit : public I_Attackable {

	int movementSpeed;
	int movementSpeedExtra{0};
	bool facingRight;
	int attackRangeExtra{0};
	int castRange{600};
	int aggroRange;
	OrderType activeOrder;
	I_Attackable* attackTarget;
	Building* constructionTarget{NULL};
	float swingCountdown;
	float swingSpeed;
	float swingSpeedExtra{0.0f};
	float swingRecoveryCountdown;
	float swingRecoverySpeed;
	float swingRecoverySpeedExtra{0.0f};
	int attackDamage;
	int attackDamageExtra{0};
	int chanceToHit;
	float hammerSwingCountdown{0.0f};
	float hammerSwingSpeed{2.5f};
	float hammerSwingSpeedExtra{0.0f};
	float hammerSwingRecoveryCountdown{0.0f};
	float hammerSwingRecoverySpeed{0.5f};
	float hammerSwingRecoverySpeedExtra{0.0f};
	float spawnCountdown{0.0f};
	float spawnSpeed{0.0f};

	I_Unit(I_Engine*, const sf::Vector2f&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	virtual void update(const float&, const float&, const bool&, const bool&) = 0;
	virtual void move(const float&, const float&, const bool&, I_Attackable*) = 0;
	virtual void checkAggro(const float&, const float&, const bool&) = 0;
	virtual void checkCharge(const float&, const float&, const bool&) = 0;
	virtual void checkWeaponSwing(const float&, const bool&) = 0;

	virtual void getHealed(const int&) = 0;
};