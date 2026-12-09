#pragma once
#include "I_Equipment.hpp"

struct Sword : public I_Equipment {
	int attackDamageExtra;

	Sword(const ItemName&, const int&, const int&);
};