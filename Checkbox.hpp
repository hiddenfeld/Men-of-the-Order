#pragma once
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"

struct Checkbox {
	sf::Sprite* sprite;
	sf::Vector2f position{0.0f, 0.0f};
	bool* referenceBool{NULL};
	float rowIndex;
	float columnIndex;

	Checkbox(sf::Sprite*, const float&, const float&);

	void draw(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, I_Menu*);
	bool containsMouseAt(const sf::Vector2i&);
};