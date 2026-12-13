#include "GoblinMage.hpp"

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const sf::Vector2f& _spawnPosition,
	const float& _patrolRange)
	:	Goblin(
			_engine,
			_spawnPosition,
			_spawnPosition,
			{_spawnPosition.x - _patrolRange, _spawnPosition.y},
			{_spawnPosition.x + _patrolRange, _spawnPosition.y},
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
	attackableType = AttackableType::GoblinMage;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const sf::Vector2f& _spawnPosition,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2)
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
	attackableType = AttackableType::GoblinMage;
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

GoblinMage::GoblinMage(
	I_Engine* _engine,
	const sf::Vector2f& _spawnPosition,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2,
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
	attackableType = AttackableType::GoblinMage;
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
	const sf::Vector2f& _position,
	const sf::Vector2f& _spawnPosition,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2,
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
	attackableType = AttackableType::GoblinMage;
	spawnPosition = _spawnPosition;
	patrolPosition1 = _patrolPosition1;
	patrolPosition2 = _patrolPosition2;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
};

void GoblinMage::update(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, const bool& _groupedRespawnTriggered) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
			case OrderType::Patrol:
				checkAggro(_seconds, _playerFacingRight);
				if (attackTarget == NULL)
					move(_seconds, _designatedPosition, _playerFacingRight, NULL);
				break;
			case OrderType::Kite:
				checkKite(_seconds, _designatedPosition, _playerFacingRight);
				break;
			case OrderType::SwingWeapon:
				checkWeaponSwing(_seconds);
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
			position.x = spawnPosition.x > 0.0f ? engine->getRightEdgeOfTheMap() : engine->getLeftEdgeOfTheMap();
		} else if (   respawnMode == RespawnMode::Group
				   && _groupedRespawnTriggered)
		{
			deadTimer = 0.0f;
			hp = maxHp;
			position.x = spawnPosition.x > 0.0f ? engine->getRightEdgeOfTheMap() : engine->getLeftEdgeOfTheMap();
			activeOrder = OrderType::Patrol;
			attackTarget = NULL;
		}
	}
};

void GoblinMage::checkAggro(const float&, const bool&) {
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (closestValidAttackTarget != NULL)
		checkAggroForUnit(closestValidAttackTarget);
};

void GoblinMage::checkAggroForUnit(I_Unit* _unit) {
	if (   std::abs(position.x - _unit->position.x) < aggroRange
		&& _unit->hp > 0)
	{
		activeOrder = OrderType::Kite;
		attackTarget = _unit;
	}
};

void GoblinMage::checkKite(
	const float& _seconds,
	const float& _designatedPosition,
	const bool& _playerFacingRight)
{
	if (attackTarget == NULL) {
		activeOrder = OrderType::Patrol;
		return;
	}
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (   closestValidAttackTarget != NULL
		&& closestValidAttackTarget != attackTarget)
		attackTarget = closestValidAttackTarget;
	float distanceToTarget{std::abs(position.x - attackTarget->position.x)};
	if (distanceToTarget > (float)(castRange + attackTarget->attackRange))
		move(_seconds, attackTarget->position.x, _playerFacingRight, NULL);
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			// initiate weapon swing
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed;
		} else if (distanceToTarget < 400.0f) {
			float designatedFleeingPosition{position.x};
			if (position.x < attackTarget->position.x)
				designatedFleeingPosition -= 100.0f;
			else
				designatedFleeingPosition += 100.0f;
			move(_seconds, designatedFleeingPosition, _playerFacingRight, NULL);
		}
	}
};

void GoblinMage::checkWeaponSwing(const float& _seconds) {
	if (attackTarget->position.x > position.x)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		I_Unit* attackTargetUnit{NULL};
		if (attackTarget->attackableType == AttackableType::Brother
			|| attackTarget->attackableType == AttackableType::Goblin
			|| attackTarget->attackableType == AttackableType::GoblinMage)
			attackTargetUnit = static_cast<I_Unit*>(attackTarget);
		if (attackableType == AttackableType::GoblinMage) {
			if (   attackTargetUnit == NULL
				|| (   (   attackTargetUnit->position.x < position.x
						&& attackTargetUnit->facingRight)
					|| (   attackTargetUnit->position.x > position.x
						&& !attackTargetUnit->facingRight)))
			{
				engine->launchSpellOrb(new SpellOrb(Force::Monsters,
													 SpellOrbType::Damage,
													 position,
													 lengthenVector(normalizeVector({attackTarget->position.x - position.x, -650.0f + (30.0f * (float)randomIntFromZeroTo(18))}), 750.0f + (30.0f * (float)randomIntFromZeroTo(18))),
													 10.0f,
													 attackDamage,
													 attackTarget,
													 true));
			} else {
				engine->launchSpellOrb(new SpellOrb(Force::Monsters,
													 SpellOrbType::Damage,
													 position,
													 lengthenVector(normalizeVector({attackTarget->position.x - position.x, 0.0f}), 750.0f + (30.0f * (float)randomIntFromZeroTo(18))),
													 10.0f,
													 attackDamage));
			}
		} else {
			engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												SpellOrbType::Damage,
												position,
												lengthenVector(normalizeVector({attackTarget->position.x - position.x, -550.0f + (60.0f * (float)randomIntFromZeroTo(10))}), 550.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												10.0f,
												attackDamage,
												attackTarget,
												false));
			engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												SpellOrbType::Damage,
												position,
												lengthenVector(normalizeVector({attackTarget->position.x - position.x, 0.0f}), 550.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												10.0f,
												attackDamage));
		}
		swingRecoveryCountdown = swingRecoverySpeed;
		activeOrder = OrderType::Kite;
	}
};