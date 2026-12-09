#pragma once
#include "I_Engine.hpp"
#include "Goblin.hpp"
#include "SpellOrb.hpp"
#include "VectorMathUtility.cpp"

struct Brother;

struct GoblinMage : public Goblin {
	GoblinMage(I_Engine*, const int&, const int&);
	GoblinMage(I_Engine*, const int&, const int&, const int&);
	GoblinMage(I_Engine*, const int&, const int&, const int&, const RespawnMode&);
	GoblinMage(I_Engine*, const int&, const int&, const int&, const int&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	void update(I_Engine*, const float&, const int&, const bool&, const bool&);
	void checkAggro(I_Engine*, const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkKite(I_Engine*, const float&, const int&, const bool&);
	void checkSwing(I_Engine*, const float&);
};