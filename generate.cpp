#include "C_Engine.hpp"

void C_Engine::clearLevel() {
	backgroundTreePositions.clear();
	for (unsigned int i{0}; i < interactibleDoodads.size(); i++) {
		delete(interactibleDoodads.at(i));
	};
	interactibleDoodads.clear();
	for (unsigned int i{0}; i < goblins.size(); i++) {
		delete(goblins.at(i));
	};
	goblins.clear();
	for (unsigned int i{0}; i < goblinMages.size(); i++) {
		delete(goblinMages.at(i));
	};
	goblinMages.clear();
	for (unsigned int i{0}; i < spellOrbs.size(); i++) {
		delete(spellOrbs.at(i));
	};
	spellOrbs.clear();
	foregroundTreePositions.clear();
};

void C_Engine::generateForestLevel() {
	for (int i{0}; i <= 40; i++) {
		backgroundTreePositions.push_back((i - 20) * 1100);
	}
	for (int i{-7}; i <= 7; i++) {
		if (std::abs(i) > 1) {
			InteractibleDoodad* doodad{new InteractibleDoodad(i * 3550, (InteractibleDoodadType)randomIntFromZeroTo(1), std::abs(i) * 100)};
			interactibleDoodads.push_back(doodad);
		}
	}
	for (int i{0}; i <= 40; i++) {
		foregroundTreePositions.push_back((i - 20) * 2050);
	}
	goblins.push_back(new Goblin(this, -4200, 900));
    goblins.push_back(new Goblin(this,  4200, 900));

	goblins.push_back(new Goblin(this, -8200, 900));
    goblins.push_back(new Goblin(this,  8200, 900));

    goblins.push_back(new Goblin(this, -12200, 820));
    goblins.push_back(new Goblin(this,  12250, 820));
	goblins.push_back(new Goblin(this, -12600, 850));
    goblins.push_back(new Goblin(this,  12700, 850));
    goblinMages.push_back(new GoblinMage(this, -12750, 840));
    goblinMages.push_back(new GoblinMage(this,  12750, 845));

    goblins.push_back(new Goblin(this, -16000, 500));
    goblins.push_back(new Goblin(this,  16500, 500));
    goblins.push_back(new Goblin(this, -16100, 550));
    goblins.push_back(new Goblin(this,  16200, 600));
    goblins.push_back(new Goblin(this, -15900, 530));
    goblins.push_back(new Goblin(this,  15900, 530));
    goblinMages.push_back(new GoblinMage(this, -16300, 550));
    goblinMages.push_back(new GoblinMage(this,  16400, 600));
    goblinMages.push_back(new GoblinMage(this, -16100, 530));
    goblinMages.push_back(new GoblinMage(this,  16100, 530));

	goblins.push_back(new Goblin(this, -20000, 500));
    goblins.push_back(new Goblin(this,  20500, 500));
    goblins.push_back(new Goblin(this, -20100, 550));
    goblins.push_back(new Goblin(this,  20200, 600));
    goblins.push_back(new Goblin(this, -19900, 530));
    goblins.push_back(new Goblin(this,  19900, 530));
    goblinMages.push_back(new GoblinMage(this, -20300, 550));
    goblinMages.push_back(new GoblinMage(this,  20400, 600));
    goblinMages.push_back(new GoblinMage(this, -20100, 570));
    goblinMages.push_back(new GoblinMage(this,  20100, 570));
    goblinMages.push_back(new GoblinMage(this, -20200, 615));
    goblinMages.push_back(new GoblinMage(this,  20250, 615));
};

void C_Engine::generateCampsiteLevel() {
	backgroundTreePositions.push_back(-5800);
	backgroundTreePositions.push_back(-5400);
	for (int i{0}; i <= 10; i++)
		if (std::abs(i - 5) > 2)
			backgroundTreePositions.push_back((i - 5) * 1000);
	backgroundTreePositions.push_back(5400);
	backgroundTreePositions.push_back(5800);
	for (int i{0}; i <= 10; i++)
		foregroundTreePositions.push_back((i - 5) * 2050);
};