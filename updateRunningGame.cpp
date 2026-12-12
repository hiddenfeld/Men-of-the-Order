#pragma once
#include "C_Engine.hpp"

void C_Engine::updateRunningGame(const float& _elapsedSeconds) {
	countDownCooldownsAndTimewindows(_elapsedSeconds);
	frontBrotherPosition1 = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ?  4 : -4);
	frontBrotherPosition2 = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ?  3 : -3);
	frontBrotherPosition3 = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ?  2 : -2);
	frontBrotherPosition4 = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ?  1 : -1);
	backBrotherPosition1  = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ? -1 :  1);
	backBrotherPosition2  = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ? -2 :  2);
	backBrotherPosition3  = playerPosition + Atlas::distanceBetweenPositions * (playerFacingRight ? -3 :  3);
	updateArrows(_elapsedSeconds);
	updateEMPs(_elapsedSeconds);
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

void C_Engine::updateArrows(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < arrows.size(); i++) {
		Arrow* arrow{arrows.at(i)};
        arrow->update(_elapsedSeconds);
		if (!arrow->spent) {
			for (unsigned int i{0}; i < party.size() && !arrow->spent; i++) {
				if (   party.at(i) != NULL
					&& party.at(i)->hp > 0
					&& !party.at(i)->webbed
					&& calculateDistance(arrow->position, sf::Vector2i{party.at(i)->position, 435}) < 140.0f
					&& (   (   arrow->movement.x > 0.0f
							&& party.at(i)->position > arrow->position.x)
					    || (   arrow->movement.x < 0.0f
							&& party.at(i)->position < arrow->position.x))
					&& arrow->shooter != party.at(i)
					&& (   (   arrow->mayOnlyHitTarget
							&& party.at(i) == arrow->target)
						|| !arrow->mayOnlyHitTarget))
				{
					party.at(i)->getHurt(arrow->strength, (int)arrow->position.x);
					if (arrow->timeToLive > 0.03f)
						arrow->timeToLive = 0.03f;
					SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, 1000.0f);
					arrow->spent = true;
				}
			}
			for (unsigned int i{0}; i < goblins.size() && !arrow->spent; i++) {
				if (   goblins.at(i) != NULL
					&& calculateDistance(arrow->position, sf::Vector2i{goblins.at(i)->position, 435}) < 140.0f
					&& goblins.at(i)->hp > 0
					&& arrow->shooter != goblins.at(i)
					&& (   (   arrow->mayOnlyHitTarget
							&& goblins.at(i) == arrow->target)
						|| !arrow->mayOnlyHitTarget))
				{
					goblins.at(i)->getHurt(arrow->strength, (int)arrow->position.x);
					if (arrow->timeToLive > 0.03f)
						arrow->timeToLive = 0.03f;
					SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, 1000.0f);
					arrow->spent = true;
				}
			}
			for (unsigned int i{0}; i < goblinMages.size() && !arrow->spent; i++) {
				if (   goblinMages.at(i) != NULL
					&& calculateDistance(arrow->position, sf::Vector2i{goblinMages.at(i)->position, 435}) < 140.0f
					&& goblinMages.at(i)->hp > 0
					&& arrow->shooter != goblinMages.at(i)
					&& (   (   arrow->mayOnlyHitTarget
							&& goblinMages.at(i) == arrow->target)
						|| !arrow->mayOnlyHitTarget))
				{
					goblinMages.at(i)->getHurt(arrow->strength, (int)arrow->position.x);
					if (arrow->timeToLive > 0.03f)
						arrow->timeToLive = 0.03f;
					SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, 1000.0f);
					arrow->spent = true;
				}
			}
			for (unsigned int i{0}; i < webbingDevils.size() && !arrow->spent; i++) {
				if (   webbingDevils.at(i) != NULL
					&& calculateDistance(arrow->position, sf::Vector2i{webbingDevils.at(i)->position, 435}) < 140.0f
					&& webbingDevils.at(i)->hp > 0
					&& arrow->shooter != webbingDevils.at(i)
					&& (   (   arrow->mayOnlyHitTarget
							&& webbingDevils.at(i) == arrow->target)
						|| !arrow->mayOnlyHitTarget))
				{
					webbingDevils.at(i)->getHurt(arrow->strength, (int)arrow->position.x);
					if (arrow->timeToLive > 0.03f)
						arrow->timeToLive = 0.03f;
					SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, 1000.0f);
					arrow->spent = true;
				}
			}
			for (unsigned int i{0}; i < webbings.size() && !arrow->spent; i++) {
				if (   webbings.at(i) != NULL
					&& calculateDistance(arrow->position, sf::Vector2i{webbings.at(i)->position, 535}) < 120.0f
					&& webbings.at(i)->hp > 0
					&& (   (   arrow->mayOnlyHitTarget
							&& webbings.at(i) == arrow->target)
						|| !arrow->mayOnlyHitTarget))
				{
					webbings.at(i)->getHurt(arrow->strength, (int)arrow->position.x);
					if (arrow->timeToLive > 0.03f)
						arrow->timeToLive = 0.03f;
					SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Hit}, 1000.0f);
					arrow->spent = true;
				}
			}
		}
		if (arrow->position.y > 600.0f) {
			SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Hurt}, 5000.0f);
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

