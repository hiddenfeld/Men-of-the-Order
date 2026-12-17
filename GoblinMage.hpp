#pragma once
#include "I_Engine.hpp"
#include "Goblin.hpp"
#include "SpellOrb.hpp"
#include "VectorMathUtility.cpp"

struct Brother;

struct GoblinMage : public Goblin {
	GoblinMage(I_Engine*, const sf::Vector2f&, const float&, const float&);
	GoblinMage(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const float&);
	GoblinMage(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const RespawnMode&, const float&);

	void update(const float&, const float&, const bool&, const bool&);
	void checkAggro(const float&, const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkKite(const float&, const float&, const bool&);
	void checkWeaponSwing(const float&);
};