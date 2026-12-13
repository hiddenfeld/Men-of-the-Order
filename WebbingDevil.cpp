#include "WebbingDevil.hpp"

WebbingDevil::WebbingDevil(
	I_Engine* _engine,
	I_Attackable* _webbingTarget,
	const sf::Vector2f& _spawnPosition,
	const int& _patrolRange)
	:	I_Unit(
			_engine,
			_spawnPosition,
			500,
			false,
			11,
			11,
			OrderType::Spawn,
			130,
			1000,
			NULL,
			0.8f,
			2.2f,
			4,
			95),
		spawnPosition(_spawnPosition),
		webbingTarget(_webbingTarget)
{
	attackableType = AttackableType::WebbingDevil;
	patrolPosition1 = {_spawnPosition.x - (float)_patrolRange, _spawnPosition.y};
	patrolPosition2 = {_spawnPosition.x + (float)_patrolRange, _spawnPosition.y};
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
	spawnSpeed = 2.5f;
	spawnCountdown = spawnSpeed;
};

WebbingDevil::WebbingDevil(
	I_Engine* _engine,
	I_Attackable* _webbingTarget,
	const sf::Vector2f& _spawnPosition,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2,
	const bool& _facingRight)
	:	I_Unit(
			_engine,
			_spawnPosition,
			500,
			false,
			11,
			11,
			OrderType::Spawn,
			130,
			1000,
			NULL,
			0.8f,
			2.2f,
			4,
			95),
		spawnPosition(_spawnPosition),
		patrolPosition1(_patrolPosition1),
		patrolPosition2(_patrolPosition2),
		webbingTarget(_webbingTarget)
{
	attackableType = AttackableType::WebbingDevil;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
	spawnSpeed = 2.5f;
	spawnCountdown = spawnSpeed;
	facingRight = _facingRight;
};

WebbingDevil::WebbingDevil(
	I_Engine* _engine,
	I_Attackable* _webbingTarget,
	const sf::Vector2f& _spawnPosition,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2,
	const RespawnMode& _respawnMode)
	:	I_Unit(
			_engine,
			_spawnPosition,
			500,
			false,
			11,
			11,
			OrderType::Spawn,
			130,
			1000,
			NULL,
			0.8f,
			2.2f,
			4,
			95),
		spawnPosition(_spawnPosition),
		patrolPosition1(_patrolPosition1),
		patrolPosition2(_patrolPosition2),
		respawnMode(_respawnMode),
		webbingTarget(_webbingTarget)
{
	attackableType = AttackableType::WebbingDevil;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
	spawnSpeed = 2.5f;
	spawnCountdown = spawnSpeed;
};

