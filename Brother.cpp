#pragma once
#include "Brother.hpp"

Brother::Brother(
	I_Engine* _engine,
	const std::string& _name,
	const int& _position,
	const int& _movementSpeed,
	const bool& _facingRight,
	const int& _hp,
	const int& _maxHp,
	const OrderType& _activeOrder,
	const int& _attackRange,
	const int& _aggroRange,
	I_Unit* _attackTarget,
	const float& _swingSpeed,
	const float& _swingRecoverySpeed,
	const int& _attackDamage,
	const float& _blockSpeed,
	const float& _harvestSpeed)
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
			_swingRecoverySpeed,
			_attackDamage,
			0),
		name(_name),
		blockSpeed(_blockSpeed),
		harvestSpeed(_harvestSpeed)
{
	blockCooldown = 0.0f;
	shield = NULL;
	harvestCountdown = 0.0f;
	roles.insert({BrotherRole::Builder			, false});
	roles.insert({BrotherRole::HerbHarvester	, false});
	roles.insert({BrotherRole::WoodHarvester	, false});
	roles.insert({BrotherRole::WoodCrafter		, false});
	roles.insert({BrotherRole::SpellBeadCrafter	, false});
};


void Brother::update(I_Engine* _engine, const float& _seconds, const int& _designatedPosition, const bool& _playerFacingRight, const bool&) {
	countDownCountdowns(_seconds);
	if (hp > 0) {
		switch (activeOrder) {
			case OrderType::None:
				break;
			case OrderType::Rest:
				if (   !checkSwitchToBuild(_engine)
					&& !checkSwitchToWoodCraft(_engine)
					&& !checkSwitchToSpellBeadCraft(_engine))
					move(_engine, _seconds, restingPosition, position < 0, NULL);
				break;
			case OrderType::SwingWeapon:
				checkSwing(_engine, _seconds, _playerFacingRight);
				break;
			case OrderType::WaitForWeaponCooldownToWearOff:
				checkAggro(_engine, _seconds, _playerFacingRight);
				break;
			case OrderType::Follow:
				checkAggro(_engine, _seconds, _playerFacingRight);
				if (activeOrder == OrderType::Follow) {
					checkInitiateHarvest(_engine, _designatedPosition);
					if (   activeOrder == OrderType::Follow
						&& position != _designatedPosition)
						move(_engine, _seconds, _designatedPosition, _playerFacingRight, NULL);
				}
				break;
			case OrderType::Harvest:
				checkOngoingHarvest(_engine);
				break;
			case OrderType::ConstructBuilding:
				checkOngoingConstruction(_engine, _seconds, _playerFacingRight);
				break;
			case OrderType::CraftItem:
				checkOngoingCrafting(_engine, _seconds, _playerFacingRight);
				break;
			case OrderType::CraftSpellBeads:
				checkOngoingSpellBeadCrafting(_engine, _seconds, _playerFacingRight);
				break;
			case OrderType::SwingBuildingHammer:
				checkBuildingHammerSwing(_engine, _seconds);
				break;
			case OrderType::SwingCraftingHammer:
				checkCraftingHammerSwing(_engine, _seconds);
				break;
			case OrderType::SwingSpellBeadCrafter:
				checkSwingSpellBeadCrafter(_engine, _seconds);
				break;
			case OrderType::Patrol:
			case OrderType::Charge:
			default:
				std::cout << "ERROR in Brother::update on Line #" << __LINE__ << ". Unknown orderType!" << std::endl;
				break;
		}	
	}
};

void Brother::countDownCountdowns(const float& _seconds) {
	countDownBy(swingCountdown, _seconds);
	countDownBy(swingRecoveryCountdown, _seconds);
	countDownBy(blockCooldown, _seconds);
	countDownBy(hammerSwingCountdown, _seconds);
	countDownBy(hammerSwingRecoveryCountdown, _seconds);
	countDownBy(harvestCountdown, _seconds);
	countDownBy(spellBeadCraftingCountdown, _seconds);
	countDownBy(spellBeadCraftingRecoveryCountdown, _seconds);
};

