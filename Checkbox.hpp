#pragma once
#include "SFML/Graphics.hpp"

struct Checkbox {
	sf::Sprite* sprite;
	sf::Vector2f position;
	bool* referenceBool;

	Checkbox(sf::Sprite*, const sf::Vector2f&, bool*);

	void draw(sf::RenderWindow*);
	bool containsMouseAt(const sf::Vector2i&);
};