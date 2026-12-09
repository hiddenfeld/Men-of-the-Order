#include "Spear.hpp"

Spear::Spear(const ItemName& _itemName, const int& _durability, const int& _damage, const int& _attackRangeExtra)
	:	I_Equipment(_itemName, EquipmentType::LongRangeMeleeWeapon, _durability),
		attackDamageExtra(_damage),
		attackRangeExtra(_attackRangeExtra)
{
	twoHander = true;
};