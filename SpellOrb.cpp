#pragma once
#include "SpellOrb.hpp"

SpellOrb::SpellOrb(
	const Force& _force,
	const SpellOrbType& _type, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const float& _timeToLive)
	:	force(_force),
		type(_type),
		position(_position),
		movement(_movement),
		timeToLive(_timeToLive)
{
	target = NULL;
};

SpellOrb::SpellOrb(
	const Force& _force,
	const SpellOrbType& _type, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const float& _timeToLive,
	const int& _strength)
	:	force(_force),
		type(_type),
		position(_position),
		movement(_movement),
		timeToLive(_timeToLive),
		strength(_strength)
{
	target = NULL;
};

SpellOrb::SpellOrb(
	const Force& _force,
	const SpellOrbType& _type, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const float& _timeToLive,
	const int& _strength,
	const BuffType& _buffType,
	const float& _buffTime)
	:	force(_force),
		type(_type),
		position(_position),
		movement(_movement),
		timeToLive(_timeToLive),
		strength(_strength),
		buffType(_buffType),
		buffTime(_buffTime)
{
	target = NULL;
};

SpellOrb::SpellOrb(
	const Force& _force,
	const SpellOrbType& _type, 
	const sf::Vector2f& _position,
	const sf::Vector2f& _movement,
	const float& _timeToLive,
	const int& _strength,
	I_Attackable* _target,
	const bool& _mayOnlyHitTarget)
	:	force(_force),
		type(_type),
		position(_position),
		movement(_movement),
		timeToLive(_timeToLive),
		strength(_strength),
		target(_target),
		mayOnlyHitTarget(_mayOnlyHitTarget)
{

};
	
void SpellOrb::update(const float& _seconds) {
	timeAlive  += _seconds;
	timeToLive -= _seconds;
	moveAlongMovementVector(_seconds);
	if (type == SpellOrbType::GravityFireball)
		accelerateTowardsGround(_seconds);
	if (target != NULL)
		accelerateTowardsTarget(_seconds);
};

void SpellOrb::moveAlongMovementVector(const float& _seconds) {
	// move along the movement vector
	position.x += movement.x * _seconds;
	position.y += movement.y * _seconds;
};

void SpellOrb::accelerateTowardsGround(const float& _seconds) {
	movement.y += _seconds * 1100.0f;
};

void SpellOrb::accelerateTowardsTarget(const float& _seconds) {
	// accelerate towards the target,
	// accelerate more if the target is far away
	// accelerate less if the target is close
	float originX{position.x};
	float originY{position.y};
	float targetX{(float)(target->position.x)};
	float targetY{300.0f};
	float xCorrector{targetX - originX};
	float yCorrector{targetY - originY};
	float xAcceleration{(float)xCorrector * _seconds};
	float yAcceleration{(float)yCorrector * _seconds};
	movement.x += 1.5f * xAcceleration;
	movement.y += 1.45f * yAcceleration;
};