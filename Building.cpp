#include "Building.hpp"

Building::Building(I_Engine* _engine)
	:	engine(_engine)
{
	depositedResources.insert({ResourceType::Wood, 0});
	depositedResources.insert({ResourceType::Herbs, 0});
};

bool Building::registerProgress(const int& _qualityPoints) {
	bool finished{false};
	progress++;
	constructionPointsAccu += _qualityPoints;
	if (progress >= 5) {
		finished = true;
		progress = 0;
		constructionPoints += constructionPointsAccu / 5;
		constructionPointsAccu = 0;
		depositedResources.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
		if (constructionPoints >= requiredConstructionPointsForLevelUp) {
			level++;
			requiredConstructionPointsForLevelUp += 100 * (int)pow(2, level);
		}
	}
	engine->notifyAboutConstructionProgress();
	return finished;
};