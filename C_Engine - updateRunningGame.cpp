#pragma once
#include "C_Engine.hpp"

void C_Engine::updateRunningGame(const float& _elapsedSeconds) {
	countDownCooldownsAndTimewindows(_elapsedSeconds);
	updatePlayer(_elapsedSeconds);
	updateArrows(_elapsedSeconds);
	updateEMPs(_elapsedSeconds);
	updateExplosions(_elapsedSeconds);
	updateSpellOrbs(_elapsedSeconds);
	updateMonsters(_elapsedSeconds);
	updateBrothers(_elapsedSeconds);
	updateInventory();
};

void C_Engine::countDownCooldownsAndTimewindows(const float& _seconds) {
	countDownBy(playerSpellOrbLaunchCooldown, _seconds);
	countDownBy(doubleTapAButtonTimeWindow, _seconds);
	countDownBy(doubleTapDButtonTimeWindow, _seconds);
	countDownBy(playerEMPCooldown, _seconds);
	countDownBy(spawnWebbingDevilCooldown, _seconds);
};

void C_Engine::updatePlayer(const float& _seconds) {
	if (dButtonDown)
		movePlayerToTheRight();
	else if (aButtonDown)
		movePlayerToTheLeft();
	frontBrotherPosition1 = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ?  4.0f : -4.0f);
	frontBrotherPosition2 = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ?  3.0f : -3.0f);
	frontBrotherPosition3 = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ?  2.0f : -2.0f);
	frontBrotherPosition4 = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ?  1.0f : -1.0f);
	backBrotherPosition1  = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ? -1.0f :  1.0f);
	backBrotherPosition2  = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ? -2.0f :  2.0f);
	backBrotherPosition3  = playerPosition.x + Atlas::distanceBetweenPositions * (playerFacingRight ? -3.0f :  3.0f);
    if (   leftMouseButtonDown
        && rightMouseButtonDown)
        attemptToThrowPlayerSpellOrb();
	if (spaceButtonDown)
		attemptToFirePlayerEMP();
};

void C_Engine::attemptToThrowPlayerSpellOrb() {
    if (   !leftShiftButtonDown
        && playerSpellOrbLaunchCooldown <= 0.0f)
    {
        // read settings and prepare cost check and launching
        int effectiveHealingStrength{healingStrength};
        float effectiveplayerSpellOrbLaunchSpeed{playerSpellOrbLaunchSpeed / (float)pow(2, (int)castingSpeedSetting)};
        int effectiveSpellOrbLaunchSpellBeadCost{(healingStrength - 1) + (int)castingSpeedSetting};
        int* relevantResourcePool{currentLocation == TravelLocation::Campsite ?
                                    &stockpileResources.at(ResourceType::SpellBeads) :
                                    &partyResources.at(ResourceType::SpellBeads)};
        // if the player can't afford the boosted cast, do a regular one
        if (*relevantResourcePool < effectiveSpellOrbLaunchSpellBeadCost) {
            effectiveHealingStrength = 1;
            effectiveplayerSpellOrbLaunchSpeed = playerSpellOrbLaunchSpeed;
            effectiveSpellOrbLaunchSpellBeadCost = 0;
        }
        // do the launch with the determined values
        sf::Vector2f spellOrbMovement{(float)relativeMousePosition.x - playerPosition.x,
                                      (float)relativeMousePosition.y - playerPosition.y};
        spellOrbs.push_back(new SpellOrb(Force::MenOfTheOrder,
                                         SpellOrbType::Heal,
                                         playerPosition,
                                         lengthenVector(normalizeVector(spellOrbMovement), 600.0f),
                                         5.0f,
                                         effectiveHealingStrength));
        playerSpellOrbLaunchCooldown = effectiveplayerSpellOrbLaunchSpeed;
        *relevantResourcePool -= effectiveSpellOrbLaunchSpellBeadCost;
        SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Spawn}, 3000.0f);
    }
};

