#pragma once
#include "I_Engine.hpp"
#include "CountDownByUtility.cpp"
#include "OrderType.hpp"

struct Building;

struct I_Unit {
	
	I_Engine* engine;
	int position;
	int movementSpeed;
	int movementSpeedExtra{0};
	bool facingRight;
	int hp;
	int maxHp;
	int attackRange;
	int attackRangeExtra{0};
	int castRange{600};
	int aggroRange;
	OrderType activeOrder;
	I_Unit* attackTarget;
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

	I_Unit(I_Engine*, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	virtual void update(I_Engine*, const float&, const int&, const bool&, const bool&) = 0;
	virtual void move(I_Engine*, const float&, const int&, const bool&, I_Unit*) = 0;
	virtual void checkAggro(I_Engine*, const float&, const bool&) = 0;
	virtual void checkCharge(I_Engine*, const float&, const int&, const bool&) = 0;
	virtual void checkSwing(I_Engine*, const float&, const bool&) = 0;

	virtual void getHurt(const int&, const int&) = 0;
	virtual void getHealed(const int&) = 0;
};