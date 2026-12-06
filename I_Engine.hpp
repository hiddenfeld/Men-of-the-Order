#pragma once
#include <vector>
#include <map>
#include "ResourceType.hpp"

struct I_Unit;
struct Goblin;
struct Brother;
struct InteractibleDoodad;
struct I_Equipment;
struct Building;
struct CraftingProcess;
struct Notification;

struct I_Engine {
	virtual void notifyAboutBrokenEquipment(I_Equipment*) = 0;

	virtual Building* getSpellBeadOrb() = 0;
	virtual Building* getWorkshop() = 0;
	virtual std::map<ResourceType, int>* getStockpile() = 0;
	virtual std::vector<Goblin*>* getGoblins() = 0;
	virtual std::vector<Brother*>* getBrothers() = 0;
	virtual std::vector<InteractibleDoodad*>* getInteractibleDoodads() = 0;
	virtual void acknowledgeHarvest(InteractibleDoodad*, const int&) = 0;
	virtual I_Unit* ascertainClosestValidAttackTargetForMonster(I_Unit*) = 0;
	virtual void notifyAboutBrotherChange(Brother*, Notification*) = 0;
	virtual void notifyAboutConstructionProgress(Building*, Notification*) = 0;
	virtual void notifyAboutCraftingProgress(Notification*) = 0;
	virtual void createNewItemFromCraftingProcessAndPushItIntoTheInventory(CraftingProcess*) = 0;
};