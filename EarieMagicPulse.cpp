#include "EarieMagicPulse.hpp"

EarieMagicPulse::EarieMagicPulse(
	const Force& _force, 
	const sf::Vector2f& _position)
	:	force(_force),
		position(_position),
		expansionSpeed(2000.0f),
		maxRadius(850.0f)
{

};

EarieMagicPulse::EarieMagicPulse(
	const Force& _force, 
	const sf::Vector2f& _position,
	const float& _expansionSpeed,
	const float& _maxRadius)
	:	force(_force),
		position(_position),
		expansionSpeed(_expansionSpeed),
		maxRadius(_maxRadius)
{

};

void EarieMagicPulse::update(const float& _elapsedSeconds) {
	radius += expansionSpeed * _elapsedSeconds;
};