void Brother::move(I_Engine* _engine, const float& _seconds, const int& _designatedPosition, const bool& _playerFacingRight, I_Unit* _kitable) {
	int distanceTraveled{(int)(_seconds * (float)(movementSpeed + movementSpeedExtra))};
	if (distanceTraveled == 0)
		distanceTraveled++;
	int distanceBetweenPositionAndDestination{std::abs(_designatedPosition - position)};
	if (distanceBetweenPositionAndDestination <= distanceTraveled) {
		if (_designatedPosition < position) {
			if (   _kitable != NULL
				&& _kitable->position > position)
			{
				facingRight = true;
				distanceTraveled /= 2;	// Move half as fast while kiting = back paddling
			} else
				facingRight = false;
			CollisionType collision{checkCollision(_engine)};
			if (collision != CollisionType::ToTheLeft)
				position = _designatedPosition;
		} else {
			if (   _kitable != NULL
				&& _kitable->position < position)
			{
				facingRight = false;
				distanceTraveled /= 2;
			} else
				facingRight = true;
			CollisionType collision{checkCollision(_engine)};
			if (collision != CollisionType::ToTheRight)
				position = _designatedPosition;
		}
	}
	else if (_designatedPosition < position) {
		if (   _kitable != NULL
			&& _kitable->position > position)
		{
			facingRight = true;
			distanceTraveled /= 2;
		} else
			facingRight = false;
		CollisionType collision{checkCollision(_engine)};
		if (collision != CollisionType::ToTheLeft)
			position -= distanceTraveled;
	} else {
		if (   _kitable != NULL
			&& _kitable->position < position)
		{
			facingRight = false;
			distanceTraveled /= 2;
		} else
			facingRight = true;
		CollisionType collision{checkCollision(_engine)};
		if (collision != CollisionType::ToTheRight)
			position += distanceTraveled;
	}
};

CollisionType Brother::checkCollision(I_Engine* _engine) {
	for (std::vector<Goblin*>::iterator it{_engine->getGoblins()->begin()}; it != _engine->getGoblins()->end(); it++) {
		I_Unit* goblin{*it};
		if (goblin->hp > 0) {
			int distanceBetweenThisAndTarget{std::abs(position - goblin->position)};
			if (distanceBetweenThisAndTarget <= attackRange + goblin->attackRange - 50)
				if (goblin->position < position)
					return CollisionType::ToTheLeft;
				else
					return CollisionType::ToTheRight;
		}
	}
	for (std::vector<GoblinMage*>::iterator it{_engine->getGoblinMages()->begin()}; it != _engine->getGoblinMages()->end(); it++) {
		I_Unit* goblinMage{*it};
		if (goblinMage->hp > 0) {
			int distanceBetweenThisAndTarget{std::abs(position - goblinMage->position)};
			if (distanceBetweenThisAndTarget <= attackRange + goblinMage->attackRange - 50)
				if (goblinMage->position < position)
					return CollisionType::ToTheLeft;
				else
					return CollisionType::ToTheRight;
		}
	}
	return CollisionType::None;
};

void Brother::checkAggro(I_Engine* _engine, const float& _elapsedSeconds, const bool& _playerFacingRight) {
	I_Unit* attackTargetWithinMeleeRange{NULL};
	for (std::vector<Goblin*>::iterator it{_engine->getGoblins()->begin()}; it != _engine->getGoblins()->end() && attackTargetWithinMeleeRange == NULL; it++) {
		I_Unit* goblin{*it};
		if (   goblin->hp > 0
			&& std::abs(position - goblin->position) <= attackRange + attackRangeExtra + goblin->attackRange)
		{
			attackTargetWithinMeleeRange = goblin;
		}
	}
	for (std::vector<GoblinMage*>::iterator it{_engine->getGoblinMages()->begin()}; it != _engine->getGoblinMages()->end() && attackTargetWithinMeleeRange == NULL; it++) {
		I_Unit* goblinMage{*it};
		if (   goblinMage->hp > 0
			&& std::abs(position - goblinMage->position) <= attackRange + attackRangeExtra + goblinMage->attackRange)
		{
			attackTargetWithinMeleeRange = goblinMage;
		}
	}
	if (attackTargetWithinMeleeRange != NULL) {
		if (swingRecoveryCountdown <= 0.0f) {
			// initiate melee attack
			activeOrder = OrderType::SwingWeapon;
			if (mainHandWeaponOrTool != NULL) {
				if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon)
					SoundManager::playSound({SoundOrigin::Brother, SoundReason::SpearThrust}, 500.0f);
				else
					SoundManager::playSound({SoundOrigin::Brother, SoundReason::WeaponSwing}, 500.0f);

			}
			attackTarget = attackTargetWithinMeleeRange;
			swingCountdown = swingSpeed + swingSpeedExtra;
		} else {
			activeOrder = OrderType::WaitForWeaponCooldownToWearOff;
			int distanceToTarget{std::abs(position - attackTargetWithinMeleeRange->position)};
			int sufficientAttackRangeDistance{attackRange + attackRangeExtra + attackTargetWithinMeleeRange->attackRange};
			if (distanceToTarget < sufficientAttackRangeDistance) {
				if (position - attackTargetWithinMeleeRange->position > 0) {
					move(_engine, _elapsedSeconds, position + (sufficientAttackRangeDistance - distanceToTarget), _playerFacingRight, attackTargetWithinMeleeRange);
				} else {
					move(_engine, _elapsedSeconds, position - (sufficientAttackRangeDistance - distanceToTarget), _playerFacingRight, attackTargetWithinMeleeRange);
				}
			}
		}
	} else {
		activeOrder = OrderType::Follow;
	}
};

