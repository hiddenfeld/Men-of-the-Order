#pragma once
#include <iostream>
#include "I_Engine.hpp"
#include "I_Unit.hpp"
#include "OrderType.hpp"
#include "RespawnMode.hpp"
#include "SoundManager.hpp"
#include "Webbing.hpp"

struct Brother;

struct WebbingDevil : public I_Unit {
	sf::Vector2f spawnPosition;
	sf::Vector2f patrolPosition1;
	sf::Vector2f patrolPosition2;
	bool patrolingToPoint1;
	float deadTimer{0.0f};
	RespawnMode respawnMode{RespawnMode::None};
	I_Attackable* webbingTarget;

	WebbingDevil(I_Engine*, I_Attackable*, const sf::Vector2f&, const int&);
	WebbingDevil(I_Engine*, I_Attackable*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const bool&);
	WebbingDevil(I_Engine*, I_Attackable*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const RespawnMode&);
	WebbingDevil(I_Engine*, I_Attackable*, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const sf::Vector2f&, const int&, const bool&, const int&, const int&, const OrderType&, const int&, const int&, I_Unit*, const float&, const float&, const int&, const int&);

	void update(const float&, const float&, const bool&, const bool&);
	void countDownCountdowns(const float&);
	void move(const float&, const float&, const bool&, I_Attackable*);
	void checkAggro(const float&, const bool&);
	void checkAggroForUnit(I_Unit*);
	void checkCharge(const float&, const float&, const bool&);
	void checkWeaponSwing(const float&, const bool&);
	void getHurt(const int&, const sf::Vector2f&);
	void getHealed(const int&);
};