#pragma once
#include "I_Unit.hpp"
#include "SoundManager.hpp"
#include "SpellOrb.hpp"
#include "VectorMathUtility.cpp"

struct CursingDevil : public I_Unit {
	sf::Vector2f spawnPosition;
	sf::Vector2f patrolPosition1;
	sf::Vector2f patrolPosition2;
	bool patrolingToPoint1;

	void update(const float&, const float&, const bool&, const bool&);
	void move(const float&, const float&, const bool&, I_Attackable*);
	void checkAggro(const float&, const bool&);
	void checkCharge(const float&, const float&, const bool&);
	void checkWeaponSwing(const float&, const bool&);
	void getHurt(const int&, const sf::Vector2f&);
	void getHealed(const int&);

	void countDownCountdowns(const float&);
	void checkAggroForUnit(I_Unit*);
};