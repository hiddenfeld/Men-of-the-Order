#pragma once
#include <vector>
#include <map>
#include "SFML/Graphics.hpp"
#include "Force.hpp"
#include "LearningSetting.hpp"
#include "ResourceType.hpp"
#include "TravelLocation.hpp"

struct I_Equipment;
struct I_Unit;
struct Arrow;
struct Brother;
struct Building;
struct CraftingProcess;
struct CursingDevil;
struct Goblin;
struct GoblinMage;
struct InteractibleDoodad;
struct Notification;
struct SpellOrb;
struct Webbing;
struct WebbingDevil;

struct I_Engine {
	virtual void notifyAboutBrokenEquipment(std::string*, I_Equipment*) = 0;

	virtual Building* getSpellBeadOrb() = 0;
	virtual Building* getWorkshop() = 0;
	virtual std::map<ResourceType, int>* getStockpile() = 0;
	virtual std::vector<CursingDevil*>* getCursingDevils() = 0;
	virtual std::vector<WebbingDevil*>* getEightLeggedDevils() = 0;
	virtual std::vector<Goblin*>* getGoblins() = 0;
	virtual std::vector<GoblinMage*>* getGoblinMages() = 0;
	virtual std::vector<Webbing*>* getWebbings() = 0;
	virtual std::vector<WebbingDevil*>* getWebbingDevils() = 0;
	virtual std::vector<Brother*>* getBrothers() = 0;
	virtual std::vector<InteractibleDoodad*>* getInteractibleDoodads() = 0;
	virtual void acknowledgeHarvestInitiation(Brother*) = 0;
	virtual void acknowledgeHarvest(InteractibleDoodad*, const int&) = 0;
	virtual I_Unit* ascertainClosestValidAttackTargetForMonster(I_Unit*) = 0;
	virtual void notifyAboutBrotherChange(Brother*, Notification*) = 0;
	virtual void notifyAboutInventoryChange() = 0;
	virtual void notifyAboutConstructionProgress(Building*, Notification*) = 0;
	virtual void notifyAboutWorkshopCraftingProgress(Notification*) = 0;
	virtual void notifyAboutSpellBeadOrbCraftingProgress(Notification*) = 0;
	virtual void createNewItemFromCraftingProcessAndPushItIntoTheInventory(CraftingProcess*) = 0;
	virtual void launchArrow(Arrow*) = 0;
	virtual void launchSpellOrb(SpellOrb*) = 0;
	virtual int getWorldViewCenterY() = 0;
	virtual float getLeftEdgeOfTheMap() = 0;
	virtual float getRightEdgeOfTheMap() = 0;
	virtual std::vector<I_Equipment*>* getInventory() = 0;
	virtual TravelLocation getCurrentLocation() = 0;
	virtual bool gotAnArrowForAnArcherToShoot(Brother*) = 0;
	virtual void consumeResources(Brother*, const ResourceType&, const int&) = 0;
	virtual LearningSetting getLearningSetting() = 0;
	virtual void receiveNewWebbing(Webbing*) = 0;
	virtual bool collisionToTheLeftDetected(const sf::Vector2f&, const Force&) = 0;
	virtual bool collisionToTheRightDetected(const sf::Vector2f&, const Force&) = 0;
	virtual void refundArrowToParty() = 0;
	virtual void refundArrowToStockpile() = 0;
    virtual void marry(Brother*, I_Equipment*) = 0;
    virtual void divorce(Brother*, I_Equipment*) = 0;
	virtual float getVolume(const sf::Vector2f&) = 0;
};