#include "Building.hpp"

Building::Building(I_Engine* _engine, const BuildingType& _type)
	:	engine(_engine),
		type(_type)
{
	depositedResourcesForConstruction.insert({ResourceType::Wood, 0});
	depositedResourcesForConstruction.insert({ResourceType::Herbs, 0});
	depositedResourcesForCrafting.insert({ResourceType::Wood, 0});
	depositedResourcesForCrafting.insert({ResourceType::Herbs, 0});
};

bool Building::registerConstructionProgress(const int& _qualityPoints) {
	bool finished{false};
	Notification* notification{NULL};
	progress++;
	constructionPointsAccu += _qualityPoints;
	if (progress >= 5) {
		finished = true;
		progress = 0;
		constructionPoints += constructionPointsAccu / 5;
		constructionPointsAccu = 0;
		depositedResourcesForConstruction.at(ResourceType::Wood) -= Atlas::woodNeededPerConstruction;
		if (constructionPoints >= requiredConstructionPointsForLevelUp) {
			level++;
			if (level == 1)
				notification = new Notification(convertBuildingTypeToString(type) + " construction finished", &Atlas::pleasentNotificationTextFillColor);
			else
				notification = new Notification(convertBuildingTypeToString(type) + " upgrade finished", &Atlas::pleasentNotificationTextFillColor);
			requiredConstructionPointsForLevelUp += 100 * (int)pow(2, level);
		}
	}
	engine->notifyAboutConstructionProgress(this, notification);
	return finished;
};

bool Building::registerCraftingProgress(const int& _durabilityPoints) {
	bool finished{false};
	Notification* notification{NULL};
	CraftingProcess& cp{craftingDeque.front()};
	cp.craftingStepProgress++;
	cp.craftingStepAccumulatedDurability += _durabilityPoints;
	if (cp.craftingStepProgress >= 5) {
		finished = true;
		cp.craftingStepProgress = 0;
		cp.overAllProgress++;
		cp.overAllAccumulatedDurability += cp.craftingStepAccumulatedDurability / 5;
		cp.craftingStepAccumulatedDurability = 0;
		if (cp.overAllProgress >= level) {
			// item is finished
			std::map<ResourceType, int> requiredResources{Atlas::recipes.at(type).at(cp.itemName)};
			for (std::map<ResourceType, int>::iterator it{requiredResources.begin()}; it != requiredResources.end(); it++)
				depositedResourcesForCrafting.at(it->first) -= it->second;
			if (Atlas::itemNameEquipmentTypes.at(cp.itemName) != EquipmentType::None) {
				engine->createNewItemFromCraftingProcessAndPushItIntoTheInventory(&cp);
				notification = new Notification("New " + convertItemNameToString(cp.itemName) + " crafted", &Atlas::pleasentNotificationTextFillColor);
			} else
				engine->getStockpile()->at(Atlas::itemNameResourceTypes.at(cp.itemName)) += cp.overAllAccumulatedDurability;
			craftingDeque.pop_front();
		}
	}
	if (type == BuildingType::Workshop)
		engine->notifyAboutWorkshopCraftingProgress(notification);
	if (type == BuildingType::SpellBeadOrb)
		engine->notifyAboutSpellBeadOrbCraftingProgress(notification);
	return finished;
};

bool Building::hasEnoughResourcesForCraftingDequeTopOrItsEmpty() {
	if (!craftingDeque.empty()) {
		std::map<ResourceType, int> requiredResources{Atlas::recipes.at(type).at(craftingDeque.front().itemName)};
		for (std::map<ResourceType, int>::iterator it{requiredResources.begin()}; it != requiredResources.end(); it++) {
			if (depositedResourcesForCrafting.at(it->first) < it->second)
				return false;
		}
	}
	return true;
};

bool Building::containsMouseAt(const sf::Vector2i& _mousePosition) {
	sf::IntRect spriteBounds{Atlas::spriteBounds.at(Atlas::buildingTypeSpriteNames.at(type))};
	if (_mousePosition.x < position + leftContainsMouseAtCorrector - spriteBounds.width  / 3)
		return false;
	if (_mousePosition.x > position + rightContainsMouseAtCorrector + spriteBounds.width  / 3)
		return false;
	if (_mousePosition.y < topContainsMouseAtCorrector - spriteBounds.height / 3)
		return false;
	if (_mousePosition.y > bottomContainsMouseAtCorrector + spriteBounds.height / 3)
		return false;
	return true;
};