#pragma once
#include "EquipmentType.hpp"
#include "ItemName.hpp"

struct Brother;

struct I_Equipment {
	ItemName itemName;
	EquipmentType type;
	bool twoHander{false};
	int durability;
	Brother* brother{nullptr};
	bool wasUnequippedDuringAdventure{false};

	I_Equipment(const ItemName&, const EquipmentType&, const int&);

	void decreaseDurability();
	void decreaseDurability(const int&);
};