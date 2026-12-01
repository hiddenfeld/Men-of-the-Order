#include "I_Tool.hpp"

I_Tool::I_Tool(const ItemName& _itemName, const ToolType& _toolType, const int& _durability)
	:	I_Equipment(_itemName, EquipmentType::Tool, _durability),
		toolType(_toolType)		
{

};