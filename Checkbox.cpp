#include "Checkbox.hpp"

Checkbox::Checkbox(
	sf::Sprite* _sprite,
	const float& _rowIndex,
	const float& _columnIndex)
	:	sprite(_sprite),
		rowIndex(_rowIndex),
		columnIndex(_columnIndex)
{

};

void Checkbox::draw(sf::RenderWindow* _window) {
	sprite->setPosition(position);
	if (*referenceBool)
		sprite->setTextureRect({{55, 0}, {55, 55}});
	else 
		sprite->setTextureRect({{ 0, 0}, {55, 55}});
	_window->draw(*sprite);
};

void Checkbox::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, I_Menu* _menu) {
	position = {_rectangle->getPosition().x + _rectangle->getSize().x - _menu->getRightContentMargin() - 55.0f - 140.0f * columnIndex, _rectangle->getPosition().y + _menu->getTopContentMargin() + _menu->getTopCheckboxMargin() + _menu->getCheckboxRowHeight() * rowIndex};
};

bool Checkbox::containsMouseAt(const sf::Vector2i& _mousePosition) {
	if (position.x > _mousePosition.x)
		return false;
	if (position.x + 55 < _mousePosition.x)
		return false;
	if (position.y > _mousePosition.y)
		return false;
	if (position.y + 55 < _mousePosition.y)
		return false;
	return true;
};