void C_Engine::attemptToFirePlayerEMP() {
    if (playerEMPCooldown <= 0.0f) {
        bool pricePaid{false};
        if (   currentLocation == TravelLocation::Campsite
            && stockpileResources.at(ResourceType::SpellBeads) >= 100) {
            stockpileResources.at(ResourceType::SpellBeads) -= 100;
            pricePaid = true;
        } else if (   currentLocation != TravelLocation::Campsite
                   && partyResources.at(ResourceType::SpellBeads) >= 100) {
            partyResources.at(ResourceType::SpellBeads) -= 100;
            pricePaid = true;
        }
        if (pricePaid) {
            emps.push_back(new EarieMagicPulse(Force::MenOfTheOrder, playerPosition));
            playerEMPCooldown = playerEMPSpeed;
            SoundManager::playSound({SoundOrigin::EMP, SoundReason::Spawn}, 500.0f);
        }
    }
};

void C_Engine::updateArrows(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < arrows.size(); i++) {
		Arrow* arrow{arrows.at(i)};
        arrow->update(_elapsedSeconds);
		if (!arrow->spent) {
			I_Attackable* attackableHitByArrow{NULL};
			for (unsigned int i{0}; i < party.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, party.at(i)))
					attackableHitByArrow = party.at(i);
			for (unsigned int i{0}; i < goblins.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, goblins.at(i)))
					attackableHitByArrow = goblins.at(i);
			for (unsigned int i{0}; i < goblinMages.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, goblinMages.at(i)))
					attackableHitByArrow = goblinMages.at(i);
			for (unsigned int i{0}; i < webbingDevils.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, webbingDevils.at(i)))
					attackableHitByArrow = webbingDevils.at(i);
			for (unsigned int i{0}; i < eightLeggedDevils.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, eightLeggedDevils.at(i)))
					attackableHitByArrow = eightLeggedDevils.at(i);
			for (unsigned int i{0}; i < cursingDevils.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, cursingDevils.at(i)))
					attackableHitByArrow = cursingDevils.at(i);
			for (unsigned int i{0}; i < webbings.size() && attackableHitByArrow == NULL; i++)
				if (validateArrowHit(arrow, webbings.at(i)))
					attackableHitByArrow = webbings.at(i);
			if (attackableHitByArrow != NULL) {
				attackableHitByArrow->getHurt(arrow->strength, arrow->position);
				if (arrow->timeToLive > 0.03f)
					arrow->timeToLive = 0.03f;
				SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, getVolume(arrow->position) + 250.0f);
				arrow->spent = true;
			}
		}
		if (arrow->position.y > 600.0f) {
			SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Hurt}, getVolume(arrow->position));
			arrow->timeToLive = 0.0f;
		}
		if (arrow->timeToLive <= 0.0f) {
			delete(arrows.at(i));
			arrows.at(i) = NULL;
		}
    }
	auto it{remove_if(arrows.begin(), arrows.end(), [&](Arrow* _arrow){return _arrow == NULL;})};
    if (it != arrows.end())
        arrows.erase(it, arrows.end());
};

bool C_Engine::validateArrowHit(Arrow* _arrow, I_Attackable* _attackable) {
	if (_attackable == NULL)
		return false;
	if (_attackable-> hp == 0)
		return false;
	if (_attackable->webbed)
		return false;
	if (calculateDistance(_arrow->position, _attackable->position) >= 120.0f)
		return false;
	if (_arrow->shooter == _attackable)
		return false;
	if (   _arrow->mayOnlyHitTarget
		&& _attackable != _arrow->target)
		return false;
	if (   _arrow->shooter->attackableType == AttackableType::Brother
		&& _attackable->attackableType     == AttackableType::Brother)
	{
		if (   _arrow->movement.x > 0.0f
			&& _attackable->position.x < _arrow->position.x)
			return false;
		if (   _arrow->movement.y > 0.0f
			&& _attackable->position.y < _arrow->position.y)
			return false;
		if (   _arrow->movement.x < 0.0f
			&& _attackable->position.x > _arrow->position.x)
			return false;
		if (   _arrow->movement.y < 0.0f
			&& _attackable->position.y > _arrow->position.y)
			return false;
	}
	return true;
};

