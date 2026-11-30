#pragma once
#include <vector>

struct I_Unit;
struct Goblin;
struct Brother;
struct InteractibleDoodad;

struct I_Engine {
	virtual std::vector<Goblin*>* getGoblins() = 0;
	virtual I_Unit* getProtector() = 0;
	virtual I_Unit* getHarvester() = 0;
	virtual std::vector<Brother*>* getBrothers() = 0;
	virtual std::vector<InteractibleDoodad*>* getInteractibleDoodads() = 0;
	virtual void acknowledgeHarvest(InteractibleDoodad*, const int&) = 0;
};