#include "CraftingProcess.hpp"

CraftingProcess::CraftingProcess(Building* _hostBuilding, const ItemName& _itemName)
	:	hostBuilding(_hostBuilding),
		itemName(_itemName)
{

};

CraftingProcess::CraftingProcess(Building* _hostBuilding, const ItemName& _itemName, const int& _overAllAccumulatedDurability)
	:	hostBuilding(_hostBuilding),
		itemName(_itemName),
	overAllAccumulatedDurability(_overAllAccumulatedDurability)
{
	
};