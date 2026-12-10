#include "WebbingDevil.hpp"

WebbingDevil::WebbingDevil(
	I_Engine* _engine,
	const int& _spawnPosition,
	const int& _patrolPosition1,
	const int& _patrolPosition2)
	:	GoblinMage(
			_engine,
			_spawnPosition,
			_spawnPosition,
			_patrolPosition1,
			_patrolPosition2,
			200,
			false,
			11,
			11,
			OrderType::Patrol,
			90,
			900,
			NULL,
			0.8f,
			2.7f,
			2,
			95)

{
	attackableType = AttackableType::WebbingDevil;
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

void WebbingDevil::checkWeaponSwing(const float& _seconds) {
	if (attackTarget->position > position)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		for (unsigned int i{0}; i < 3; i++){
			engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												SpellOrbType::Damage,
												{(float)position, (float)engine->getWorldViewCenterY()},
												lengthenVector(normalizeVector({(float)(attackTarget->position - position), -550.0f + (60.0f * (float)randomIntFromZeroTo(10))}), 550.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												10.0f,
												attackDamage,
												attackTarget,
												false));
		}
		engine->launchSpellOrb(new SpellOrb(Force::Monsters,
											SpellOrbType::Damage,
											{(float)position, (float)engine->getWorldViewCenterY()},
											lengthenVector(normalizeVector({(float)(attackTarget->position - position), 0.0f}), 550.0f + (30.0f * (float)randomIntFromZeroTo(18))),
											10.0f,
											attackDamage));
		swingRecoveryCountdown = swingRecoverySpeed;
		activeOrder = OrderType::Kite;
	}
};