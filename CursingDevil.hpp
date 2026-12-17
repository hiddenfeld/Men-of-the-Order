#pragma once
#include "I_Unit.hpp"
#include "RespawnMode.hpp"
#include "SoundManager.hpp"
#include "SpellOrb.hpp"
#include "VectorMathUtility.cpp"

struct CursingDevil : public I_Unit {
	sf::Vector2f spawnPosition;
	sf::Vector2f patrolPosition1;
	sf::Vector2f patrolPosition2;
	bool patrolingToPoint1{false};
	bool swervingToTheRight{false};
	float swerveFactor{1.0f};
	float deadTimer{0.0f};
	RespawnMode respawnMode{RespawnMode::None};
	float groupIndex{0.0f};

	CursingDevil(I_Engine*, const sf::Vector2f&, const float&, const float&);
	CursingDevil(I_Engine*, const sf::Vector2f&, const float&, const float&, const float&);
	CursingDevil(I_Engine*, const sf::Vector2f&, const float&, const int&, const int&, const float&, const float&);
	CursingDevil(I_Engine*, const sf::Vector2f&, const float&, const int&, const int&, const float&, const float&, const float&);
	CursingDevil(I_Engine*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const int&, const int&, const float&, const float&, const RespawnMode&, const float&);

	void update(const float&, const float&, const bool&, const bool&);
	void move(const float&, const float&, const bool&, I_Attackable*);
	void checkAggro(const float&, const float&, const bool&);
	void checkCharge(const float&, const float&, const bool&);
	void checkSwerve(const float&, const float&, const bool&);
	void checkWeaponSwing(const float&, const bool&);
	void getHurt(const int&, const sf::Vector2f&);
	void getHealed(const int&);

	void countDownCountdowns(const float&);
	void checkAggroForUnit(I_Unit*);
};