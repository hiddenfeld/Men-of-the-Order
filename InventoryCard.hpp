#pragma once
#include <string>
#include <vector>
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "Atlas.hpp"

struct InventoryCard {
	sf::RectangleShape rectangle;
	SpriteName spriteName{SpriteName::None};
	sf::Sprite* sprite;
	std::vector<std::string> lines;

	InventoryCard(sf::Sprite*);

	void draw(sf::RenderWindow*, sf::Text*, I_Menu*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&, I_Menu*);
};