#pragma once
#include "Shield.hpp"

Shield::Shield(const ItemName& _itemName, const int& _durability, const int& _blockValue)
	:	I_Equipment(_itemName, EquipmentType::Shield, _durability),
		blockValue(_blockValue)
{

};