#include "ResourceIcon.hpp"

ResourceIcon::ResourceIcon(
	const ResourceType& _resourceType,
	const sf::Vector2f& _position,
	const float& _width,
	const float& _height,
	sf::Sprite* _sprite)
	:	resourceType(_resourceType),
		position(_position),
		width(_width),
		height(_height),
		sprite(_sprite)
{
	setPosition(position);
};

bool ResourceIcon::containsMouseAt(const sf::Vector2i& _mousePosition) {
	if (_mousePosition.x < position.x)
		return false;
	if (_mousePosition.x > position.x + width)
		return false;
	if (_mousePosition.y < position.y)
		return false;
	if (_mousePosition.y > position.y + height)
		return false;
	return true;
};

void ResourceIcon::draw(sf::RenderWindow* _window) {
	_window->draw(*sprite);
};

void ResourceIcon::setPosition(const sf::Vector2f _newPosition) {
	position.x = _newPosition.x;
	position.y = _newPosition.y;
	sprite->setPosition(position);
};