#pragma once
#include "I_Equipment.hpp"

struct FireStaff : public I_Equipment {
	int attackDamageExtra{0};
	int attackRangeExtra{0};
	FireStaff(const ItemName&, const int&, const int&, const int&);
};