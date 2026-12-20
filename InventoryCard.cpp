#include "InventoryCard.hpp"

InventoryCard::InventoryCard(sf::Sprite* _sprite)
	:	sprite(_sprite)
{
	rectangle.setFillColor(Atlas::inventoryCardRectangleFillColor);
	rectangle.setOutlineColor(Atlas::inventoryCardRectangleOutlineColor);
	rectangle.setOutlineThickness(5);
	rectangle.setSize({220.0f, 300.0f});
};

InventoryCard::InventoryCard(
	sf::Sprite* _sprite,
	const ButtonFunction& _buttonFunction)
	:	sprite(_sprite),
	buttonFunction(_buttonFunction)
{
	rectangle.setFillColor(Atlas::inventoryCardRectangleFillColor);
	rectangle.setOutlineColor(Atlas::inventoryCardRectangleOutlineColor);
	rectangle.setOutlineThickness(5);
	rectangle.setSize({220.0f, 300.0f});
};

void InventoryCard::draw(sf::RenderWindow* _window, sf::Text* _linesText, I_Menu* _menu) {
	if (   spriteName != SpriteName::NONE
		|| rectangleRenderMode == RectangleRenderMode::Always)
	{
		_window->draw(rectangle);
	}
	if (spriteName != SpriteName::NONE) {
		sprite = new sf::Sprite(Atlas::textures.at(spriteName));
		sprite->setTextureRect(Atlas::spriteBounds.at(spriteName));
		sprite->setOrigin({sprite->getTextureRect().size.x / 2.0f, sprite->getTextureRect().size.y / 2.0f});
		sprite->setPosition({rectangle.getPosition().x + rectangle.getSize().x / 2.0f,
							 rectangle.getPosition().y + rectangle.getSize().y / 2.0f});
		float factorNeededToAchive90PercentWidth {rectangle.getSize().x * 0.9f / (float)sprite->getTextureRect().size.x};
		float factorNeededToAchive90PercentHeight{rectangle.getSize().y * 0.9f / (float)sprite->getTextureRect().size.y};
		// I want the sprite to be shrunk or stretched so it fills the card by 90% in the width and in the height
		// since it can in most cases only achive one of these, the other one should be lower, not higher
		// so 90% of width, 95% of height is failure
		// while 70% of width, 90% of height is success
		float finalChosenFactor{factorNeededToAchive90PercentWidth < factorNeededToAchive90PercentHeight ? factorNeededToAchive90PercentWidth : factorNeededToAchive90PercentHeight};
		sprite->setScale({finalChosenFactor, finalChosenFactor});
		_window->draw(*sprite);
	}
	if (textRenderMode == TextRenderMode::UnderRectangle)
		for (unsigned int i{0}; i < lines.size(); i++) {
			_linesText->setPosition({rectangle.getPosition().x + 10.0f, rectangle.getPosition().y + 15.0f + rectangle.getSize().y + i * _menu->getLinesLineHeight()});
			_linesText->setString(lines.at(i));
			if (i < lineColors.size())
				_linesText->setFillColor(lineColors.at(i));
			_window->draw(*_linesText);
		}
	else if (   buttonFunction == ButtonFunction::UnqueueItemRecipeFromCraftingDeque
			 && auxiliaryReferenceIndex == 0
			 && craftingProcess != NULL
			 && spriteName != SpriteName::NONE)
	{
		sf::RectangleShape progressBarBackground;
		sf::RectangleShape progressBarForeground;
		progressBarBackground.setPosition({rectangle.getPosition().x - rectangle.getOutlineThickness(), rectangle.getPosition().y + rectangle.getSize().y + 15.0f});
		progressBarBackground.setSize({rectangle.getSize().x + rectangle.getOutlineThickness() * 2, 27.0f});
		progressBarBackground.setFillColor({50, 50, 50, 255});
		if (craftingProcess->hostBuilding->level > 1)_window->draw(progressBarBackground);
		progressBarForeground.setPosition({progressBarBackground.getPosition().x + 4.0f, progressBarBackground.getPosition().y + 4.0f});
		progressBarForeground.setSize({progressBarBackground.getSize().x - 8.0f, progressBarBackground.getSize().y - 8.0f});
		progressBarForeground.setSize({progressBarForeground.getSize().x * ((float)craftingProcess->overAllProgress / (float)craftingProcess->hostBuilding->level), progressBarForeground.getSize().y});
		progressBarForeground.setFillColor({100, 255, 100, 255});
		if (craftingProcess->hostBuilding->level > 1)_window->draw(progressBarForeground);
		progressBarBackground.setPosition({progressBarBackground.getPosition().x, progressBarBackground.getPosition().y + 37.0f});
		_window->draw(progressBarBackground);
		progressBarForeground.setPosition({progressBarBackground.getPosition().x + 4.0f, progressBarBackground.getPosition().y + 4.0f});
		progressBarForeground.setSize({progressBarBackground.getSize().x - 8.0f, progressBarBackground.getSize().y - 8.0f});
		progressBarForeground.setSize({progressBarForeground.getSize().x * ((float)craftingProcess->craftingStepProgress / 6.0f), progressBarForeground.getSize().y});
		progressBarForeground.setFillColor({100, 100, 255, 255});
		_window->draw(progressBarForeground);
	}
};

void InventoryCard::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, const unsigned int& _rowFactor, I_Menu* _menu) {
	rectangle.setPosition({_rectangle->getPosition().x + _menu->getLeftInventoryCardMargin() + (rectangle.getSize().x + _menu->getInventoryCardGapWidth()) * (float)(_rowFactor % 8),
						   _rectangle->getPosition().y + _menu->getTopInventoryCardMargin() + (rectangle.getSize().y + _menu->getInventoryCardGapHeight()) * (float)(_rowFactor / 8)});
};

bool InventoryCard::containsMouseAt(const sf::Vector2i& _mousePosition) {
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