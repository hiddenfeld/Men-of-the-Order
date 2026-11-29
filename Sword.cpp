#include "Sword.hpp"

Sword::Sword(const int& _durability, const int& _damage)
	:	I_Equipment(EquipmentType::Weapon, _durability),
		damage(_damage)
{

};