bool Brother::checkSwitchToBuild(I_Engine* _engine) {
	if (   !inParty
		&& roles.at(BrotherRole::Builder)
		&& (   _engine->getWorkshop()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction
			|| _engine->getSpellBeadOrb()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction))
	{
		activeOrder = OrderType::ConstructBuilding;
		if (_engine->getWorkshop()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction)
			constructionTarget = _engine->getWorkshop();
		else if (_engine->getSpellBeadOrb()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction)
			constructionTarget = _engine->getSpellBeadOrb();
		return true;
	}
	return false;
};

bool Brother::checkSwitchToWoodCraft(I_Engine* _engine) {
	if (   !inParty
		&& roles.at(BrotherRole::WoodCrafter)
		&& _engine->getWorkshop()->craftingDeque.size() > 0
		&& _engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTop())
	{
		activeOrder = OrderType::CraftItem;
		return true;
	}
	return false;
};

bool Brother::checkSwitchToSpellBeadCraft(I_Engine* _engine) {
	if (   !inParty
		&& roles.at(BrotherRole::SpellBeadCrafter)
		&& _engine->getSpellBeadOrb()->level > 0
		&& _engine->getStockpile()->at(ResourceType::Herbs) >= 100)
	{
		activeOrder = OrderType::CraftSpellBeads;
		return true;
	}
	return false;
};

void Brother::checkCharge(I_Engine* _engine, const float& _seconds, const int& _designatedPosition, const bool& _playerFacingRight) {

};

void Brother::checkSwing(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight) {
	if (attackTarget->position > position)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= 0.0f) {
		activeOrder = OrderType::Follow;
		bool swingSuccess{false};
		if (getSkillLevel(SkillName::Hitting) >= 100)
			swingSuccess = true;
		else {
			if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Hitting)))
				swingSuccess = true;
			if (Atlas::rollChanceToImprove(getSkillLevel(SkillName::Hitting)))
				improveSkill(SkillName::Hitting, 1);
		}
		if (swingSuccess) {
			attackTarget->getHurt(attackDamage + attackDamageExtra, position);
			if (mainHandWeaponOrTool != NULL) {
				if (   mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon
					|| mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
					mainHandWeaponOrTool->decreaseDurability();
					if (mainHandWeaponOrTool->durability == 0) {
						engine->notifyAboutBrokenEquipment(mainHandWeaponOrTool);
						mainHandWeaponOrTool->brother = NULL;
						mainHandWeaponOrTool = NULL;
					}
					engine->notifyAboutBrotherChange(this, NULL);
				}
			}
		}
		swingRecoveryCountdown = swingRecoverySpeed + swingRecoverySpeedExtra;
		attackTarget = NULL;
	} else if (attackTarget != NULL) {
		int distanceBetweenThisAndTarget{std::abs(position - attackTarget->position)};
		if (distanceBetweenThisAndTarget > attackRange + attackRangeExtra + attackTarget->attackRange)
			move(_engine, _seconds, attackTarget->position, _playerFacingRight, NULL);
	}
};

