#pragma once
#include "SFML/Graphics.hpp"
#include "Atlas.hpp"
#include "ButtonAlignmentType.hpp"
#include "ButtonFunction.hpp"
#include "string.h"

struct Button {
	ButtonFunction function;
	ButtonAlignmentType alignmentType{ButtonAlignmentType::VerticalList};
	sf::RectangleShape rectangle;
	sf::Color* rectangleColor;
	sf::Color* highlightedRectangleColor;
	sf::Text text;
	sf::Color* textColor;
	sf::Color* highlightedTextColor;

	Button(const ButtonFunction&, const sf::Vector2f&, std::string, const sf::Font&);
	Button(const ButtonFunction&, const sf::Vector2f&, std::string, const sf::Font&, sf::Color*, sf::Color*, sf::Color*, sf::Color*);

	void draw(sf::RenderWindow*);
	void drawHighlighted(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&);
	bool containsMouseAt(const sf::Vector2i&);
};