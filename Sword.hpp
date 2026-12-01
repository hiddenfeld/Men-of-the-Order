#pragma once
#include "I_Equipment.hpp"

struct Sword : public I_Equipment {
	int damage;

	Sword(const ItemName&, const int&, const int&);
};