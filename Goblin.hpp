#pragma once
#include <iostream>
#include "I_Engine.hpp"
#include "I_Unit.hpp"
#include "OrderType.hpp"
#include "RespawnMode.hpp"
#include "SoundManager.hpp"

struct Brother;

struct Goblin : public I_Unit {
	int spawnPosition;
	int patrolPosition1;
	int patrolPosition2;
	bool patrolingToPoint1;
	float deadTimer{0.0f};
	RespawnMode respawnMode{RespawnMode::None};

	Goblin(I_Engine*, const int&, const int&);
	Goblin(I_Engine*, const int&, const int&, const int&);
	Goblin(I_Engine*, const int&, const int&, const int&, const RespawnMode&);
	Goblin(I_Engine*, const int&, const int&, const int&, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	void update(I_Engine*, const float&, const int&, const bool&, const bool&);
	void countDownCountdowns(const float&);
	void move(I_Engine*, const float&, const int&, const bool&, I_Unit*);
	void checkAggro(I_Engine*, const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkCharge(I_Engine*, const float&, const int&, const bool&);
	void checkSwing(I_Engine*, const float&, const bool&);
	void getHurt(const int&, const int&);
	void getHealed(const int&);
};