void Brother::checkBuildingHammerSwing(I_Engine* _engine, const float& _seconds) {
	if (hammerSwingCountdown <= 0.0f) {
		hammerSwingRecoveryCountdown = hammerSwingRecoverySpeed + hammerSwingRecoverySpeedExtra;
		bool hasAHammerEquiped{   mainHandWeaponOrTool != NULL
							   && mainHandWeaponOrTool->type == EquipmentType::Tool
							   && static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType == ToolType::Hammer};
		if (constructionTarget->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction) {
			bool finished{constructionTarget->registerConstructionProgress(getSkillLevel(SkillName::Building) / (hasAHammerEquiped ? 1 : 2))};
			if (   finished
				&& Atlas::rollChanceToImprove(getSkillLevel(SkillName::Building)))
			{
				improveSkill(SkillName::Building, 1);
			}
			if (hasAHammerEquiped) {
				mainHandWeaponOrTool->decreaseDurability();
				if (mainHandWeaponOrTool->durability == 0) {
					engine->notifyAboutBrokenEquipment(mainHandWeaponOrTool);
					mainHandWeaponOrTool->brother = NULL;
					mainHandWeaponOrTool = NULL;
				}
				engine->notifyAboutBrotherChange(this, NULL);
			}
		}
		activeOrder = OrderType::ConstructBuilding;
	}
};

void Brother::checkCraftingHammerSwing(I_Engine* _engine, const float& _seconds) {
	if (hammerSwingCountdown <= 0.0f) {
		hammerSwingRecoveryCountdown = hammerSwingRecoverySpeed + hammerSwingRecoverySpeedExtra;
		bool hasAHammerEquiped{   mainHandWeaponOrTool != NULL
							   && mainHandWeaponOrTool->type == EquipmentType::Tool
							   && static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType == ToolType::Hammer};
		if (_engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTop()) {
			bool finished{_engine->getWorkshop()->registerCraftingProgress(getSkillLevel(SkillName::WoodCrafting) / (hasAHammerEquiped ? 1 : 2))};
			if (   finished
				&& Atlas::rollChanceToImprove(getSkillLevel(SkillName::WoodCrafting)))
			{
				improveSkill(SkillName::WoodCrafting, 1);
			}
			if (hasAHammerEquiped) {
				mainHandWeaponOrTool->decreaseDurability();
				if (mainHandWeaponOrTool->durability == 0) {
					engine->notifyAboutBrokenEquipment(mainHandWeaponOrTool);
					mainHandWeaponOrTool->brother = NULL;
					mainHandWeaponOrTool = NULL;
				}
				engine->notifyAboutBrotherChange(this, NULL);
			}
		}
		activeOrder = OrderType::CraftItem;
	}
};

void Brother::checkSwingSpellBeadCrafter(I_Engine* _engine, const float& _seconds) {
	if (spellBeadCraftingCountdown <= 0.0f) {
		spellBeadCraftingRecoveryCountdown = spellBeadCraftingRecoverySpeed + spellBeadCraftingRecoverySpeedExtra;
		if (_engine->getSpellBeadOrb()->depositedResourcesForCrafting.at(ResourceType::Herbs) >= 100) {
			bool finished{_engine->getSpellBeadOrb()->registerCraftingProgress(getSkillLevel(SkillName::SpellBeadCrafting))};
			if (   finished
				&& Atlas::rollChanceToImprove(getSkillLevel(SkillName::SpellBeadCrafting)))
			{
				improveSkill(SkillName::SpellBeadCrafting, 1);
			}
		}
		activeOrder = OrderType::CraftSpellBeads;
	}
};

void Brother::checkInitiateHarvest(I_Engine* _engine, const int& _designatedPosition) {
	for (unsigned int i{0}; i < _engine->getInteractibleDoodads()->size(); i++) {
		InteractibleDoodad* doodad{_engine->getInteractibleDoodads()->at(i)};
		if (   std::abs(doodad->position - position) < 100
			&& doodad->remainingHarvestAmount > 0
			&& position == _designatedPosition
			&& checkIfRoleForResourceIsActive(doodad)
			&& (   mainHandWeaponOrTool != NULL
				|| hp > 1)) {
			if (doodad->position < position)
				facingRight = false;
			else
				facingRight = true;
			harvestTarget = doodad;
			activeOrder = OrderType::Harvest;
			if (   mainHandWeaponOrTool != NULL
				&& mainHandWeaponOrTool->type == EquipmentType::Tool
				&& Atlas::toolTypeMatchesResourceType(static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType, doodad->resourceType))
				harvestCountdown = (harvestSpeed + harvestSpeedExtra) / 2.0f;
			else
				harvestCountdown = harvestSpeed + harvestSpeedExtra;
		}
	}
};

