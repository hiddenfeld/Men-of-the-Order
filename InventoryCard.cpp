#include "InventoryCard.hpp"

InventoryCard::InventoryCard(sf::Sprite* _sprite)
	:	sprite(_sprite)
{
	rectangle.setFillColor(Atlas::inventoryCardRectangleFillColor);
	rectangle.setOutlineColor(Atlas::inventoryCardRectangleOutlineColor);
	rectangle.setOutlineThickness(5);
	rectangle.setSize({220.0f, 300.0f});
};

void InventoryCard::draw(sf::RenderWindow* _window, sf::Text* _linesText, I_Menu* _menu) {
	if (spriteName != SpriteName::None) {
		_window->draw(rectangle);
		sprite->setTexture(Atlas::textures.at(spriteName));
		sprite->setTextureRect(Atlas::spriteBounds.at(spriteName));
		sprite->setOrigin(sprite->getTextureRect().width / 2.0f, sprite->getTextureRect().height / 2.0f);
		sprite->setPosition(rectangle.getPosition().x + rectangle.getSize().x / 2.0f,
							rectangle.getPosition().y + rectangle.getSize().y / 2.0f);
		float factorNeededToAchive90PercentWidth{rectangle.getSize().x * 0.9f / (float)sprite->getTextureRect().width};
		float factorNeededToAchive90PercentHeight{rectangle.getSize().y * 0.9f / (float)sprite->getTextureRect().height};
		// I want the sprite to be shrunk or stretched so it fills the card by 90% in the width and in the height
		// since it can in most cases only achive one of these, the other one should be lower, not higher
		// so 90% of width, 95% of height is failure
		// while 70% of width, 90% of height is success
		float finalChosenFactor{factorNeededToAchive90PercentWidth < factorNeededToAchive90PercentHeight ? factorNeededToAchive90PercentWidth : factorNeededToAchive90PercentHeight};
		sprite->setScale(finalChosenFactor, finalChosenFactor);
		_window->draw(*sprite);
	}
	if (textRenderMode == TextRenderMode::UnderRectangle)
		for (unsigned int i{0}; i < lines.size(); i++) {
			_linesText->setPosition(rectangle.getPosition().x + 10.0f,
									rectangle.getPosition().y + 15.0f + rectangle.getSize().y + i * _menu->getLineHeight());
			_linesText->setString(lines.at(i));
			_window->draw(*_linesText);
		}
};

void InventoryCard::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, const unsigned int& _rowFactor, I_Menu* _menu) {
	rectangle.setPosition({_rectangle->getPosition().x + 180.0f + (rectangle.getSize().x + _menu->getInventoryCardGapWidth()) * (float)_rowFactor, _rectangle->getPosition().y + _menu->getTopInventoryCardMargin() });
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