#pragma once
#include "EquipmentType.hpp"

struct Brother;

struct I_Equipment {
	EquipmentType type;
	int durability;
	Brother* brother{nullptr};

	I_Equipment(const EquipmentType&, const int&);
	I_Equipment(const EquipmentType&, const int&, Brother*);

	void decreaseDurability();
	void decreaseDurability(const int&);
};