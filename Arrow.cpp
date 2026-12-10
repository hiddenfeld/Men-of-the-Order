#pragma once
#include "Arrow.hpp"

Arrow::Arrow(
	I_Unit* _shooter, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement)
	:	shooter(_shooter),
		position(_position),
		movement(_movement)
{
	target = NULL;
};

Arrow::Arrow(
	I_Unit* _shooter, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const int& _strength)
	:	shooter(_shooter),
		position(_position),
		movement(_movement),
		strength(_strength)
{
	target = NULL;
};

Arrow::Arrow(
	I_Unit* _shooter, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const int& _strength,
	I_Attackable* _target,
	const bool& _mayOnlyHitTarget)
	:	shooter(_shooter),
		position(_position),
		movement(_movement),
		strength(_strength),
		target(_target),
		mayOnlyHitTarget(_mayOnlyHitTarget)
{

};
	
void Arrow::update(const float& _seconds) {
	if (timeToLive > 0.0f) {
		timeToLive -= _seconds;
		if (timeToLive < 0.0f)
			timeToLive = 0.0f;
	}
	moveAlongMovementVector(_seconds);
};

void Arrow::moveAlongMovementVector(const float& _seconds) {
	// move along the movement vector
	position.x += movement.x * _seconds;
	position.y += movement.y * _seconds;
};