#pragma once
#include "I_Equipment.hpp"

I_Equipment::I_Equipment(const EquipmentType& _type, const int& _durability)
	:	type(_type),
		durability(_durability)
{

};

I_Equipment::I_Equipment(const EquipmentType& _type, const int& _durability, Brother* _brother)
	:	type(_type),
		durability(_durability),
		brother(_brother)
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