void C_Engine::updateSpellOrbs(const float& _elapsedSeconds) {
	for (unsigned int i{0}; i < spellOrbs.size(); i++) {
		SpellOrb* spellOrb{spellOrbs.at(i)};
        spellOrb->update(_elapsedSeconds);
		for (unsigned int i{0}; i < party.size() && !spellOrb->spent; i++) {
			if (   party.at(i) != NULL
				&& calculateDistance(spellOrb->position, sf::Vector2i{party.at(i)->position, 435}) < 140.0f
				&& party.at(i)->hp > 0
				&& !party.at(i)->webbed
				&& (   (   spellOrb->mayOnlyHitTarget
					    && party.at(i) == spellOrb->target)
					|| !spellOrb->mayOnlyHitTarget))
			{
				if (spellOrb->type == SpellOrbType::Damage) {
					party.at(i)->getHurt(spellOrb->strength, (int)spellOrb->position.x);
					if (spellOrb->timeToLive > 0.05f)
						spellOrb->timeToLive = 0.05f;
					spellOrb->spent = true;
				} else if (   spellOrb->type == SpellOrbType::Heal
					&& party.at(i)->hp < party.at(i)->maxHp) {
					party.at(i)->getHealed(spellOrb->strength);
					if (spellOrb->timeToLive > 0.15f)
						spellOrb->timeToLive = 0.15f;
					spellOrb->spent = true;
				}
			}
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
        goblin->update(_elapsedSeconds, 0, playerFacingRight, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
    for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end(); it++) {
		GoblinMage* goblinMage{*it};
        goblinMage->update(_elapsedSeconds, 0, playerFacingRight, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
    for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end(); it++) {
		WebbingDevil* webbingDevil{*it};
        webbingDevil->update(_elapsedSeconds, 0, playerFacingRight, respawnGrouped);	// 0 is a dummy value here that is not used at all
    }
};

void C_Engine::updateBrothers(const float& _elapsedSeconds) {
	updateParty(_elapsedSeconds);
	for (unsigned int i{0}; i < brothers.size(); i++) {
		Brother* brother{brothers.at(i)};
		if (   brother != NULL
			&& !brother->inParty)
		{
			brother->update(_elapsedSeconds, frontBrotherPosition1, playerFacingRight, false);
		}
	}
};

void C_Engine::updateParty(const float& _elapsedSeconds) {
	if (party.at(0) != NULL)
		party.at(0)->update(_elapsedSeconds, frontBrotherPosition1, playerFacingRight, false);
	if (party.at(1) != NULL)
		party.at(1)->update(_elapsedSeconds, frontBrotherPosition2, playerFacingRight, false);
	if (party.at(2) != NULL)
		party.at(2)->update(_elapsedSeconds, frontBrotherPosition3, playerFacingRight, false);
	if (party.at(3) != NULL)
		party.at(3)->update(_elapsedSeconds, frontBrotherPosition4, playerFacingRight, false);
	if (party.at(4) != NULL)
		party.at(4)->update(_elapsedSeconds,  backBrotherPosition1, playerFacingRight, false);
	if (party.at(5) != NULL)
		party.at(5)->update(_elapsedSeconds,  backBrotherPosition2, playerFacingRight, false);
	if (party.at(6) != NULL)
		party.at(6)->update(_elapsedSeconds,  backBrotherPosition3, playerFacingRight, false);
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