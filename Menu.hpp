#pragma once
#include "SFML/Graphics.hpp"
#include "Button.hpp"
#include <vector>

struct Menu {
	sf::RectangleShape rectangle;
	sf::Text headline;
	std::vector<Button*> buttons;

	void draw(sf::RenderWindow*, Button*);
	void realignAccordingToGuiViewCenter(const sf::Vector2f&);
};