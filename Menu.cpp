#pragma once
#include "Menu.hpp"

Menu::Menu(const sf::Font& _font)
	:	headline(_font),
		linesTempText(_font) {

};

void Menu::draw(sf::RenderWindow* _window, Button* _buttonUnderMouse, ArrowHead* _arrowHeadUnderMouse) {
	bool openSubMenuFound{false};
	for (unsigned int i{0}; i < subMenus.size(); i++) {
		if (subMenus.at(i).open) {
			subMenus.at(i).draw(_window, _buttonUnderMouse, _arrowHeadUnderMouse);
			openSubMenuFound = true;
		}
	}
	if (!openSubMenuFound)
		drawSelf(_window, _buttonUnderMouse, _arrowHeadUnderMouse);
};

void Menu::drawSelf(sf::RenderWindow* _window, Button* _buttonUnderMouse, ArrowHead* _arrowHeadUnderMouse) {
	_window->draw(rectangle);
	for (unsigned int i{0}; i < inventoryCards.size(); i++) {
		inventoryCards.at(i)->draw(_window, &linesTempText, this);
	}
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i) != NULL) {
			if (!arrowHeads.at(i)->enabled)
				arrowHeads.at(i)->drawDisabled(_window);	
			else if (arrowHeads.at(i) == _arrowHeadUnderMouse)
				arrowHeads.at(i)->drawHighlighted(_window);
			else
				arrowHeads.at(i)->draw(_window);
		}
	}
	for (unsigned int i{0}; i < lines.size(); i++) {
		linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin,
								   rectangle.getPosition().y + topContentMargin + linesLineHeight * i});
		linesTempText.setString(lines.at(i));
		_window->draw(linesTempText);
	}
	for (unsigned int i{0}; i < table.size(); i++) {
		linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin + leftTableMargin,
								   rectangle.getPosition().y + topContentMargin + topTableMargin + tableLineHeight * i});
		linesTempText.setString(table.at(i).first);
		_window->draw(linesTempText);
		linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin + leftTableMargin + tableColumnWidth,
								   rectangle.getPosition().y + topContentMargin + topTableMargin + tableLineHeight * i});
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
	for (unsigned int i{0}; i < checkboxes.size(); i++) {
		if (checkboxes.at(i) != NULL) {
			checkboxes.at(i)->draw(_window);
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
	rectangle.setPosition({_view.getCenter().x - rectangle.getSize().x / 2.0f,
						   _view.getCenter().y - rectangle.getSize().y / 2.0f});
    for (unsigned int i{0}; i < inventoryCards.size(); i++)
        inventoryCards.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    for (unsigned int i{0}; i < arrowHeads.size(); i++)
        arrowHeads.at(i)->realignAccordingToMenuRectangle(&rectangle, this);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    for (unsigned int i{0}; i < checkboxes.size(); i++)
        checkboxes.at(i)->realignAccordingToMenuRectangle(&rectangle, this);
	headline.setPosition({rectangle.getPosition().x + rectangle.getSize().x / 2.0f - headline.getLocalBounds().position.x - headline.getLocalBounds().size.x / 2.0f, rectangle.getPosition().y + 25.0f});
	for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).realignAccordingToView(_view);
};

void Menu::realignAccordingToViewTop(const sf::View& _view) {
	rectangle.setPosition({_view.getCenter().x - rectangle.getSize().x / 2.0f, 20.0f});
    for (unsigned int i{0}; i < inventoryCards.size(); i++)
        inventoryCards.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    for (unsigned int i{0}; i < arrowHeads.size(); i++)
        arrowHeads.at(i)->realignAccordingToMenuRectangle(&rectangle, this);
    for (unsigned int i{0}; i < buttons.size(); i++)
        buttons.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    for (unsigned int i{0}; i < checkboxes.size(); i++)
        checkboxes.at(i)->realignAccordingToMenuRectangle(&rectangle, this);
	headline.setPosition({rectangle.getPosition().x + rectangle.getSize().x / 2.0f - headline.getLocalBounds().position.x - headline.getLocalBounds().size.x / 2.0f, rectangle.getPosition().y + 25.0f});
    for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).realignAccordingToView(_view);
};

void Menu::close() {
	open = false;
	for (unsigned int i{0}; i < subMenus.size(); i++)
		subMenus.at(i).close();
};

float Menu::getLinesLineHeight() {
	return linesLineHeight;
};

float Menu::getTableLineHeight() {
	return tableLineHeight;
};

float Menu::getTopContentMargin() {
	return topContentMargin;
};

float Menu::getTopButtonMargin() {
	return topButtonMargin;
};

float Menu::getTopInventoryCardMargin() {
	return topInventoryCardMargin;
};

float Menu::getTopCheckboxMargin() {
	return topCheckboxMargin;
};

float Menu::getLeftButtonMargin() {
	return leftButtonMargin;
};