WebbingDevil::WebbingDevil(
	I_Engine* _engine,
	I_Attackable* _webbingTarget,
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
	:	I_Unit(
			_engine,
			_position,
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
			_chanceToHit),
		spawnPosition(_spawnPosition),
		patrolPosition1(_patrolPosition1),
		patrolPosition2(_patrolPosition2),
		webbingTarget(_webbingTarget)
{
	attackableType = AttackableType::WebbingDevil;
	patrolingToPoint1 = false;
	swingCountdown = 0.0f;
	swingRecoveryCountdown = 0.0f;
	spawnSpeed = 2.5f;
	spawnCountdown = spawnSpeed;
};

void WebbingDevil::update(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, const bool& _groupedRespawnTriggered) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
			case OrderType::Spawn:
				if (spawnCountdown <= 0.0f) {
					activeOrder = OrderType::Patrol;
					if (   webbingTarget != NULL
						&& webbingTarget->hp > 0
						&& !webbingTarget->webbed)
					{
						webbingTarget->getWebbed();
						engine->receiveNewWebbing(new Webbing(engine, webbingTarget, webbingTarget->position, 10));
						SoundManager::playSound({SoundOrigin::WebbingDevil, SoundReason::Webbed}, 500.0f);
						SoundManager::playSound({SoundOrigin::Brother, SoundReason::Webbed}, 500.0f);
					}
				}
				break;
			case OrderType::Patrol:
				checkAggro(_seconds, _playerFacingRight);
				if (attackTarget == NULL)
					move(_seconds, _designatedPosition, _playerFacingRight, NULL);
				break;
			case OrderType::Charge:
				checkCharge(_seconds, _designatedPosition, _playerFacingRight);
				break;
			case OrderType::SwingWeapon:
				checkWeaponSwing(_seconds, _playerFacingRight);
				break;
			default:
				std::cout << "ERROR in WebbingDevil.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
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

void WebbingDevil::countDownCountdowns(const float& _seconds) {
	countDownBy(swingRecoveryCountdown, _seconds);
	countDownBy(swingCountdown, _seconds);
	countDownBy(hammerSwingCountdown, _seconds);
	countDownBy(spawnCountdown, _seconds);
};

void WebbingDevil::checkAggro(const float&, const bool&) {
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (closestValidAttackTarget != NULL)
		checkAggroForUnit(closestValidAttackTarget);
};

void WebbingDevil::checkAggroForUnit(I_Unit* _unit) {
	if (   std::abs(position.x - _unit->position.x) < (float)aggroRange
		&& _unit->hp > 0) {
		activeOrder = OrderType::Charge;
		attackTarget = _unit;
	}
};

void WebbingDevil::checkCharge(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight) {
	if (attackTarget == NULL) {
		activeOrder = OrderType::Patrol;
		return;
	}
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (   closestValidAttackTarget != NULL
		&& closestValidAttackTarget != attackTarget)
		attackTarget = closestValidAttackTarget;
	float distanceToTarget{std::abs(position.x - attackTarget->position.x)};
	if (distanceToTarget > (float)(attackRange + attackTarget->attackRange))
		move(_seconds, _designatedPosition, _playerFacingRight, NULL);
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			// initiate melee attack
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed;
		}
	}
};

void WebbingDevil::checkWeaponSwing(const float& _seconds, const bool& _playerFacingRight) {
	if (attackTarget->position.x > position.x)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		if (Atlas::rollChanceToSucceed(chanceToHit))
			attackTarget->getHurt(attackDamage, position);
		swingRecoveryCountdown = swingRecoverySpeed;
		if (attackTarget->hp <= 0) {
			attackTarget = NULL;
			activeOrder = OrderType::Patrol;
			checkAggro(_seconds, _playerFacingRight);
		} else
			activeOrder = OrderType::Charge;
	}
};

void WebbingDevil::move(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, I_Attackable* _kitable) {
	float distanceTraveled{_seconds * (float)movementSpeed};
	// determine destination
	float designatedPosition{0.0f};
	switch (activeOrder) {
		case OrderType::Patrol:
			if (patrolingToPoint1)
				designatedPosition = patrolPosition1.x;
			else
				designatedPosition = patrolPosition2.x;
			break;
		case OrderType::Charge:
			designatedPosition = attackTarget->position.x;
			break;
		case OrderType::Kite:
			designatedPosition = _designatedPosition;
			break;
		default:
			std::cout << "ERROR in WebbingDevil.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
			break;
	}
	float distanceBetweenPositionAndDestination{std::abs(designatedPosition - position.x)};
	if (distanceBetweenPositionAndDestination <= distanceTraveled) {
		position.x = designatedPosition;
		if (activeOrder == OrderType::Patrol)
			if (patrolingToPoint1)
				patrolingToPoint1 = false;
			else
				patrolingToPoint1 = true;
	}
	else if (designatedPosition < position.x) {
		facingRight = false;
		position.x -= distanceTraveled;
	} else {
		facingRight = true;
		position.x += distanceTraveled;
	}
};

void WebbingDevil::getHurt(const int& _amount, const sf::Vector2f& _attackerPosition) {
	if (hp > 0) {
		hp -= _amount;
		if (hp < 0)
			hp = 0;
		if (hp == 0)
			activeOrder = OrderType::None;
		SoundManager::playSound({SoundOrigin::WebbingDevil, SoundReason::Hurt}, 500.0f);
	}
};

void WebbingDevil::getHealed(const int& _amount) {
	if (hp < maxHp) {
		hp += _amount;
		if (hp > maxHp)
			hp = maxHp;
	}
};