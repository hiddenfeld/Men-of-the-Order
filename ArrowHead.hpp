#pragma once
#include <iostream>
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "ArrowHeadAlignmentType.hpp"
#include "ArrowHeadVariant.hpp"
#include "Atlas.hpp"
#include "ButtonFunction.hpp"
#include "Pythagoras.cpp"

struct ArrowHead {
	bool enabled{true};
	ArrowHeadAlignmentType alignmentType;
	ArrowHeadVariant variant;
	ButtonFunction function;
	sf::Sprite* sprite;
	sf::Vector2f position;
	sf::Color* disabledColor{NULL};
	sf::Color* color{NULL};
	sf::Color* highlightedColor{NULL};

	ArrowHead(const ArrowHeadAlignmentType&, const ArrowHeadVariant&, const ButtonFunction&, const sf::Vector2f&, sf::Sprite*);

	void drawDisabled(sf::RenderWindow*);
	void draw(sf::RenderWindow*);
	void drawHighlighted(sf::RenderWindow*);
	void realignAccordingToMenuRectangle(sf::RectangleShape*, I_Menu*);
	bool containsMouseAt(const sf::Vector2i&) const;

private:
	void applyVariantToSprite();
};