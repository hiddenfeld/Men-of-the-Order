#pragma once
#include <map>
#include "ResourceType.hpp"

struct Recipe {
	std::map<ResourceType, int> costs;
	ItemName itemName;
};