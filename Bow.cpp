#include "Bow.hpp"

Bow::Bow(const ItemName& _itemName, const int& _durability, const int& _damage, const int& _attackRangeExtra, const float& _swingSpeedExtra, const float& _projectileSpeedExtra)
	:	I_Equipment(_itemName, EquipmentType::Bow, _durability),
		attackDamageExtra(_damage),
		attackRangeExtra(_attackRangeExtra),
		swingSpeedExtra(_swingSpeedExtra),
		projectileSpeedExtra(_projectileSpeedExtra)
{
	twoHander = true;
};