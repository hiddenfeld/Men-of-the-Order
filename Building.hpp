#pragma once
#include <map>
#include "ResourceType.hpp"

struct Building {
	int level{0};
	int constructionPoints{0};
	std::map<ResourceType, int> depositedResources;
	int progress{0};

	Building();
};