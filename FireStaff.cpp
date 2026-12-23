#include "FireStaff.hpp"

FireStaff::FireStaff(
	const int& _durability,
	const int& _attackRangeExtra)
	:	I_Equipment(ItemName::FireStaff, EquipmentType::MagicStaff, _durability),
		attackRangeExtra(_attackRangeExtra)
{

};