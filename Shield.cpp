#pragma once
#include "Shield.hpp"

Shield::Shield(const int& _durability, const int& _blockValue)
	:	I_Equipment(EquipmentType::Shield, _durability),
		blockValue(_blockValue)
{

};