#pragma once
#include <string>
#include <vector>
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "Atlas.hpp"
#include "ButtonFunction.hpp"
#include "Building.hpp"
#include "CraftingProcess.hpp"
#include "TextRenderMode.hpp"

struct InventoryCard {
	bool enabled{true};
	sf::RectangleShape rectangle;
	BuildingType buildingType{BuildingType::None};
	ItemName itemName{ItemName::None};
	SpriteName spriteName{SpriteName::None};
	sf::Sprite* sprite;
	std::vector<std::string> lines;
	TextRenderMode textRenderMode{TextRenderMode::UnderRectangle};
	ButtonFunction buttonFunction{ButtonFunction::None};
	unsigned int auxiliaryReferenceIndex{0};
	CraftingProcess* craftingProcess{NULL};

	InventoryCard(sf::Sprite*);

	void draw(sf::RenderWindow*, sf::Text*, I_Menu*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&, I_Menu*);
	bool containsMouseAt(const sf::Vector2i&);
};