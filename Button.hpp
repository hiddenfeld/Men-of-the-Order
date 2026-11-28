#pragma once
#include "SFML/Graphics.hpp"
#include "string.h"

struct Button {
	sf::RectangleShape rectangle;
	sf::Text text;

	Button(const sf::Vector2f&, std::string, const sf::Font&);

	void draw(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&);
};