void C_Engine::updateEMPs(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < emps.size(); i++) {
		EarieMagicPulse* emp{emps.at(i)};
        emp->update(_elapsedSeconds);
		for (unsigned int i{0}; i < spellOrbs.size(); i++) {
			if (   calculateDistance(spellOrbs.at(i)->position, emp->position) < emp->radius
				&& Atlas::forcesAreEnemies(emp->force, spellOrbs.at(i)->force))
			{
				delete(spellOrbs.at(i));
				spellOrbs.at(i) = NULL;
			}
		}
		if (   emp->radius >= emp->maxRadius
			|| emp->maxRadius < 100.0f) {
			delete(emps.at(i));
			emps.at(i) = NULL;
		}
    }
	auto it{remove_if(emps.begin(), emps.end(), [&](EarieMagicPulse* _emp){return _emp == NULL;})};
    if (it != emps.end())
        emps.erase(it, emps.end());
	auto itSO{remove_if(spellOrbs.begin(), spellOrbs.end(), [&](SpellOrb* _orb){return _orb == NULL;})};
    if (itSO != spellOrbs.end())
        spellOrbs.erase(itSO, spellOrbs.end());
};

void C_Engine::updateExplosions(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < explosions.size(); i++) {
		Explosion* explosion{explosions.at(i)};
        explosion->update(_elapsedSeconds);
		if (explosion->radius >= explosion->maxRadius) {
			delete(explosions.at(i));
			explosions.at(i) = NULL;
		}
    }
	auto it{remove_if(explosions.begin(), explosions.end(), [&](Explosion* _explosion){return _explosion == NULL;})};
    if (it != explosions.end())
        explosions.erase(it, explosions.end());
};

void C_Engine::updateSpellOrbs(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < spellOrbs.size(); i++) {
		SpellOrb* spellOrb{spellOrbs.at(i)};
        spellOrb->update(_elapsedSeconds);
		for (unsigned int i{0}; i < party.size() && !spellOrb->spent; i++) {
			if (   party.at(i) != NULL
				&& calculateDistance(spellOrb->position, party.at(i)->position) < 140.0f
				&& party.at(i)->hp > 0
				&& !party.at(i)->webbed
				&& (   (   spellOrb->mayOnlyHitTarget
					    && party.at(i) == spellOrb->target)
					|| !spellOrb->mayOnlyHitTarget))
			{
				if (spellOrb->type == SpellOrbType::Damage) {
					party.at(i)->getHurt(spellOrb->strength, spellOrb->position);
					party.at(i)->getBuffed(spellOrb->buffType, spellOrb->buffTime);
					if (spellOrb->timeToLive > 0.05f)
						spellOrb->timeToLive = 0.05f;
					spellOrb->spent = true;
				} else if (   spellOrb->type == SpellOrbType::Heal
						   && party.at(i)->hp < party.at(i)->maxHp)
				{
					party.at(i)->getHealed(spellOrb->strength);
					if (spellOrb->timeToLive > 0.15f)
						spellOrb->timeToLive = 0.15f;
					spellOrb->spent = true;
				} else if (spellOrb->type == SpellOrbType::Fireball) {
					executeExplosionAt(spellOrb->position, spellOrb->strength);
					SoundManager::playSound({SoundOrigin::Fireball, SoundReason::Explode}, getVolume(spellOrb->position));
					spellOrb->timeToLive = 0.0f;
					spellOrb->spent = true;
				}
			}
		}
		if (   spellOrb->type == SpellOrbType::GravityFireball
			&& spellOrb->position.y > 575.0f)
		{
			executeExplosionAt(spellOrb->position, spellOrb->strength);
			SoundManager::playSound({SoundOrigin::Fireball, SoundReason::Explode}, getVolume(spellOrb->position));
			spellOrb->timeToLive = 0.0f;
		}
		if (spellOrb->position.y > 600.0f) {
			SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Hurt}, 5000.0f);
			spellOrb->timeToLive = 0.0f;
		}
		if (spellOrb->timeToLive <= 0.0f) {
			delete(spellOrbs.at(i));
			spellOrbs.at(i) = NULL;
		}
    }
	auto it{remove_if(spellOrbs.begin(), spellOrbs.end(), [&](SpellOrb* _orb){return _orb == NULL;})};
    if (it != spellOrbs.end())
        spellOrbs.erase(it, spellOrbs.end());
};

