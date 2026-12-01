#pragma once
#include "I_Equipment.hpp"

I_Equipment::I_Equipment(const ItemName& _itemName, const EquipmentType& _type, const int& _durability)
	:	itemName(_itemName),
		type(_type),
		durability(_durability)
{

};

void I_Equipment::decreaseDurability() {
	if (durability > 0)
		durability--;
};

void I_Equipment::decreaseDurability(const int& _damage) {
	if (durability > 0) {
		durability -= _damage;
		if (durability < 0)
			durability = 0;
	}
};