#pragma once
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"

struct Checkbox {
	sf::Sprite* sprite;
	sf::Vector2f position{0.0f, 0.0f};
	bool* referenceBool{NULL};

	Checkbox(sf::Sprite*);
	Checkbox(sf::Sprite*, const sf::Vector2f&, bool*);

	void draw(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&, I_Menu*);
	bool containsMouseAt(const sf::Vector2i&);
};