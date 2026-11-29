#pragma once
#include "Menu.hpp"

void Menu::draw(sf::RenderWindow* _window, Button* _buttonUnderMouse) {
	_window->draw(rectangle);
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i) == _buttonUnderMouse)
			buttons.at(i)->drawHighlighted(_window);
		else
			buttons.at(i)->draw(_window);
	}
	_window->draw(headline);
};

void Menu::realignAccordingToGuiViewCenter(const sf::Vector2f& _guiViewCenter) {
    rectangle.setPosition(_guiViewCenter.x - 200.0f, _guiViewCenter.y - 300.0f);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i);
    headline.setPosition(_guiViewCenter.x -  48.0f, _guiViewCenter.y - 277.0f);
};