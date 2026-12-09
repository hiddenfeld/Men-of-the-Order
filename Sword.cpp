#include "Sword.hpp"

Sword::Sword(const ItemName& _itemName, const int& _durability, const int& _damage)
	:	I_Equipment(_itemName, EquipmentType::ShortRangeMeleeWeapon, _durability),
		attackDamageExtra(_damage)
{

};