#pragma once
#include <iostream>
#include "I_Engine.hpp"
#include "I_Unit.hpp"
#include "OrderType.hpp"
#include "RespawnMode.hpp"
#include "SoundManager.hpp"
#include "Webbing.hpp"

struct Brother;

struct WebbingDevil : public I_Unit {
	int spawnPosition;
	int patrolPosition1;
	int patrolPosition2;
	bool patrolingToPoint1;
	float deadTimer{0.0f};
	RespawnMode respawnMode{RespawnMode::None};
	I_Attackable* webbingTarget;

	WebbingDevil(I_Engine*, I_Attackable*, const int&, const int&);
	WebbingDevil(I_Engine*, I_Attackable*, const int&, const int&, const int&, const bool&);
	WebbingDevil(I_Engine*, I_Attackable*, const int&, const int&, const int&, const RespawnMode&);
	WebbingDevil(I_Engine*, I_Attackable*, const int&, const int&, const int&, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	void update(const float&, const int&, const bool&, const bool&);
	void countDownCountdowns(const float&);
	void move(const float&, const int&, const bool&, I_Attackable*);
	void checkAggro(const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkCharge(const float&, const int&, const bool&);
	void checkWeaponSwing(const float&, const bool&);
	void getHurt(const int&, const int&);
	void getHealed(const int&);
	void getWebbed();
};