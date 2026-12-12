#pragma once
#include "I_Engine.hpp"
#include "AttackableType.hpp"

struct I_Engine;

struct I_Attackable {
	I_Engine* engine;
	AttackableType attackableType;
	int position;
	int attackRange;
	int hp;
	int maxHp;
	bool webbed{false};

	virtual void getHurt(const int&, const int&) = 0;
	virtual void getWebbed() = 0;
};