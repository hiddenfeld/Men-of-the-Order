#include "FireStaff.hpp"

FireStaff::FireStaff(
	const ItemName& _itemName,
	const int& _durability,
	const int& _attackDamageExtra,
	const int& _attackRangeExtra)
	:	I_Equipment( _itemName, EquipmentType::MagicStaff, _durability),
		attackDamageExtra(_attackDamageExtra),
		attackRangeExtra(_attackRangeExtra)
{

};