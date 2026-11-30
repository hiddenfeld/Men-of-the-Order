#pragma once
#include "Menu.hpp"

void Menu::draw(sf::RenderWindow* _window, Button* _buttonUnderMouse) {
	_window->draw(rectangle);
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i) != NULL) {
			if (buttons.at(i) == _buttonUnderMouse)
				buttons.at(i)->drawHighlighted(_window);
			else
				buttons.at(i)->draw(_window);
		}
	}
	_window->draw(headline);
};

void Menu::realignAccordingToGuiViewCenter(const sf::Vector2f& _guiViewCenter) {
    rectangle.setPosition(_guiViewCenter.x - rectangle.getSize().x / 2.0f, _guiViewCenter.y - rectangle.getSize().y / 2.0f);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i);
    headline.setPosition(rectangle.getPosition().x + rectangle.getSize().x / 2.0f - headline.getString().getSize() * 7.0f, rectangle.getPosition().y + 25.0f);
	for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).realignAccordingToGuiViewCenter(_guiViewCenter);
};