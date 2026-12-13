#include "Checkbox.hpp"

Checkbox::Checkbox(
	sf::Sprite* _sprite,
	const sf::Vector2f& _position,
	bool* _referenceBool)
	:	sprite(_sprite),
		position(_position),
		referenceBool(_referenceBool)
{

};

void Checkbox::draw(sf::RenderWindow* _window) {
	sprite->setPosition(position);
	if (*referenceBool)
		sprite->setTextureRect({55, 0, 55, 55});
	else 
		sprite->setTextureRect({ 0, 0, 55, 55});
	_window->draw(*sprite);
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