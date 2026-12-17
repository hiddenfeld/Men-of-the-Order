#include "CursingDevil.hpp"

void CursingDevil::update(const float& _seconds, const float& _designatedPosition, const bool& _playerFacingRight, const bool& _groupedRespawnTriggered) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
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
				std::cout << "ERROR in Goblin.cpp on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
				break;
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

void CursingDevil::checkAggro(const float& _elapsedSeconds, const bool& _playerFacingRight) {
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
	float distanceToTarget{std::abs(position.x - attackTarget->position.x)};
	if (distanceToTarget > (float)(attackRange + attackRangeExtra + attackTarget->attackRange))
		move(_seconds, _designatedPosition, _playerFacingRight, NULL);
	else {
		if (swingRecoveryCountdown <= 0.0f) {
			activeOrder = OrderType::SwingWeapon;
			swingCountdown = swingSpeed + swingSpeedExtra;
		}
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
												lengthenVector(normalizeVector({attackTarget->position.x - position.x, attackTarget->position.y - position.y - 50.0f + (10.0f * (float)randomIntFromZeroTo(10))}), 450.0f + (30.0f * (float)randomIntFromZeroTo(18))),
												10.0f,
												attackDamage));
			swingRecoveryCountdown = swingRecoverySpeedExtra + swingRecoverySpeed + 0.15f * ((float)randomIntFromZeroTo(1) == 1 ? -1.0f : 1.0f);
			activeOrder = OrderType::Charge;
		} else {
			attackTarget = NULL;
			activeOrder = OrderType::Patrol;
			checkAggro(_seconds, _playerFacingRight);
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
	if (   std::abs(position.x - _unit->position.x) < aggroRange
		&& _unit->hp > 0)
	{
		activeOrder = OrderType::Charge;
		attackTarget = _unit;
	}
};