float Menu::getLeftInventoryCardMargin() {
	return leftInventoryCardMargin;
};

float Menu::getLeftContentMargin() {
	return leftContentMargin;
};

float Menu::getLeftTableMargin() {
	return leftTableMargin;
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

float Menu::getInventoryCardGapWidth() {
	return inventoryCardGapWidth;
};

float Menu::getInventoryCardGapHeight() {
	return inventoryCardGapHeight;
};

float Menu::getCheckboxRowHeight() {
	return checkboxRowHeight;
};

I_Menu* Menu::getOpenMenu() {
    if (open) {
        for (unsigned int i{0}; i < subMenus.size(); i++) {
			I_Menu* openSubMenu{subMenus.at(i).getOpenMenu()};
            if (openSubMenu != NULL)
                return openSubMenu;
		}
        return this;
    }
	return NULL;
};

void Menu::scrollLeft() {
	if (scrollFrom > 0) {
		if (scrollUntil == scrollLimit)
			enableRightScrollers();
		scrollFrom--;
		scrollUntil--;
		if (scrollFrom == 0)
			disableLeftScrollers();
	}	
};

void Menu::scrollUp() {
	if (scrollFrom > 0) {
		if (scrollUntil >= scrollLimit)
			enableDownScrollers();
		scrollFrom -= 8;
		scrollUntil -= 8;
		if (scrollFrom == 0)
			disableUpScrollers();
	}	
};

void Menu::scrollRight() {
	if (scrollUntil < scrollLimit) {
		if (scrollFrom == 0)
			enableLeftScrollers();
		scrollFrom++;
		scrollUntil++;
		if (scrollUntil == scrollLimit)
			disableRightScrollers();
	}
};

void Menu::scrollDown() {
	if (scrollUntil < scrollLimit) {
		if (scrollFrom == 0)
			enableUpScrollers();
		scrollFrom += 8;
		scrollUntil += 8;
		if (scrollUntil >= scrollLimit)
			disableDownScrollers();
	}
};

bool Menu::containsMouseAt(const sf::Vector2i& _mousePosition) {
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

void Menu::recursiveClose(const RecursiveMenuCloseMode& _mode) {
	open = false;
	switch (_mode) {
		case RecursiveMenuCloseMode::NONE:
			break;
		case RecursiveMenuCloseMode::ParentMenu:
			if (parentMenu != NULL)
				parentMenu->recursiveClose(RecursiveMenuCloseMode::ParentMenu);
			break;
		case RecursiveMenuCloseMode::SubMenues:
			for (unsigned int i{0}; i < subMenus.size(); i++)
				subMenus.at(i).recursiveClose(RecursiveMenuCloseMode::SubMenues);
			break;
		case RecursiveMenuCloseMode::BothSubAndParentMenues:
			if (parentMenu != NULL)
				parentMenu->recursiveClose(RecursiveMenuCloseMode::ParentMenu);
			for (unsigned int i{0}; i < subMenus.size(); i++)
				subMenus.at(i).recursiveClose(RecursiveMenuCloseMode::SubMenues);
			break;
		default:
			std::cout << "ERROR in Menu.cpp->Menu::recursiveClose on line #" << __LINE__ << ". Unknown RecursiveMenuCloseMode." << std::endl;
			break;
	}
};

void Menu::disableLeftScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollLeft)
			arrowHeads.at(i)->enabled = false;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollLeft)
			buttons.at(i)->enabled = false;
	}
};

void Menu::disableUpScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollUp)
			arrowHeads.at(i)->enabled = false;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollUp)
			buttons.at(i)->enabled = false;
	}
};

void Menu::disableRightScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollRight)
			arrowHeads.at(i)->enabled = false;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollRight)
			buttons.at(i)->enabled = false;
	}
};

void Menu::disableDownScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollDown)
			arrowHeads.at(i)->enabled = false;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollDown)
			buttons.at(i)->enabled = false;
	}
};

void Menu::enableLeftScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollLeft)
			arrowHeads.at(i)->enabled = true;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollLeft)
			buttons.at(i)->enabled = true;
	}
};

void Menu::enableUpScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollUp)
			arrowHeads.at(i)->enabled = true;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollUp)
			buttons.at(i)->enabled = true;
	}
};

void Menu::enableRightScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollRight)
			arrowHeads.at(i)->enabled = true;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollRight)
			buttons.at(i)->enabled = true;
	}
};

void Menu::enableDownScrollers() {
	for (unsigned int i{0}; i < arrowHeads.size(); i++) {
		if (arrowHeads.at(i)->function == ButtonFunction::ScrollDown)
			arrowHeads.at(i)->enabled = true;
	}
	for (unsigned int i{0}; i < buttons.size(); i++) {
		if (buttons.at(i)->function == ButtonFunction::ScrollDown)
			buttons.at(i)->enabled = true;
	}
};