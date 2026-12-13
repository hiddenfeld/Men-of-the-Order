#include "C_Engine.hpp"

void C_Engine::clearLevel() {
	backgroundTreePositions.clear();
	backgroundDeadTreePositions.clear();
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
	for (unsigned int i{0}; i < webbings.size(); i++) {
		delete(webbings.at(i));
	};
	webbings.clear();
	for (unsigned int i{0}; i < webbingDevils.size(); i++) {
		delete(webbingDevils.at(i));
	};
	webbingDevils.clear();
	for (unsigned int i{0}; i < arrows.size(); i++) {
		delete(arrows.at(i));
	};
	arrows.clear();
	for (unsigned int i{0}; i < spellOrbs.size(); i++) {
		delete(spellOrbs.at(i));
	};
	spellOrbs.clear();
	foregroundTreePositions.clear();
	foregroundDeadTreePositions.clear();
};

void C_Engine::generateEasyForestLevel() {
	leftEdgeOfTheMap  = -24000;
	rightEdgeOfTheMap =  24000;
	for (int i{0}; i <= 44; i++) {
		backgroundTreePositions.push_back((i - 22) * 1100);
	}
	for (int i{-7}; i <= 7; i++) {
		if (std::abs(i) > 1) {
			InteractibleDoodad* doodad{new InteractibleDoodad({(float)(i * 3250), 0.0f}, (InteractibleDoodadType)randomIntFromZeroTo(1), std::abs(i) * 100)};
			interactibleDoodads.push_back(doodad);
		}
	}
	for (int i{0}; i <= 40; i++) {
		foregroundTreePositions.push_back((i - 20) * 2050);
	}
	goblins.push_back(new Goblin(this, {-4200.0f, 470.0f}, 900, 0.0f));
    goblins.push_back(new Goblin(this, { 4200.0f, 470.0f}, 900, 0.0f));

	goblins.push_back(new Goblin(this, {-8200.0f, 470.0f}, 900, 0.0f));
    goblins.push_back(new Goblin(this, { 8200.0f, 470.0f}, 900, 0.0f));

    goblins.push_back(new Goblin(this, {-12200.0f, 470.0f}, 820, -1.0f));
    goblins.push_back(new Goblin(this, { 12250.0f, 470.0f}, 820, -1.0f));
	goblins.push_back(new Goblin(this, {-12600.0f, 470.0f}, 850, 1.0f));
    goblins.push_back(new Goblin(this, { 12700.0f, 470.0f}, 850, 1.0f));

    goblins.push_back(new Goblin(this, {-16000.0f, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 16500.0f, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-16100.0f, 470.0f}, 550, 2.0f));
    goblins.push_back(new Goblin(this, { 16200.0f, 470.0f}, 600, 2.0f));

	goblins.push_back(new Goblin(this, {-20000.0f, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 20500.0f, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-20100.0f, 470.0f}, 550,  0.0f));
    goblins.push_back(new Goblin(this, { 20200.0f, 470.0f}, 600,  0.0f));
    goblins.push_back(new Goblin(this, {-19900.0f, 470.0f}, 530, 2.0f));
    goblins.push_back(new Goblin(this, { 19900.0f, 470.0f}, 530, 2.0f));
    goblinMages.push_back(new GoblinMage(this, {-20200.0f, 470.0f}, 615, -1.0f));
    goblinMages.push_back(new GoblinMage(this, { 20250.0f, 470.0f}, 615, -1.0f));
};

