#pragma once
#include <iostream>
#include <map>
#include <math.h>
#include <queue>
#include "I_Engine.hpp"
#include "Atlas.hpp"
#include "CraftingProcess.hpp"
#include "EnumsToStringUtility.cpp"
#include "Notification.hpp"
#include "ResourceType.hpp"

struct Building {
	I_Engine* engine;
	BuildingType type;
	int position{0};
	int level{0};
	int constructionPoints{0};
	int constructionPointsAccu{0};
	int requiredConstructionPointsForLevelUp{100};
	std::map<ResourceType, int> depositedResourcesForConstruction;
	std::map<ResourceType, int> depositedResourcesForCrafting;
	std::queue<CraftingProcess> craftingQueue;
	int progress{0};

	Building(I_Engine* _engine, const BuildingType&);

	bool registerConstructionProgress(const int&);
	bool registerCraftingProgress(const int&);
	bool hasEnoughResourcesForCraftingQueueTop();
	bool containsMouseAt(const sf::Vector2i&);
};