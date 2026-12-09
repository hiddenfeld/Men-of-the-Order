#include "GoblinMage.hpp"

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const int& _spawnPosition,
	const int& _patrolRange)
	:	Goblin(
			_engine,
			_spawnPosition,
			_spawnPosition,
			_spawnPosition - _patrolRange,
			_spawnPosition + _patrolRange,
			300,
			false,
			5,
			5,
			OrderType::Patrol,
			90,
			900,
			NULL,
			0.8f,
			2.7f,
			2,
			95)
{
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const int& _spawnPosition,
	const int& _patrolPosition1,
	const int& _patrolPosition2)
	:	Goblin(
			_engine,
			_spawnPosition,
			_spawnPosition,
			_patrolPosition1,
			_patrolPosition2,
			300,
			false,
			5,
			5,
			OrderType::Patrol,
			90,
			900,
			NULL,
			0.8f,
			2.7f,
			2,
			95)

{
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const int& _spawnPosition,
	const int& _patrolPosition1,
	const int& _patrolPosition2,
	const RespawnMode& _respawnMode)
	:	Goblin(
			_engine,
			_spawnPosition,
			_spawnPosition,
			_patrolPosition1,
			_patrolPosition2,
			300,
			false,
			5,
			5,
			OrderType::Patrol,
			90,
			900,
			NULL,
			0.8f,
			2.7f,
			2,
			95)
{
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
	respawnMode = _respawnMode;
};

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const int& _position,
	const int& _spawnPosition,
	const int& _patrolPosition1,
	const int& _patrolPosition2,
	const int& _movementSpeed,
	const bool& _facingRight,
	const int& _hp,
	const int& _maxHp,
	const OrderType& _activeOrder,
	const int& _attackRange,
	const int& _aggroRange,
	I_Unit* _attackTarget,
	const float& _swingSpeed,
	const float& _strikeRecoverySpeed,
	const int& _attackDamage,
	const int& _chanceToHit)
	:	Goblin(
			_engine,
			_position,
			_spawnPosition,
			_patrolPosition1,
			_patrolPosition2,
			_movementSpeed,
			_facingRight,
			_hp,
			_maxHp,
			_activeOrder,
			_attackRange,
			_aggroRange,
			_attackTarget,
			_swingSpeed,
			_strikeRecoverySpeed,
			_attackDamage,
			_chanceToHit)

{
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

void GoblinMage::update(I_Engine* _engine, const float& _seconds, const int& _designatedPosition, const bool& _playerFacingRight, const bool& _groupedRespawnTriggered) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
			case OrderType::Patrol:
				checkAggro(_engine, _seconds, _playerFacingRight);
				if (attackTarget == NULL)
					move(_engine, _seconds, _designatedPosition, _playerFacingRight, NULL);
				break;
			case OrderType::Kite:
				checkKite(_engine, _seconds, _designatedPosition, _playerFacingRight);
				break;
			case OrderType::SwingWeapon:
				checkSwing(_engine, _seconds);
				break;
			default:
				std::cout << "ERROR in GoblinMage.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
				break;
		}
	} else {
		if (respawnMode != RespawnMode::None)
			deadTimer += _seconds;
		if (   respawnMode == RespawnMode::Individual 
			&& deadTimer >= 150.0f) {
			deadTimer = 0.0f;
			hp = maxHp;
			position = spawnPosition > 0 ? _engine->getRightEdgeOfTheMap() : _engine->getLeftEdgeOfTheMap();
		} else if (   respawnMode == RespawnMode::Group
				   && _groupedRespawnTriggered)
		{
			deadTimer = 0.0f;
			hp = maxHp;
			position = spawnPosition > 0 ? _engine->getRightEdgeOfTheMap() : _engine->getLeftEdgeOfTheMap();
			activeOrder = OrderType::Patrol;
			attackTarget = NULL;
		}
	}
};

void GoblinMage::checkAggro(I_Engine* _engine, const float&, const bool&) {
	I_Unit* closestValidAttackTarget{_engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (closestValidAttackTarget != NULL)
		checkAggroForUnit(closestValidAttackTarget);
};

void GoblinMage::checkAggroForUnit(I_Unit* _unit) {
	if (   std::abs(position - _unit->position) < aggroRange
		&& _unit->hp > 0)
	{
		activeOrder = OrderType::Kite;
		attackTarget = _unit;
	}
};

void GoblinMage::checkKite(
	I_Engine* _engine,
	const float& _seconds,
	const int& _designatedPosition,
	const bool& _playerFacingRight)
{
	if (attackTarget == NULL) {
		activeOrder = OrderType::Patrol;
		return;
	}
	I_Unit* closestValidAttackTarget{_engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (   closestValidAttackTarget != NULL
		&& closestValidAttackTarget != attackTarget)
		attackTarget = closestValidAttackTarget;
	int distanceToTarget{std::abs(position - attackTarget->position)};
	if (distanceToTarget > castRange + attackTarget->attackRange)
		move(_engine, _seconds, attackTarget->position, _playerFacingRight, NULL);
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			// initiate weapon swing
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed;
		} else if (distanceToTarget < 400.0f) {
			int designatedFleeingPosition{position};
			if (position < attackTarget->position)
				designatedFleeingPosition -= 100;
			else
				designatedFleeingPosition += 100;
			move(_engine, _seconds, designatedFleeingPosition, _playerFacingRight, NULL);
		}
	}
};

void GoblinMage::checkSwing(I_Engine* _engine, const float& _seconds) {
	if (attackTarget->position > position)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		if (   (   attackTarget->position < position
			    && attackTarget->facingRight)
			|| (   attackTarget->position > position
				&& !attackTarget->facingRight))
		{
			_engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												 SpellOrbType::Damage,
												 {(float)position, (float)_engine->getWorldViewCenterY()},
												 lengthenVector(normalizeVector({(float)(attackTarget->position - position), -650.0f + (30.0f * (float)randomIntFromZeroTo(18))}), 750.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												 10.0f,
												 attackDamage,
												 attackTarget,
												 true));
		} else {
			_engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												 SpellOrbType::Damage,
												 {(float)position, (float)_engine->getWorldViewCenterY()},
												 lengthenVector(normalizeVector({(float)(attackTarget->position - position), 0.0f}), 750.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												 10.0f,
												 attackDamage));
		}
		swingRecoveryCountdown = swingRecoverySpeed;
		activeOrder = OrderType::Kite;
	}
};