void Brother::checkOngoingConstruction(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight) {
	if (   hp > 0
		&& hammerSwingRecoveryCountdown <= 0.0f)
	{
		if (position != constructionTarget->position)
			move(_engine, _seconds, constructionTarget->position, _playerFacingRight, NULL);
		else {
			if (   !inParty
				&& roles.at(BrotherRole::Builder)
				&& constructionTarget->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction)
			{
				activeOrder = OrderType::SwingBuildingHammer;
				hammerSwingCountdown = hammerSwingSpeed + hammerSwingSpeedExtra;
			} else {
				activeOrder = OrderType::Rest;
				constructionTarget = NULL;
			}
		}
	}
};

void Brother::checkOngoingCrafting(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight) {
	if (   hp > 0
		&& hammerSwingRecoveryCountdown <= 0.0f)
	{
		if (position != _engine->getWorkshop()->position)
			move(_engine, _seconds, _engine->getWorkshop()->position, _playerFacingRight, NULL);
		else {
			if (   !inParty
				&& roles.at(BrotherRole::WoodCrafter)
				&& _engine->getWorkshop()->craftingDeque.size() > 0
				&& _engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTop())
			{
				activeOrder = OrderType::SwingCraftingHammer;
				hammerSwingCountdown = hammerSwingSpeed + hammerSwingSpeedExtra;
			} else {
				activeOrder = OrderType::Rest;
			}
		}
	}
};

void Brother::checkOngoingSpellBeadCrafting(I_Engine* _engine, const float& _seconds, const bool& _playerFacingRight) {
	if (   hp > 0
		&& spellBeadCraftingRecoveryCountdown <= 0.0f)
	{
		if (position != _engine->getSpellBeadOrb()->position)
			move(_engine, _seconds, _engine->getSpellBeadOrb()->position, _playerFacingRight, NULL);
		else {
			bool workFound{false};
			if (   !inParty
				&& roles.at(BrotherRole::SpellBeadCrafter)
				&& _engine->getSpellBeadOrb()->level > 0)
				//&& _engine->getStockpile()->at(ResourceType::Herbs) >= 100)
			{
				if (  !_engine->getSpellBeadOrb()->craftingDeque.empty()
					&& _engine->getSpellBeadOrb()->depositedResourcesForCrafting.at(ResourceType::Herbs) >= 100)
				{
					workFound = true;
				} else if (   _engine->getSpellBeadOrb()->craftingDeque.empty()
						   && _engine->getStockpile()->at(ResourceType::Herbs) >= 100)
				{
					_engine->getSpellBeadOrb()->depositedResourcesForCrafting.at(ResourceType::Herbs) += 100;
					_engine->getStockpile()->at(ResourceType::Herbs) -= 100;
					_engine->getSpellBeadOrb()->craftingDeque.push_back(*new CraftingProcess(_engine->getSpellBeadOrb(), ItemName::SpellBeads, 0));
					workFound = true;
				}
				if (workFound) {
					activeOrder = OrderType::SwingSpellBeadCrafter;
					spellBeadCraftingCountdown = spellBeadCraftingSpeed + spellBeadCraftingSpeedExtra;
				}
			}
			if (!workFound)
				activeOrder = OrderType::Rest;
		}
	}
};

void Brother::checkOngoingHarvest(I_Engine* _engine) {
	if (   hp > 0
		&& harvestCountdown <= 0.0f) {
		// harvest complete
		_engine->acknowledgeHarvest(harvestTarget, determineHarvestAmount());
		if (mainHandWeaponOrTool != NULL) {
			mainHandWeaponOrTool->decreaseDurability();
			if (mainHandWeaponOrTool->durability == 0) {
				engine->notifyAboutBrokenEquipment(mainHandWeaponOrTool);
				mainHandWeaponOrTool->brother = NULL;
				mainHandWeaponOrTool = NULL;
			}
		} else {
			if (hp > 1)
				hp--;
			SoundManager::playSound({SoundOrigin::Brother, SoundReason::Hurt}, 500.0f);
		}
		harvestTarget = NULL;
		activeOrder = OrderType::Follow;
	}
};

