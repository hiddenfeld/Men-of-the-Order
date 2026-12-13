#pragma once
#include "I_Engine.hpp"
#include "Goblin.hpp"
#include "SpellOrb.hpp"
#include "VectorMathUtility.cpp"

struct Brother;

struct GoblinMage : public Goblin {
	GoblinMage(I_Engine*, const sf::Vector2f&, const float&);
	GoblinMage(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&);
	GoblinMage(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const RespawnMode&);
	GoblinMage(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	void update(const float&, const float&, const bool&, const bool&);
	void checkAggro(const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkKite(const float&, const float&, const bool&);
	void checkWeaponSwing(const float&);
};