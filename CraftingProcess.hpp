#pragma once
#include "ItemName.hpp"

struct Building;

struct CraftingProcess {
	Building* hostBuilding;
	ItemName itemName;
	int overAllProgress{0};
	int overAllAccumulatedDurability{0};
	int craftingStepProgress{0};
	int craftingStepAccumulatedDurability{0};

	CraftingProcess(Building*, const ItemName&);
	CraftingProcess(Building*, const ItemName&, const int&);
};