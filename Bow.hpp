#pragma once
#include "I_Equipment.hpp"

struct Bow : public I_Equipment {
	int attackDamageExtra;
	int attackRangeExtra;
	float swingSpeedExtra;
	float projectileSpeedExtra;

	Bow(const ItemName&, const int&, const int&, const int&, const float&, const float&);
};