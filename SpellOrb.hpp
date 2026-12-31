#pragma once
#include <math.h>
#include "SFML/Graphics.hpp"
#include "I_Unit.hpp"
#include "BuffType.hpp"
#include "Force.hpp"
#include "SpellOrbType.hpp"

struct SpellOrb {

	Force force;
	SpellOrbType type;
	sf::Vector2f position;
	sf::Vector2f movement;
	I_Attackable* target;
	bool spent{false};
	float timeAlive{0.0f};
	float timeToLive;
	int strength{1};
	bool mayOnlyHitTarget{false};
	BuffType buffType{BuffType::NONE};
	float buffTime{0.0f};

	SpellOrb(const Force&, const SpellOrbType&, const sf::Vector2f&, const sf::Vector2f&, const float&);
	SpellOrb(const Force&, const SpellOrbType&, const sf::Vector2f&, const sf::Vector2f&, const float&, const int&);
	SpellOrb(const Force&, const SpellOrbType&, const sf::Vector2f&, const sf::Vector2f&, const float&, const int&, const BuffType&, const float&);
	SpellOrb(const Force&, const SpellOrbType&, const sf::Vector2f&, const sf::Vector2f&, const float&, const int&, I_Attackable*, const bool&);

	void update(const float&);
	void moveAlongMovementVector(const float&);
	void accelerateTowardsGround(const float&);
	void accelerateTowardsTarget(const float&);
};