#include "Webbing.hpp"

Webbing::Webbing(
	I_Engine* _engine,
	I_Attackable* _webbedVictim,
	const sf::Vector2f& _position,
	const int& _maxHp)
	:	webbedVictim(_webbedVictim)
{
	attackableType = AttackableType::Webbing;
	attackRange = 150;
	engine = _engine,
	hp = _maxHp;
	maxHp = _maxHp;
	position = _position;
	groupIndex = 4.0f;
};

void Webbing::getHurt(const int& _amount, const sf::Vector2f&) {
	if (hp > 0) {
		hp -= _amount;
		if (hp < 0)
			hp = 0;
		SoundManager::playSound({SoundOrigin::Webbing, SoundReason::Hurt}, engine->getVolume(position));
		if (hp == 0) {
			if (webbedVictim != NULL) {
				webbedVictim->webbed = false;
				webbedVictim = NULL;
			}
		}
	}
};