int Brother::determineHarvestAmount() {
	int harvestSkillLevel{0};
	if (harvestTarget->resourceType == ResourceType::Wood)
		harvestSkillLevel = getSkillLevel(SkillName::HarvestWood);
	else
		harvestSkillLevel = getSkillLevel(SkillName::HarvestHerbs);
	int harvestAmount{harvestSkillLevel};
	bool unfittingTool{true};
	if (mainHandWeaponOrTool != NULL)
		if (mainHandWeaponOrTool->type == EquipmentType::Tool) {
			I_Tool* tool{static_cast<I_Tool*>(mainHandWeaponOrTool)};
			if (Atlas::toolTypeMatchesResourceType(tool->toolType, harvestTarget->resourceType))
				unfittingTool = false;
		}
	if (unfittingTool) {
		harvestAmount = harvestAmount / 2;
		if (harvestAmount > 10)
			harvestAmount = 10;
	}
	if (harvestSkillLevel < 100)
		if (Atlas::rollChanceToImprove(harvestSkillLevel)) {
			if (harvestTarget->resourceType == ResourceType::Wood)
				improveSkill(SkillName::HarvestWood, 1);
			else
				improveSkill(SkillName::HarvestHerbs, 1);
		}
	return harvestAmount;
};

void Brother::getHurt(const int& _amount, const int& _attackerPosition) {
	if (hp > 0) {
		bool attackBlocked{false};
		int damage(_amount);
		if (   shield != NULL
			&& blockCooldown <= 0.0f
			&& activeOrder != OrderType::Harvest
			&& (   (   _attackerPosition < position
			        && !facingRight)
				|| (   _attackerPosition >= position
					&& facingRight)))
		{
			if (getSkillLevel(SkillName::Blocking) >= 100)
				attackBlocked = true;
			else {
				if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Blocking)))
					attackBlocked = true;
				if (Atlas::rollChanceToImprove(getSkillLevel(SkillName::Blocking)))
					improveSkill(SkillName::Blocking, 1);
			}
			blockCooldown = blockSpeed + blockSpeedExtra;
			if (attackBlocked) {
				SoundManager::playSound({SoundOrigin::WoodenShield, SoundReason::Block}, 50.0f);
				damage -= shield->blockValue;
				if (damage < 0)
					damage = 0;
				shield->decreaseDurability();
				if (shield->durability == 0) {
					engine->notifyAboutBrokenEquipment(shield);
					shield->brother = NULL;
					unequipShield();
				}
				engine->notifyAboutBrotherChange(this, NULL);
			}
		}
		hp -= damage;
		if (hp < 0)
			hp = 0;
		if (   !attackBlocked
			&& damage > 0)
			SoundManager::playSound({SoundOrigin::Brother, SoundReason::Hurt}, 50.0f);
		if (   hp     > 0
			&& damage > 0) {
			if (Atlas::rollChanceToImprove(getSkillLevel(SkillName::Toughness))) {
				improveSkill(SkillName::Toughness, 1);
				if (skills.at(SkillName::Toughness) % 10 == 0)
					maxHp++;
			}
		}
	}
};

void Brother::getHealed(const int& _amount) {
	if (   hp > 0
		&& hp < maxHp) {
		hp += _amount;
		if (hp > maxHp)
			hp = maxHp;
		SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Heal}, 50.0f);
	}
};

bool Brother::containsMouseAt(const sf::Vector2i& _mousePosition) {
    float yOffset{0.0f};
    if (!inParty) {
        if (activeOrder == OrderType::Rest)
            yOffset = 400.0f;
        else if (   activeOrder == OrderType::SwingBuildingHammer
				 || activeOrder == OrderType::SwingCraftingHammer
                 || activeOrder == OrderType::SwingSpellBeadCrafter)
            yOffset = -150.0f;
        else if (activeOrder == OrderType::ConstructBuilding) {
            float brothersDistanceToBuilding{(float)std::abs(constructionTarget->position - position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        } else if (activeOrder == OrderType::CraftItem) {
            float brothersDistanceToBuilding{(float)std::abs(engine->getWorkshop()->position - position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        } else if (activeOrder == OrderType::CraftSpellBeads) {
            float brothersDistanceToBuilding{(float)std::abs(engine->getSpellBeadOrb()->position - position)};
            yOffset = -150.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
    }
	return calculateDistance({(float)position, 450.0f + yOffset}, _mousePosition) < 145.0f;
};

void Brother::improveSkill(const SkillName& _skillName, const int& _level) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		if (it->second < 100) {
			it->second += _level;
			if (it->second > 100)
				it->second = 100;
		}
	} else
		skills.insert({_skillName, _level});
	engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + " improved in " + convertSkillNameToString(_skillName) + " to " + std::to_string(skills.at(_skillName)), &Atlas::pleasentNotificationTextFillColor));
};

int Brother::getSkillLevel(const SkillName& _skillName) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		return it->second;
	}
	return 0;
};

