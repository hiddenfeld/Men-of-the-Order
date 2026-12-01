#pragma once
#include <vector>
#include "SFML/Graphics.hpp"
#include "Button.hpp"
#include "MenuAlignmentType.hpp"

struct Menu {
	bool open{false};
	MenuAlignmentType alignmentType{MenuAlignmentType::Central};
	sf::RectangleShape rectangle;
	sf::Text headline;
	std::vector<Button*> buttons;
	std::vector<std::string> lines;
	std::vector<std::pair<std::string, std::string>> table;
	sf::Text linesTempText;
	std::vector<Menu> subMenus;

	void draw(sf::RenderWindow*, Button*);
	void realignAccordingToView(const sf::View&);
	void realignAccordingToViewCenter(const sf::View&);
	void realignAccordingToViewTop(const sf::View&);
};