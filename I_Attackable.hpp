#pragma once
#include "SFML/Graphics.hpp"
#include "I_Engine.hpp"
#include "AttackableType.hpp"
#include "BuffType.hpp"

struct I_Engine;

struct I_Attackable {
	I_Engine* engine;
	AttackableType attackableType;
	sf::Vector2f position;
	int attackRange;
	int hp;
	int maxHp;
	bool webbed{false};
	float groupIndex{0.0f};
	std::map<BuffType, float> buffs;

	I_Attackable();

	virtual void getHurt(const int&, const sf::Vector2f&) = 0;
	virtual void getWebbed();
	virtual void getBuffed(const BuffType&, const float&);
	virtual void countDownBuffs(const float&);
};