void C_Engine::generateHarderForestLevel() {
	leftEdgeOfTheMap  = -24000;
	rightEdgeOfTheMap =  24000;
	for (int i{0}; i <= 40; i++) {
		backgroundTreePositions.push_back((i - 20) * 1100);
	}
	int logs{0};
	int herbs{0};
	const int totalNumber{20};
	for (int i{-6}; i <= 6; i++) {
		if (std::abs(i) > 1) {
			InteractibleDoodadType type{(InteractibleDoodadType)randomIntFromZeroTo(1)};
			if (   type == InteractibleDoodadType::Bush
				&& herbs >= totalNumber / 2)
				type = InteractibleDoodadType::Log;
			else if (   type == InteractibleDoodadType::Log
				&& logs >= totalNumber / 2)
				type = InteractibleDoodadType::Bush;
			if (type == InteractibleDoodadType::Bush)
				herbs++;
			else if (type == InteractibleDoodadType::Log)
				logs++;
			interactibleDoodads.push_back(new InteractibleDoodad({(float)(i * 3620 + 300), 0.0f}, type, std::abs(i) * 200));
			type = (InteractibleDoodadType)randomIntFromZeroTo(1);
			if (   type == InteractibleDoodadType::Bush
				&& herbs >= totalNumber / 2)
				type = InteractibleDoodadType::Log;
			else if (   type == InteractibleDoodadType::Log
					 && logs >= totalNumber / 2)
				type = InteractibleDoodadType::Bush;
			if (type == InteractibleDoodadType::Bush)
				herbs++;
			else if (type == InteractibleDoodadType::Log)
				logs++;
			interactibleDoodads.push_back(new InteractibleDoodad({(float)(i * 3620 - 300), 0.0f}, type, std::abs(i) * 200));
		}
	}
	for (int i{0}; i <= 40; i++) {
		foregroundTreePositions.push_back((i - 20) * 2050);
	}

	float randomDirection{-1.0f};
	if (randomIntFromZeroTo(1) == 1)
		randomDirection = 1.0f;
	goblins.push_back(new Goblin(this, {-21900.0f * randomDirection, 470.0f}, {-21900.0f, 470.0f}, {21900.0f, 470.0f}, RespawnMode::Group, -2.0f));
	goblins.push_back(new Goblin(this, {-21950.0f * randomDirection, 470.0f}, {-21950.0f, 470.0f}, {21950.0f, 470.0f}, RespawnMode::Group, 0.0f));
    goblinMages.push_back(new GoblinMage(this, {-22000.0f * randomDirection, 470.0f}, {-22000.0f, 470.0f}, {22000.0f, 470.0f}, RespawnMode::Group, 2.0f));

	goblins.push_back(new Goblin(this, {-4200, 470.0f}, 900, -2.0f));
    goblins.push_back(new Goblin(this, { 4300, 470.0f}, 850, -2.0f));
	goblinMages.push_back(new GoblinMage(this, {-4300, 470.0f}, 750, 2.0f));
    goblinMages.push_back(new GoblinMage(this, { 4400, 470.0f}, 700, 2.0f));

	goblins.push_back(new Goblin(this, {-8200, 470.0f}, 900, -1.0f));
    goblins.push_back(new Goblin(this, { 8200, 470.0f}, 900, -1.0f));

    goblins.push_back(new Goblin(this, {-12200, 470.0f}, 820, -2.0f));
    goblins.push_back(new Goblin(this, { 12250, 470.0f}, 820, -2.0f));
	goblins.push_back(new Goblin(this, {-12600, 470.0f}, 850,  2.0f));
    goblins.push_back(new Goblin(this, { 12700, 470.0f}, 850,  2.0f));
    goblinMages.push_back(new GoblinMage(this, {-12750, 470.0f}, 840, 0.0f));
    goblinMages.push_back(new GoblinMage(this, { 12750, 470.0f}, 845, 0.0f));

    goblins.push_back(new Goblin(this, {-16000, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 16500, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-16100, 470.0f}, 550,  0.0f));
    goblins.push_back(new Goblin(this, { 16200, 470.0f}, 600,  0.0f));
    goblins.push_back(new Goblin(this, {-15900, 470.0f}, 530,  2.0f));
    goblins.push_back(new Goblin(this, { 15900, 470.0f}, 530,  2.0f));
    goblinMages.push_back(new GoblinMage(this, {-16300, 470.0f}, 550, -1.0f));
    goblinMages.push_back(new GoblinMage(this, { 16400, 470.0f}, 600, -1.0f));
    goblinMages.push_back(new GoblinMage(this, {-16100, 470.0f}, 530, 1.0f));
    goblinMages.push_back(new GoblinMage(this, { 16100, 470.0f}, 530, 1.0f));

	goblins.push_back(new Goblin(this, {-20000, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 20500, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-20100, 470.0f}, 550,  2.0f));
    goblins.push_back(new Goblin(this, { 20200, 470.0f}, 600,  2.0f));
    goblins.push_back(new Goblin(this, {-19900, 470.0f}, 530,  3.0f));
    goblins.push_back(new Goblin(this, { 19900, 470.0f}, 530,  3.0f));
    goblinMages.push_back(new GoblinMage(this, {-20300, 470.0f}, 550, -1.0f));
    goblinMages.push_back(new GoblinMage(this, { 20400, 470.0f}, 600, -1.0f));
    goblinMages.push_back(new GoblinMage(this, {-20100, 470.0f}, 570, 0.0f));
    goblinMages.push_back(new GoblinMage(this, { 20100, 470.0f}, 570, 0.0f));
    goblinMages.push_back(new GoblinMage(this, {-20200, 470.0f}, 615, 1.0f));
    goblinMages.push_back(new GoblinMage(this, { 20250, 470.0f}, 615, 1.0f));
};

