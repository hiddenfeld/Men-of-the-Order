#pragma once
#include "SFML/Graphics.hpp"

struct Explosion {
	sf::Vector2f position;
	float radius{10.0f};
	float expansionSpeed;
	float maxRadius;

	Explosion(const sf::Vector2f&);
	Explosion(const sf::Vector2f&, const float&, const float&);

	void update(const float&);
};