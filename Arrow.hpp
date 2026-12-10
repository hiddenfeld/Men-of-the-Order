#pragma once
#include <math.h>
#include "SFML/Graphics.hpp"
#include "I_Unit.hpp"
#include "Force.hpp"
#include "SpellOrbType.hpp"

struct Arrow {

	sf::Vector2f position;
	sf::Vector2f movement;
	I_Unit* shooter;
	I_Attackable* target;
	bool spent{false};
	float timeToLive{30.0f};
	int strength{1};
	bool mayOnlyHitTarget{false};

	Arrow(I_Unit*, const sf::Vector2f&, const sf::Vector2f&);
	Arrow(I_Unit*, const sf::Vector2f&, const sf::Vector2f&, const int&);
	Arrow(I_Unit*, const sf::Vector2f&, const sf::Vector2f&, const int&, I_Attackable*, const bool&);

	void update(const float&);
	void moveAlongMovementVector(const float&);
	void accelerateTowardsTarget(const float&);
};