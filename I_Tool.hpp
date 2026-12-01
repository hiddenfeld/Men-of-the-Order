#pragma once
#include "I_Equipment.hpp"
#include "ToolType.hpp"

struct I_Tool : public I_Equipment {
	ToolType toolType;

	I_Tool(const ItemName&, const ToolType&, const int&);
};