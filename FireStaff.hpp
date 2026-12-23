#pragma once
#include "I_Equipment.hpp"

struct FireStaff : public I_Equipment {
	int attackRangeExtra{0};
	FireStaff(const int&, const int&);
};