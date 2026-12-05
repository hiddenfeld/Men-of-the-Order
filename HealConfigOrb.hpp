#pragma once
#include "SFML/Graphics.hpp"
#include "Atlas.hpp"
#include "CastingSpeedSetting.hpp"
#include "Pythagoras.cpp"

struct HealConfigOrb {
	sf::Vector2f position;
	CastingSpeedSetting* castingSpeedSetting{NULL};
	int* strength{NULL};

	HealConfigOrb(const sf::Vector2f&);
	HealConfigOrb(const sf::Vector2f&, CastingSpeedSetting*, int*);

	void realignAccordingToView(const sf::View&);
	bool containsMouseAt(const sf::Vector2i&);
};