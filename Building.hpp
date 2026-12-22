#pragma once
#include <iostream>
#include <map>
#include <math.h>
#include <deque>
#include "I_Engine.hpp"
#include "Atlas.hpp"
#include "CraftingProcess.hpp"
#include "EnumsToStringUtility.cpp"
#include "Notification.hpp"
#include "ResourceType.hpp"

struct Building {
	I_Engine* engine;
	BuildingType type;
	sf::Vector2f position{0.0f, 0.0f};
	int level{0};
	int constructionPoints{0};
	int constructionPointsAccu{0};
	int requiredConstructionPointsForLevelUp{0};	// is defined in spawn->resetBuilding
	std::map<ResourceType, int> depositedResourcesForConstruction;
	std::map<ResourceType, int> depositedResourcesForCrafting;
	std::deque<CraftingProcess> craftingDeque;
	int progress{0};
	int leftContainsMouseAtCorrector{0};
	int rightContainsMouseAtCorrector{0};
	int topContainsMouseAtCorrector{0};
	int bottomContainsMouseAtCorrector{0};

	Building(I_Engine* _engine, const BuildingType&);

	void registerConstructionProgress(const int&);
	void registerCraftingProgress(const int&);
	bool hasEnoughResourcesForCraftingDequeTopOrItsEmpty();
	bool containsMouseAt(const sf::Vector2i&);
};