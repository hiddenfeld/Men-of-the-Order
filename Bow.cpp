#include "Bow.hpp"

Bow::Bow(const ItemName& _itemName, const int& _durability, const int& _damage, const int& _attackRangeExtra)
	:	I_Equipment(_itemName, EquipmentType::Bow, _durability),
		attackDamageExtra(_damage),
		attackRangeExtra(_attackRangeExtra)
{
	twoHander = true;
};