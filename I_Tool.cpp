#include "I_Tool.hpp"

I_Tool::I_Tool(const ToolType& _toolType, const int& _durability)
	:	I_Equipment(EquipmentType::Tool, _durability),
		toolType(_toolType)		
{

};