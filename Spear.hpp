#pragma once
#include "I_Equipment.hpp"

struct Spear : public I_Equipment {
	int attackDamageExtra;
	int attackRangeExtra;

	Spear(const ItemName&, const int&, const int&, const int&);
};