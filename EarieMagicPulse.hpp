#pragma once
#include "SFML/Graphics.hpp"
#include "Force.hpp"

struct EarieMagicPulse {
	Force force;
	sf::Vector2f position;
	float radius{10.0f};
	float expansionSpeed;
	float maxRadius;

	EarieMagicPulse(const Force&, const sf::Vector2f&);
	EarieMagicPulse(const Force&, const sf::Vector2f&, const float&, const float&);

	void update(const float&);
};