#pragma once
#include "SFML/Graphics.hpp"
#include "Button.hpp"
#include <vector>

struct Menu {
	bool open{false};
	sf::RectangleShape rectangle;
	sf::Text headline;
	std::vector<Button*> buttons;
	std::vector<std::string> lines;
	std::vector<std::pair<std::string, std::string>> table;
	sf::Text linesTempText;
	std::vector<Menu> subMenus;

	void draw(sf::RenderWindow*, Button*);
	void realignAccordingToGuiViewCenter(const sf::Vector2f&);
};