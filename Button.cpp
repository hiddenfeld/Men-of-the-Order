#pragma once
#include "Button.hpp"

Button::Button(
	const ButtonFunction& _function,
	const sf::Vector2f& _position,
	std::string _text,
	const sf::Font& _font)
	:	function(_function)
{
	rectangle.setPosition(_position);
	rectangle.setSize({300.0f, 70.0f});
	text.setString(_text);
	text.setPosition(_position.x + 15.0f, _position.y + 10.0f);
	text.setFont(_font);
	text.setCharacterSize(28);
	disabledRectangleColor = &Atlas::disabledButtonRectangleColor;
	rectangleColor = &Atlas::buttonRectangleColor;
	highlightedRectangleColor = &Atlas::highlightedButtonRectangleColor;
	disabledTextColor = &Atlas::disabledButtonTextColor;
	textColor = &Atlas::buttonTextColor;
	highlightedTextColor = &Atlas::highlightedButtonTextColor;
};

Button::Button(
	const ButtonFunction& _function,
	const sf::Vector2f& _position,
	std::string _text,
	const sf::Font& _font,
	const float& _rowIndex,
	const float& _columnIndex)
	:	function(_function),
		rowIndex(_rowIndex),
		columnIndex(_columnIndex)
{
	rectangle.setPosition(_position);
	rectangle.setSize({300.0f, 70.0f});
	text.setString(_text);
	text.setPosition(_position.x + 15.0f, _position.y + 10.0f);
	text.setFont(_font);
	text.setCharacterSize(28);
	disabledRectangleColor = &Atlas::disabledButtonRectangleColor;
	rectangleColor = &Atlas::buttonRectangleColor;
	highlightedRectangleColor = &Atlas::highlightedButtonRectangleColor;
	disabledTextColor = &Atlas::disabledButtonTextColor;
	textColor = &Atlas::buttonTextColor;
	highlightedTextColor = &Atlas::highlightedButtonTextColor;
};

Button::Button(
	const ButtonFunction& _function,
	const sf::Vector2f& _position,
	std::string _text,
	const sf::Font& _font,
	sf::Color* _disabledButtonColor,
	sf::Color* _buttonColor,
	sf::Color* _highlightedButtonColor,
	sf::Color* _disabledTextColor,
	sf::Color* _textColor,
	sf::Color* _highlightedTextColor)
	:	function(_function),
		disabledRectangleColor(_disabledButtonColor),
		rectangleColor(_buttonColor),
		highlightedRectangleColor(_highlightedButtonColor),
		disabledTextColor(_disabledTextColor),
		textColor(_textColor),
		highlightedTextColor(_highlightedTextColor)
{
	rectangle.setPosition(_position);
	rectangle.setSize({300.0f, 80.0f});
	text.setString(_text);
	text.setPosition(_position.x + 15.0f, _position.y + 15.0f);
	text.setFont(_font);
	text.setCharacterSize(28);
};

void Button::drawDisabled(sf::RenderWindow* _window) {
	rectangle.setFillColor(*disabledRectangleColor);
	_window->draw(rectangle);
	text.setFillColor(*disabledTextColor);
	_window->draw(text);
};

void Button::draw(sf::RenderWindow* _window) {
	rectangle.setFillColor(*rectangleColor);
	_window->draw(rectangle);
	text.setFillColor(*textColor);
	_window->draw(text);
};

void Button::drawHighlighted(sf::RenderWindow* _window) {
	rectangle.setFillColor(*highlightedRectangleColor);
	_window->draw(rectangle);
	text.setFillColor(*highlightedTextColor);
	_window->draw(text);
};

void Button::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, const unsigned int& _rowFactor, I_Menu* _menu) {
	if (alignmentType == ButtonAlignmentType::VerticalListUpperLeftBound)
		rectangle.setPosition({_rectangle->getPosition().x + _menu->getLeftContentMargin(), _rectangle->getPosition().y + _menu->getTopButtonMargin() + _menu->getButtonRowHeight() * (float)_rowFactor});
	else if (alignmentType == ButtonAlignmentType::VerticalListUpperRightBound)
		rectangle.setPosition({_rectangle->getPosition().x + _rectangle->getSize().x - _menu->getRightContentMargin() - rectangle.getSize().x, _rectangle->getPosition().y +  75.0f + _menu->getButtonRowHeight() * (float)_rowFactor});
	else if (alignmentType == ButtonAlignmentType::HorizontalList)
		rectangle.setPosition({_rectangle->getPosition().x + _menu->getLeftContentMargin() + _menu->getLeftButtonMargin() + _menu->getButtonColumnWidth() * columnIndex, _rectangle->getPosition().y + _menu->getButtonRowHeight() * rowIndex + _rectangle->getSize().y - 340.0f });
	else if (alignmentType == ButtonAlignmentType::LowerLeftCorner)
		rectangle.setPosition({_rectangle->getPosition().x + _menu->getLeftContentMargin(), _rectangle->getPosition().y + _rectangle->getSize().y - _menu->getLeftContentMargin() - rectangle.getSize().y});
	text.setPosition({rectangle.getPosition().x +  leftTextMargin,
					  rectangle.getPosition().y + upperTextMargin});
};

bool Button::containsMouseAt(const sf::Vector2i& _mousePosition) {
	if (rectangle.getPosition().x > _mousePosition.x)
		return false;
	if (rectangle.getPosition().x + rectangle.getSize().x < _mousePosition.x)
		return false;
	if (rectangle.getPosition().y > _mousePosition.y)
		return false;
	if (rectangle.getPosition().y + rectangle.getSize().y < _mousePosition.y)
		return false;
	return true;
};