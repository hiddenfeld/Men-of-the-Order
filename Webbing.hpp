#pragma once
#include "I_Attackable.hpp"
#include "SoundManager.hpp"

struct Webbing : public I_Attackable {
	I_Attackable* webbedVictim{NULL};

	Webbing(I_Engine*, I_Attackable*, const sf::Vector2f&, const int&);

	void getHurt(const int&, const sf::Vector2f&);
};