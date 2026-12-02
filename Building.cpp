#include "Building.hpp"

Building::Building() {
	depositedResources.insert({ResourceType::Wood, 0});
	depositedResources.insert({ResourceType::Herbs, 0});
};