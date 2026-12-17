#include "CursingDevil.hpp"

CursingDevil::CursingDevil(
	I_Engine* _engine,
	const sf::Vector2f& _position,
	const float& _patrolRange,
	const float& _swerveFactor)
	:	I_Unit(
			_engine,
			_position,
			600,
			false,
			7,
			7,
			OrderType::Patrol,
			130,
			900,
			NULL,
			1.4f,
			1.6f,
			2,
			100),
		swerveFactor(_swerveFactor)
{
	attackRangeExtra = 870;
	spawnPosition = _position;
	patrolPosition1 = {spawnPosition.x - _patrolRange, spawnPosition.y};
	patrolPosition2 = {spawnPosition.x + _patrolRange, spawnPosition.y};
};

CursingDevil::CursingDevil(
	I_Engine* _engine,
	const sf::Vector2f& _position,
	const float& _patrolRange,
	const float& _swerveFactor,
	const float& _groupIndex)
	:	I_Unit(
			_engine,
			_position,
			600,
			false,
			7,
			7,
			OrderType::Patrol,
			130,
			900,
			NULL,
			1.4f,
			1.6f,
			2,
			100),
		swerveFactor(_swerveFactor),
		groupIndex(_groupIndex)
{
	attackRangeExtra = 870;
	spawnPosition = _position;
	patrolPosition1 = {spawnPosition.x - _patrolRange, spawnPosition.y};
	patrolPosition2 = {spawnPosition.x + _patrolRange, spawnPosition.y};
};

CursingDevil::CursingDevil(
	I_Engine* _engine,
	const sf::Vector2f& _position,
	const float& _patrolRange,
	const int& _maxHp,
	const int& _attackDamage,
	const float& _swingSpeed,
	const float& _swerveFactor)
	:	I_Unit(
			_engine,
			_position,
			600,
			false,
			_maxHp,
			_maxHp,
			OrderType::Patrol,
			130,
			900,
			NULL,
			_swingSpeed,
			1.6f,
			_attackDamage,
			100),
		swerveFactor(_swerveFactor)
{
	attackRangeExtra = 870;
	spawnPosition = _position;
	patrolPosition1 = {spawnPosition.x - _patrolRange, spawnPosition.y};
	patrolPosition2 = {spawnPosition.x + _patrolRange, spawnPosition.y};
};

CursingDevil::CursingDevil(
	I_Engine* _engine,
	const sf::Vector2f& _position,
	const float& _patrolRange,
	const int& _maxHp,
	const int& _attackDamage,
	const float& _swingSpeed,
	const float& _swerveFactor,
	const float& _groupIndex)
	:	I_Unit(
			_engine,
			_position,
			600,
			false,
			_maxHp,
			_maxHp,
			OrderType::Patrol,
			130,
			900,
			NULL,
			_swingSpeed,
			1.6f,
			_attackDamage,
			100),
		swerveFactor(_swerveFactor),
		groupIndex(_groupIndex)
{
	attackRangeExtra = 870;
	spawnPosition = _position;
	patrolPosition1 = {spawnPosition.x - _patrolRange, spawnPosition.y};
	patrolPosition2 = {spawnPosition.x + _patrolRange, spawnPosition.y};
};

CursingDevil::CursingDevil(
	I_Engine* _engine,
	const sf::Vector2f& _position,
	const sf::Vector2f& _patrolPosition1,
	const sf::Vector2f& _patrolPosition2,
	const int& _maxHp,
	const int& _attackDamage,
	const float& _swingSpeed,
	const float& _swerveFactor,
	const RespawnMode& _respawnMode,
	const float& _groupIndex)
	:	I_Unit(
			_engine,
			_position,
			600,
			false,
			_maxHp,
			_maxHp,
			OrderType::Patrol,
			130,
			900,
			NULL,
			_swingSpeed,
			1.6f,
			_attackDamage,
			100),
		swerveFactor(_swerveFactor),
		respawnMode(_respawnMode),
		patrolPosition1(_patrolPosition1),
		patrolPosition2(_patrolPosition2),
		groupIndex(_groupIndex)
{
	attackRangeExtra = 870;
	spawnPosition = _position;
};

void CursingDevil::update(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, const bool& _groupedRespawnTriggered) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
			case OrderType::Patrol:
				checkAggro(_seconds, NULL, _playerFacingRight);
				if (attackTarget == NULL)
					move(_seconds, _designatedPosition, _playerFacingRight, NULL);
				break;
			case OrderType::Charge:
				checkCharge(_seconds, _designatedPosition, _playerFacingRight);
				break;
			case OrderType::SwingWeapon:
				checkWeaponSwing(_seconds, _playerFacingRight);
				break;
			case OrderType::Swerve:
				checkSwerve(_seconds, _designatedPosition, _playerFacingRight);
				break;
			default:
				std::cout << "ERROR in Goblin.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
				break;
		}
	} else {
		if (position.y < 550.0f) {
			position.y += _seconds * 1000.0f;
			if (position.y > 550.0f)
				position.y = 550.0f;
		}
		if (respawnMode != RespawnMode::None)
			deadTimer += _seconds;
		if (   respawnMode == RespawnMode::Individual 
			&& deadTimer >= 150.0f) {
			deadTimer = 0.0f;
			hp = maxHp;
			position.x = spawnPosition.x > 0.0f ? engine->getRightEdgeOfTheMap() : engine->getLeftEdgeOfTheMap();
			position.y = spawnPosition.y;
		} else if (   respawnMode == RespawnMode::Group
				   && _groupedRespawnTriggered)
		{
			deadTimer = 0.0f;
			hp = maxHp;
			position.x = spawnPosition.x > 0.0f ? engine->getRightEdgeOfTheMap() : engine->getLeftEdgeOfTheMap();
			position.y = spawnPosition.y;
			activeOrder = OrderType::Patrol;
			attackTarget = NULL;
		}
	}
};

