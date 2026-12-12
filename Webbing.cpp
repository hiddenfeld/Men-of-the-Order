#include "Webbing.hpp"

Webbing::Webbing(
	I_Engine* _engine,
	I_Attackable* _webbedVictim,
	const int& _position,
	const int& _maxHp)
	:	webbedVictim(_webbedVictim)
{
	attackableType = AttackableType::Webbing;
	attackRange = 150;
	engine = _engine,
	hp = _maxHp;
	maxHp = _maxHp;
	position = _position;
};

void Webbing::getHurt(const int& _amount, const int& _attackerPosition) {
	if (hp > 0) {
		hp -= _amount;
		if (hp < 0)
			hp = 0;
		/*
		if (hp == 0)		// TODO Add these sounds
			SoundManager::playSound({SoundOrigin::Webbing, SoundReason::Die}, 500.0f);
		else
			SoundManager::playSound({SoundOrigin::Webbing, SoundReason::Hurt}, 500.0f);
		*/
		if (hp == 0) {
			if (webbedVictim != NULL) {
				webbedVictim->webbed = false;
				webbedVictim = NULL;
			}
		}
	}
};

void Webbing::getWebbed() {
	webbed = true;
};