bool Brother::checkIfRoleForResourceIsActive(InteractibleDoodad* _doodad) {
	switch (_doodad->resourceType) {
		case ResourceType::Herbs:
			return roles.at(BrotherRole::HerbHarvester);
		case ResourceType::Wood:
			return roles.at(BrotherRole::WoodHarvester);
		default:
			std::cout << "ERROR in Brother.cpp -> Brother::checkIfRoleForResourceIsActive on line #" << __LINE__ << ". Unknown resourceType." << std::endl;
			break;
	};
	return false;
};

void Brother::toggleRole(const BrotherRole& _role) {
	roles.at(_role) = !roles.at(_role);
};

void Brother::equipShield(Shield* _shield) {
	shield = _shield;
	blockSpeedExtra -= blockSpeed * _shield->blockingAcceleration;
	if (_shield->slowDown != 0.0f) {
		movementSpeedExtra					-= (int)((float)movementSpeed		* _shield->slowDown);
		harvestSpeedExtra					+= harvestSpeed						* _shield->slowDown;
		swingSpeedExtra						+= swingSpeed						* _shield->slowDown;
		swingRecoverySpeedExtra				+= swingRecoverySpeed				* _shield->slowDown;
		hammerSwingSpeedExtra				+= hammerSwingSpeed					* _shield->slowDown;
		hammerSwingRecoverySpeedExtra		+= hammerSwingRecoverySpeed			* _shield->slowDown;
		spellBeadCraftingSpeedExtra			+= spellBeadCraftingSpeed			* _shield->slowDown;
		spellBeadCraftingRecoverySpeedExtra	+= spellBeadCraftingRecoverySpeed	* _shield->slowDown;
	}
};

void Brother::unequipShield() {
	blockSpeedExtra += blockSpeed * shield->blockingAcceleration;
	if (shield->slowDown != 0.0f) {
		movementSpeedExtra					+= (int)((float)movementSpeed		* shield->slowDown);
		harvestSpeedExtra					-= harvestSpeed						* shield->slowDown;
		swingSpeedExtra						-= swingSpeed						* shield->slowDown;
		swingRecoverySpeedExtra				-= swingRecoverySpeed				* shield->slowDown;
		hammerSwingSpeedExtra				-= hammerSwingSpeed					* shield->slowDown;
		hammerSwingRecoverySpeedExtra		-= hammerSwingRecoverySpeed			* shield->slowDown;
		spellBeadCraftingSpeedExtra			-= spellBeadCraftingSpeed			* shield->slowDown;
		spellBeadCraftingRecoverySpeedExtra	-= spellBeadCraftingRecoverySpeed	* shield->slowDown;
	}
	shield = NULL;
};

void Brother::equipMainHandWeaponOrTool(I_Equipment* _weaponOrTool) {
	mainHandWeaponOrTool = _weaponOrTool;
	if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
		Spear* spear{static_cast<Spear*>(mainHandWeaponOrTool)};
		attackRangeExtra += spear->attackRangeExtra;
		attackDamageExtra += spear->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
		Sword* sword{static_cast<Sword*>(mainHandWeaponOrTool)};
		attackDamageExtra += sword->attackDamageExtra;
	}
	if (   mainHandWeaponOrTool->twoHander
		&& shield != NULL)
	{
		shield->brother = NULL;
		unequipShield();
	}
};

void Brother::unequipMainHandWeaponOrTool() {
	if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
		Spear* spear{static_cast<Spear*>(mainHandWeaponOrTool)};
		attackRangeExtra -= spear->attackRangeExtra;
		attackDamageExtra -= spear->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
		Sword* sword{static_cast<Sword*>(mainHandWeaponOrTool)};
		attackDamageExtra -= sword->attackDamageExtra;
	}
	mainHandWeaponOrTool = NULL;
};