void C_Engine::generateWebbyForestLevel() {
	leftEdgeOfTheMap  = -24000;
	rightEdgeOfTheMap =  24000;
	for (int i{0}; i <= 2; i++) {
		backgroundTreePositions.push_back((i - 1) * 1100);
	}
	for (int i{-20}; i <= 20; i++) {
		if (std::abs(i) > 0)
			backgroundDeadTreePositions.push_back(i * 1500);
	}
	int logs{0};
	int herbs{0};
	const int totalNumber{20};
	for (int i{-6}; i <= 6; i++) {
		if (std::abs(i) > 0) {
			InteractibleDoodadType type{(InteractibleDoodadType)randomIntFromZeroTo(1)};
			if (   type == InteractibleDoodadType::Bush
				&& herbs >= totalNumber / 2)
				type = InteractibleDoodadType::Log;
			else if (   type == InteractibleDoodadType::Log
				&& logs >= totalNumber / 2)
				type = InteractibleDoodadType::Bush;
			if (type == InteractibleDoodadType::Bush)
				herbs++;
			else if (type == InteractibleDoodadType::Log)
				logs++;
			interactibleDoodads.push_back(new InteractibleDoodad({(float)(i * 3620 + 300), 0.0f}, type, std::abs(i) * 200));
			type = (InteractibleDoodadType)randomIntFromZeroTo(1);
			if (   type == InteractibleDoodadType::Bush
				&& herbs >= totalNumber / 2)
				type = InteractibleDoodadType::Log;
			else if (   type == InteractibleDoodadType::Log
					 && logs >= totalNumber / 2)
				type = InteractibleDoodadType::Bush;
			if (type == InteractibleDoodadType::Bush)
				herbs++;
			else if (type == InteractibleDoodadType::Log)
				logs++;
			interactibleDoodads.push_back(new InteractibleDoodad({(float)(i * 3620 - 300), 0.0f}, type, std::abs(i) * 200));
		}
	}
	foregroundTreePositions.push_back(750);
	foregroundTreePositions.push_back(-1250);
	for (int i{-17}; i <= 17; i++) {
		if (std::abs(i) > 0)
			foregroundDeadTreePositions.push_back(i * 2550);
	}

	float randomDirection{-1.0f};
	if (randomIntFromZeroTo(1) == 1)
		randomDirection = 1.0f;
	goblins.push_back(new Goblin(this, {-21900.0f * randomDirection, 470.0f}, {-21900.0f, 470.0f}, {21900.0f, 470.0f}, RespawnMode::Group, -2.0f));
	goblins.push_back(new Goblin(this, {-21950.0f * randomDirection, 470.0f}, {-21950.0f, 470.0f}, {21950.0f, 470.0f}, RespawnMode::Group, 0.0f));
    goblinMages.push_back(new GoblinMage(this, {-22000.0f * randomDirection, 470.0f}, {-22000.0f, 470.0f}, {22000.0f, 470.0f}, RespawnMode::Group, 2.0f));

	goblins.push_back(new Goblin(this, {-4200, 470.0f}, 900, -2.0f));
    goblins.push_back(new Goblin(this, { 4300, 470.0f}, 850, -2.0f));
	goblinMages.push_back(new GoblinMage(this, {-4300, 470.0f}, 750, 2.0f));
    goblinMages.push_back(new GoblinMage(this, { 4400, 470.0f}, 700, 2.0f));

	goblins.push_back(new Goblin(this, {-8200, 470.0f}, 900, -1.0f));
    goblins.push_back(new Goblin(this, { 8200, 470.0f}, 900, -1.0f));

    goblins.push_back(new Goblin(this, {-12200, 470.0f}, 820, -2.0f));
    goblins.push_back(new Goblin(this, { 12250, 470.0f}, 820, -2.0f));
	goblins.push_back(new Goblin(this, {-12600, 470.0f}, 850,  2.0f));
    goblins.push_back(new Goblin(this, { 12700, 470.0f}, 850,  2.0f));
    goblinMages.push_back(new GoblinMage(this, {-12750, 470.0f}, 840, 0.0f));
    goblinMages.push_back(new GoblinMage(this, { 12750, 470.0f}, 845, 0.0f));

    goblins.push_back(new Goblin(this, {-16000, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 16500, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-16100, 470.0f}, 550,  2.0f));
    goblins.push_back(new Goblin(this, { 16200, 470.0f}, 600,  2.0f));
    goblinMages.push_back(new GoblinMage(this, {-16300, 470.0f}, 550, 0.0f));
    goblinMages.push_back(new GoblinMage(this, { 16400, 470.0f}, 600, 0.0f));

	goblins.push_back(new Goblin(this, {-20000, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, { 20500, 470.0f}, 500, -2.0f));
    goblins.push_back(new Goblin(this, {-20100, 470.0f}, 550,  2.0f));
    goblins.push_back(new Goblin(this, { 20200, 470.0f}, 600,  2.0f));
    goblinMages.push_back(new GoblinMage(this, {-20300, 470.0f}, 550, -1.0f));
    goblinMages.push_back(new GoblinMage(this, { 20400, 470.0f}, 600, -1.0f));
    goblinMages.push_back(new GoblinMage(this, {-20100, 470.0f}, 570, 1.0f));
    goblinMages.push_back(new GoblinMage(this, { 20100, 470.0f}, 570, 1.0f));
};

void C_Engine::generateCampsiteLevel() {
	leftEdgeOfTheMap  = -4500;
	rightEdgeOfTheMap =  4500;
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