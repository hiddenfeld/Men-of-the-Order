#pragma once
#include "Button.hpp"

Button::Button(const sf::Vector2f& _position, std::string _text, const sf::Font& _font) {
	rectangle.setPosition(_position);
	rectangle.setSize({300.0f, 80.0f});
	rectangle.setFillColor({ 50, 50, 50, 255});
	text.setString(_text);
	text.setPosition(_position.x + 15.0f, _position.y + 15.0f);
	text.setFillColor({ 200, 200, 255, 255});
	text.setFont(_font);
	text.setCharacterSize(28);
};

void Button::draw(sf::RenderWindow* _window) {
	_window->draw(rectangle);
	_window->draw(text);
};

void Button::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, const unsigned int& _rowFactor) {
	rectangle.setPosition({_rectangle->getPosition().x + 50.0f, _rectangle->getPosition().y +  90.0f + 120.0f * (float)_rowFactor});
    text     .setPosition({_rectangle->getPosition().x + 75.0f, _rectangle->getPosition().y + 115.0f + 120.0f * (float)_rowFactor});
};