void CursingDevil::move(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, I_Attackable* _kitable) {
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
		case OrderType::Swerve:
			distanceTraveled *= swerveFactor;
		case OrderType::Kite:
			designatedPosition = (float)_designatedPosition;
			break;
		default:
			std::cout << "ERROR in CursingDevil.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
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

void CursingDevil::checkAggro(const float&, const float&, const bool&) {
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (closestValidAttackTarget != NULL)
		checkAggroForUnit(closestValidAttackTarget);
};

void CursingDevil::checkCharge(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight) {
	if (attackTarget == NULL) {
		activeOrder = OrderType::Patrol;
		return;
	}
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (   closestValidAttackTarget != NULL
		&& closestValidAttackTarget != attackTarget)
		attackTarget = closestValidAttackTarget;
	float distanceToTarget{calculateDistance(position, attackTarget->position)};
	if (distanceToTarget > (float)(attackRange + attackRangeExtra + attackTarget->attackRange))
		move(_seconds, _designatedPosition, _playerFacingRight, NULL);
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed + swingSpeedExtra;
		} else {
			activeOrder = OrderType::Swerve;
			if (attackTarget->position.x > position.x) {
				swervingToTheRight = true;
				move(_seconds, position.x + 10.0f, _playerFacingRight, NULL);
			} else {
				swervingToTheRight = false;
				move(_seconds, position.x - 10.0f, _playerFacingRight, NULL);
			}
		}
	}
};

void CursingDevil::checkSwerve(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight) {
	if (attackTarget == NULL) {
		activeOrder = OrderType::Patrol;
		return;
	}
	I_Unit* closestValidAttackTarget{engine->ascertainClosestValidAttackTargetForMonster(this)};
	if (   closestValidAttackTarget != NULL
		&& closestValidAttackTarget != attackTarget)
		attackTarget = closestValidAttackTarget;
	float distanceToTarget{calculateDistance(position, attackTarget->position)};
	if (distanceToTarget > (float)(attackRange + attackRangeExtra + attackTarget->attackRange))
		activeOrder = OrderType::Charge;
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed + swingSpeedExtra;
		} else if (swervingToTheRight)
				move(_seconds, position.x + 10.0f, _playerFacingRight, NULL);
			else
				move(_seconds, position.x - 10.0f, _playerFacingRight, NULL);
	}
};

void CursingDevil::checkWeaponSwing(const float& _seconds, const bool& _playerFacingRight) {
	if (attackTarget->position.x > position.x)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		if (   attackTarget != NULL
			&& attackTarget->hp > 0)
		{
			engine->launchSpellOrb(new SpellOrb(Force::Monsters,
												SpellOrbType::Damage,
												position,
												lengthenVector(normalizeVector({attackTarget->position.x - position.x, attackTarget->position.y - position.y - 50.0f + (10.0f * (float)randomIntFromZeroTo(10))}),
												550.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												10.0f,
												attackDamage,
												BuffType::Slow,
												5.0f));
			swingRecoveryCountdown = swingRecoverySpeedExtra + swingRecoverySpeed + 0.15f * ((float)randomIntFromZeroTo(1) == 1 ? -1.0f : 1.0f);
			activeOrder = OrderType::Swerve;
		} else {
			attackTarget = NULL;
			activeOrder = OrderType::Patrol;
			checkAggro(_seconds, NULL, _playerFacingRight);
		}
	}
};

void CursingDevil::getHurt(const int& _amount, const sf::Vector2f& _attackerPosition) {
	if (hp > 0) {
		hp -= _amount;
		if (hp < 0)
			hp = 0;
		if (hp == 0)
			activeOrder = OrderType::None;
		SoundManager::playSound({SoundOrigin::WebbingDevil, SoundReason::Hurt}, 0.0f);
	}
};

void CursingDevil::getHealed(const int& _amount) {
	hp += _amount;
	if (hp > maxHp)
		hp = maxHp;
};

void CursingDevil::countDownCountdowns(const float& _seconds) {
	countDownBy(swingRecoveryCountdown, _seconds);
	countDownBy(swingCountdown, _seconds);
};

void CursingDevil::checkAggroForUnit(I_Unit* _unit) {
	if (calculateDistance(position,_unit->position) < (float)aggroRange
		&& _unit->hp > 0)
	{
		activeOrder = OrderType::Charge;
		attackTarget = _unit;
	}
};