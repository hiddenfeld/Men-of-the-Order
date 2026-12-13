#pragma once
#include "Shield.hpp"

Shield::Shield(const ItemName& _itemName, const int& _durability, const int& _blockValue)
	:	I_Equipment(_itemName, Atlas::itemNameEquipmentTypes.at(_itemName), _durability),
		blockValue(_blockValue)
{

};

Shield::Shield(
	const ItemName& _itemName,
	const int& _durability,
	const int& _blockValue,
	const float& _blockingAcceleration,
	const float& _speedReduction)
	:	I_Equipment(_itemName, Atlas::itemNameEquipmentTypes.at(_itemName), _durability),
		blockValue(_blockValue),
		blockingAcceleration(_blockingAcceleration),
		slowDown(_speedReduction)
{

};