void C_Engine::updateMonsters(const float& _elapsedSeconds) {
	bool respawnGrouped{false};
	if (respawnTriggeredAt < inMissionMinutesClock - 3) {
 		respawnGrouped = true;
		respawnTriggeredAt = inMissionMinutesClock;
	}
    for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
		Goblin* goblin{*it};
        goblin->update(_elapsedSeconds, 0, respawnGrouped);			// 0 is a dummy value here that is not used at all
    }
    for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end(); it++) {
		GoblinMage* goblinMage{*it};
        goblinMage->update(_elapsedSeconds, 0, respawnGrouped);		// 0 is a dummy value here that is not used at all
    }
    for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end(); it++) {
		WebbingDevil* webbingDevil{*it};
        webbingDevil->update(_elapsedSeconds, 0, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
    for (std::vector<CursingDevil*>::iterator it{cursingDevils.begin()}; it != cursingDevils.end(); it++) {
		CursingDevil* cursingDevil{*it};
        cursingDevil->update(_elapsedSeconds, 0, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
    for (std::vector<WebbingDevil*>::iterator it{eightLeggedDevils.begin()}; it != eightLeggedDevils.end(); it++) {
		WebbingDevil* eightLeggedDevil{*it};
        eightLeggedDevil->update(_elapsedSeconds, 0, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
};

void C_Engine::updateBrothers(const float& _elapsedSeconds) {
	updateParty(_elapsedSeconds);
	for (unsigned int i{0}; i < brothers.size(); i++) {
		Brother* brother{brothers.at(i)};
		if (   brother != NULL
			&& !brother->inParty)
		{
			brother->update(_elapsedSeconds, frontBrotherPosition1, false);
		}
	}
};

void C_Engine::updateParty(const float& _elapsedSeconds) {
	if (party.at(0) != NULL)
		party.at(0)->update(_elapsedSeconds, frontBrotherPosition1, false);
	if (party.at(1) != NULL)
		party.at(1)->update(_elapsedSeconds, frontBrotherPosition2, false);
	if (party.at(2) != NULL)
		party.at(2)->update(_elapsedSeconds, frontBrotherPosition3, false);
	if (party.at(3) != NULL)
		party.at(3)->update(_elapsedSeconds, frontBrotherPosition4, false);
	if (party.at(4) != NULL)
		party.at(4)->update(_elapsedSeconds,  backBrotherPosition1, false);
	if (party.at(5) != NULL)
		party.at(5)->update(_elapsedSeconds,  backBrotherPosition2, false);
	if (party.at(6) != NULL)
		party.at(6)->update(_elapsedSeconds,  backBrotherPosition3, false);
};

void C_Engine::updateInventory() {
	deleteBrokenEquipment();
};

void C_Engine::deleteBrokenEquipment() {
	bool itemDeleted{false};
	for (unsigned int i{0}; i < inventory.size(); i++) {
		if (inventory.at(i)->durability == 0) {
			delete(inventory.at(i));
			inventory.at(i) = NULL;
		}
	}
	auto it{remove_if(inventory.begin(), inventory.end(), [&](I_Equipment* _eq){return _eq == NULL;})};
    if (it != inventory.end()) {
        inventory.erase(it, inventory.end());
		itemDeleted = true;
	}
	if (itemDeleted)
		refreshInventoryMenu();
};

void C_Engine::executeExplosionAt(const sf::Vector2f& _position, const int& _strength) {
	explosions.push_back(new Explosion(_position));
	for (unsigned int i{0}; i < party.size(); i++)
		hurtIfNearExplosion(_position, _strength, static_cast<I_Attackable*>(party.at(i)));
	for (unsigned int i{0}; i < goblins.size(); i++)
		hurtIfNearExplosion(_position, _strength, static_cast<I_Attackable*>(goblins.at(i)));
	for (unsigned int i{0}; i < goblinMages.size(); i++)
		hurtIfNearExplosion(_position, _strength, static_cast<I_Attackable*>(goblinMages.at(i)));
	for (unsigned int i{0}; i < webbingDevils.size(); i++)
		hurtIfNearExplosion(_position, _strength, static_cast<I_Attackable*>(webbingDevils.at(i)));
	for (unsigned int i{0}; i < eightLeggedDevils.size(); i++)
		hurtIfNearExplosion(_position, _strength, static_cast<I_Attackable*>(eightLeggedDevils.at(i)));
};

void C_Engine::hurtIfNearExplosion(const sf::Vector2f& _position, const int& _strength, I_Attackable* _attackable) {
	if (   _attackable != NULL
		&& calculateDistance(_position, _attackable->position) < 240.0f
		&& _attackable->hp > 0)
		_attackable->getHurt(_strength, _position);
};