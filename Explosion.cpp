#include "Explosion.hpp"

Explosion::Explosion(
	const sf::Vector2f& _position)
	:	position(_position),
		expansionSpeed(4000.0f),
		maxRadius(150.0f)
{

};

Explosion::Explosion(
	const sf::Vector2f& _position,
	const float& _expansionSpeed,
	const float& _maxRadius)
	:	position(_position),
		expansionSpeed(_expansionSpeed),
		maxRadius(_maxRadius)
{

};

void Explosion::update(const float& _elapsedSeconds) {
	radius += expansionSpeed * _elapsedSeconds;
};