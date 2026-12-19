#pragma once
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "Atlas.hpp"
#include "ButtonAlignmentType.hpp"
#include "ButtonFunction.hpp"
#include "string.h"

struct Button {
	ButtonFunction function;
	ButtonAlignmentType alignmentType{ButtonAlignmentType::VerticalListUpperLeftBound};
	sf::RectangleShape rectangle;
	sf::Color* disabledRectangleColor;
	sf::Color* rectangleColor;
	sf::Color* highlightedRectangleColor;
	sf::Text text;
	sf::Color* disabledTextColor;
	sf::Color* textColor;
	sf::Color* highlightedTextColor;
	float leftTextMargin{25.0f};
	float upperTextMargin{17.0f};
	bool enabled{true};
	float rowIndex{0.0f};
	float columnIndex{0.0f};
	int functionFactor{0};

	Button(const ButtonFunction&, const sf::Vector2f&, std::string, const sf::Font&);
	Button(const ButtonFunction&, const sf::Vector2f&, std::string, const sf::Font&, const float&, const float&);
	Button(const ButtonFunction&, const sf::Vector2f&, std::string, const sf::Font&, sf::Color*, sf::Color*, sf::Color*, sf::Color*, sf::Color*, sf::Color*);

	void drawDisabled(sf::RenderWindow*);
	void draw(sf::RenderWindow*);
	void drawHighlighted(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, const unsigned int&, I_Menu* _menu);
	bool containsMouseAt(const sf::Vector2i&);
};