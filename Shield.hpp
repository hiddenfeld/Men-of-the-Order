#pragma once
#include "I_Equipment.hpp"

struct Shield : public I_Equipment {
	int blockValue;

	Shield(const int&, const int&);
};