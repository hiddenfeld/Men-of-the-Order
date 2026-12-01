#pragma once
#include "Menu.hpp"

void Menu::draw(sf::RenderWindow* _window, Button* _buttonUnderMouse) {
	_window->draw(rectangle);
	for (unsigned int i{0}; i < lines.size(); i++) {
		linesTempText.setPosition(rectangle.getPosition().x + leftContentMargin, rectangle.getPosition().y + 80.0f + lineSpacing * i);
		linesTempText.setString(lines.at(i));
		_window->draw(linesTempText);
	}
	for (unsigned int i{0}; i < table.size(); i++) {
		linesTempText.setPosition(rectangle.getPosition().x + leftContentMargin, rectangle.getPosition().y + 80.0f + lineSpacing * i);
		linesTempText.setString(table.at(i).first);
		_window->draw(linesTempText);
		linesTempText.setPosition(rectangle.getPosition().x + leftContentMargin + tableColumnSpacing, rectangle.getPosition().y + 80.0f + lineSpacing * i);
		linesTempText.setString(table.at(i).second);
		_window->draw(linesTempText);
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i) != NULL) {
			if (!buttons.at(i)->enabled)
				buttons.at(i)->drawDisabled(_window);	
			else if (buttons.at(i) == _buttonUnderMouse)
				buttons.at(i)->drawHighlighted(_window);
			else
				buttons.at(i)->draw(_window);
		}
	}
	_window->draw(headline);
};

void Menu::realignAccordingToView(const sf::View& _view) {
	if (alignmentType == MenuAlignmentType::Central)
		realignAccordingToViewCenter(_view);
	if (alignmentType == MenuAlignmentType::Top)
		realignAccordingToViewTop(_view);
};

void Menu::realignAccordingToViewCenter(const sf::View& _view) {
    rectangle.setPosition(_view.getCenter().x - rectangle.getSize().x / 2.0f, _view.getCenter().y - rectangle.getSize().y / 2.0f);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    headline.setPosition(rectangle.getPosition().x + rectangle.getSize().x / 2.0f - headline.getString().getSize() * 7.0f, rectangle.getPosition().y + 25.0f);
	for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).realignAccordingToView(_view);
};

void Menu::realignAccordingToViewTop(const sf::View& _view) {
    rectangle.setPosition(_view.getCenter().x - rectangle.getSize().x / 2.0f, 20.0f);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    headline.setPosition(rectangle.getPosition().x + rectangle.getSize().x / 2.0f - headline.getString().getSize() * 7.0f, rectangle.getPosition().y + 25.0f);
	for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).realignAccordingToView(_view);
};

float Menu::getLeftContentMargin() {
	return leftContentMargin;
};

float Menu::getRightContentMargin() {
	return rightContentMargin;
};

float Menu::getButtonRowHeight() {
	return buttonRowHeight;
};

float Menu::getButtonColumnWidth() {
	return buttonColumnWidth;
};