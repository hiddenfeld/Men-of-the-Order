#pragma once
#include "Brother.hpp"

const float Brother::antiAirbornArcherArrowOriginYOffset = -80.0f;
const float Brother::antiGroundArcherArrowOriginYOffset = -20.0f;

Brother::Brother(
	I_Engine* _engine,
	const std::string& _name,
	const sf::Vector2f& _position,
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
	attackableType = AttackableType::Brother;
	blockCooldown = 0.0f;
	shield = NULL;
	harvestCountdown = 0.0f;
	roles.insert({BrotherRole::Builder			, {false, true}});
	roles.insert({BrotherRole::HerbHarvester	, {false, true}});
	roles.insert({BrotherRole::WoodHarvester	, {false, true}});
	roles.insert({BrotherRole::WoodCrafter		, {false, true}});
	roles.insert({BrotherRole::SpellBeadCrafter	, {false, true}});
};


void Brother::update(const float& _seconds, const float& _designatedPosition, const bool&) {
	countDownBuffs(_seconds);
	countDownCountdowns(_seconds);
	if (   hp > 0
		&& !webbed)
	{
		executeAutoEquip();
		switch (activeOrder) {
			case OrderType::NONE:
				break;
			case OrderType::Rest:
				if (   !checkSwitchToBuild()
					&& !checkSwitchToWoodCraft()
					&& !checkSwitchToSpellBeadCraft())
					move(_seconds, restingPosition.x, NULL);
				break;
			case OrderType::SwingWeapon:
				checkWeaponSwing(_seconds);
				break;
			case OrderType::SwingWeaponFinish:
				checkWeaponSwingFinish(_seconds);
				break;
			case OrderType::WaitForWeaponCooldownToWearOff:
				checkAggro(_seconds, _designatedPosition);
				break;
			case OrderType::Follow:
				checkAggro(_seconds, _designatedPosition);
				if (activeOrder == OrderType::Follow) {
					checkInitiateHarvest(_designatedPosition);
					if (   activeOrder == OrderType::Follow
						&& position.x != (float)_designatedPosition)
						move(_seconds, _designatedPosition, NULL);
				}
				break;
			case OrderType::Harvest:
				checkOngoingHarvest();
				break;
			case OrderType::ConstructBuilding:
				checkOngoingConstruction(_seconds);
				break;
			case OrderType::CraftItem:
				checkOngoingCrafting(_seconds);
				break;
			case OrderType::CraftSpellBeads:
				checkOngoingSpellBeadCrafting(_seconds);
				break;
			case OrderType::SwingBuildingHammer:
				checkBuildingHammerSwing(_seconds);
				break;
			case OrderType::SwingCraftingHammer:
				checkCraftingHammerSwing(_seconds);
				break;
			case OrderType::SwingSpellBeadCrafter:
				checkSwingSpellBeadCrafter(_seconds);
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
	float time{_seconds};
	if (buffs.at(BuffType::Slow) > 0.0f)
		time /= 2.0f;
	countDownBy(swingCountdown, time);
	countDownBy(swingRecoveryCountdown, time);
	countDownBy(blockCooldown, time);
	countDownBy(hammerSwingCountdown, time);
	countDownBy(hammerSwingRecoveryCountdown, time);
	countDownBy(harvestCountdown, time);
	countDownBy(spellBeadCraftingCountdown, time);
	countDownBy(spellBeadCraftingRecoveryCountdown, time);
};

void Brother::move(const float& _seconds, const float& _designatedPosition, I_Attackable* _kitable) {
	float distanceTraveled{_seconds * (float)(movementSpeed + movementSpeedExtra)};
	if (buffs.at(BuffType::Slow) > 0.0f)
		distanceTraveled /= 2.0f;
	float distanceBetweenPositionAndDestination{std::abs(_designatedPosition - position.x)};
	if (distanceBetweenPositionAndDestination <= distanceTraveled) {
		if (_designatedPosition < position.x) {
			if (   _kitable != NULL
				&& _kitable->position.x > position.x)
			{
				facingRight = true;
			} else
				facingRight = false;
			CollisionType collision{checkCollision()};
			if (collision != CollisionType::ToTheLeft)
				position.x = _designatedPosition;
		} else {
			if (   _kitable != NULL
				&& _kitable->position.x < position.x)
			{
				facingRight = false;
			} else
				facingRight = true;
			CollisionType collision{checkCollision()};
			if (collision != CollisionType::ToTheRight)
				position.x = _designatedPosition;
		}
	}
	else if (_designatedPosition < position.x) {
		if (   _kitable != NULL
			&& _kitable->position.x > position.x)
		{
			facingRight = true;
			distanceTraveled /= 2.0f;	// Move half as fast while kiting = back paddling
		} else
			facingRight = false;
		CollisionType collision{checkCollision()};
		if (collision != CollisionType::ToTheLeft)
			position.x -= distanceTraveled;
	} else {
		if (   _kitable != NULL
			&& _kitable->position.x < position.x)
		{
			facingRight = false;
			distanceTraveled /= 2.0f;
		} else
			facingRight = true;
		CollisionType collision{checkCollision()};
		if (collision != CollisionType::ToTheRight)
			position.x += distanceTraveled;
	}
};

CollisionType Brother::checkCollision() {
	for (std::vector<Goblin*>::iterator it{engine->getGoblins()->begin()}; it != engine->getGoblins()->end(); it++) {
		I_Unit* goblin{*it};
		if (goblin->hp > 0) {
			float distanceBetweenThisAndTarget{std::abs(position.x - goblin->position.x)};
			if (distanceBetweenThisAndTarget <= attackRange + goblin->attackRange - 50)
				if (goblin->position.x < position.x)
					return CollisionType::ToTheLeft;
				else
					return CollisionType::ToTheRight;
		}
	}
	for (std::vector<GoblinMage*>::iterator it{engine->getGoblinMages()->begin()}; it != engine->getGoblinMages()->end(); it++) {
		I_Unit* goblinMage{*it};
		if (goblinMage->hp > 0) {
			float distanceBetweenThisAndTarget{std::abs(position.x - goblinMage->position.x)};
			if (distanceBetweenThisAndTarget <= attackRange + goblinMage->attackRange - 50)
				if (goblinMage->position.x < position.x)
					return CollisionType::ToTheLeft;
				else
					return CollisionType::ToTheRight;
		}
	}
	for (std::vector<WebbingDevil*>::iterator it{engine->getWebbingDevils()->begin()}; it != engine->getWebbingDevils()->end(); it++) {
		I_Unit* webbingDevil{*it};
		if (webbingDevil->hp > 0) {
			float distanceBetweenThisAndTarget{std::abs(position.x - webbingDevil->position.x)};
			if (distanceBetweenThisAndTarget <= attackRange + webbingDevil->attackRange - 50)
				if (webbingDevil->position.x < position.x)
					return CollisionType::ToTheLeft;
				else
					return CollisionType::ToTheRight;
		}
	}
	return CollisionType::NONE;
};

void Brother::checkAggro(const float& _elapsedSeconds, const float& _designatedPosition) {
	I_Attackable* attackTargetWithinAttackRange{determineAttackTargetWithinAttackRange(AttackTargetDeterminationMode::ValidateForFreeLineOfFire)};
	if (   attackTargetWithinAttackRange != NULL
		&& heCouldAttack())
	{
		if (swingRecoveryCountdown <= 0.0f) {
			// initiate attack
			activeOrder = OrderType::SwingWeapon;
			attackTarget = attackTargetWithinAttackRange;
			swingCountdown = swingSpeed + swingSpeedExtra;
			if (mainHandWeaponOrTool != NULL) {
				if (mainHandWeaponOrTool->type == EquipmentType::Bow) {
					engine->consumeResources(this, ResourceType::Arrows, 1);
					SoundManager::playSound({SoundOrigin::Brother, SoundReason::DrawBow}, engine->getVolume(position) + 750.0f);
				}
			}
		} else {
			activeOrder = OrderType::WaitForWeaponCooldownToWearOff;
			float distanceToTarget{calculateDistance(position, attackTargetWithinAttackRange->position)};
			if (   mainHandWeaponOrTool == NULL
				|| (   mainHandWeaponOrTool->type != EquipmentType::Bow
					&& mainHandWeaponOrTool->type != EquipmentType::MagicStaff))
			{
				float sufficientAttackRangeDistance{(float)(attackRange + attackRangeExtra + attackTargetWithinAttackRange->attackRange)};
				if (distanceToTarget < sufficientAttackRangeDistance) {
					if (position.x - attackTargetWithinAttackRange->position.x > 0)
						move(_elapsedSeconds, (position.x + (sufficientAttackRangeDistance - distanceToTarget)), attackTargetWithinAttackRange);
					else
						move(_elapsedSeconds, (position.x - (sufficientAttackRangeDistance - distanceToTarget)), attackTargetWithinAttackRange);
				}
			} else {
				if (mainHandWeaponOrTool->type == EquipmentType::Bow) {
					if (attackTargetWithinAttackRange->attackableType != AttackableType::Webbing) {
						I_Unit* unit{static_cast<I_Unit*>(attackTargetWithinAttackRange)};
						bool couldPotentiallyKiteMyEnemy{   attackRange + attackRangeExtra > unit->attackRange + unit->attackRangeExtra
														 && unit->position.y > 500.0f}; // Never kite airborn units
						if (couldPotentiallyKiteMyEnemy) {
							float sufficientAttackRangeDistance{(float)(attackRange + attackRangeExtra + attackTargetWithinAttackRange->attackRange)};
							if (distanceToTarget < sufficientAttackRangeDistance) {
								if (position.x - attackTargetWithinAttackRange->position.x > 0.0f) {
									if (!engine->collisionToTheRightDetected(position, Force::MenOfTheOrder))
										move(_elapsedSeconds, (position.x + (sufficientAttackRangeDistance - distanceToTarget)), attackTargetWithinAttackRange);
								} else {
									if (!engine->collisionToTheLeftDetected(position, Force::MenOfTheOrder))
										move(_elapsedSeconds, (position.x - (sufficientAttackRangeDistance - distanceToTarget)), attackTargetWithinAttackRange);
								}
							}
						} else {
							if (position.x != _designatedPosition)
								move(_elapsedSeconds, _designatedPosition, attackTargetWithinAttackRange);
						}
					}
				} else if (mainHandWeaponOrTool->type == EquipmentType::MagicStaff) {
					if (position.x != _designatedPosition)
						move(_elapsedSeconds, _designatedPosition, attackTargetWithinAttackRange);
				}
			}
		}
	} else {
		bool distancingFromThreatWithNoClearLineOfFire{false};
		if (   mainHandWeaponOrTool != NULL
			&& mainHandWeaponOrTool->type == EquipmentType::Bow)
		{
			I_Attackable* nearbyThreat{determineAttackTargetWithinAttackRange(AttackTargetDeterminationMode::AnyEnemyWithinAttackRange)};
			if (nearbyThreat != NULL) {
				float distanceToTarget{std::abs(position.x - nearbyThreat->position.x)};
				float halfOfSufficientAttackRangeDistance{(float)((attackRange + attackRangeExtra + nearbyThreat->attackRange) / 2)};
				if (distanceToTarget < halfOfSufficientAttackRangeDistance) {
					distancingFromThreatWithNoClearLineOfFire = true;
					if (position.x - nearbyThreat->position.x > 0) {
						move(_elapsedSeconds, (position.x + (halfOfSufficientAttackRangeDistance - distanceToTarget)), nearbyThreat);
					} else {
						move(_elapsedSeconds, (position.x - (halfOfSufficientAttackRangeDistance - distanceToTarget)), nearbyThreat);
					}
				}
			}
		}
		if (!distancingFromThreatWithNoClearLineOfFire)
			activeOrder = OrderType::Follow;
	}
};

bool Brother::checkSwitchToBuild() {
	if (   !inParty
		&& validateRoleExecution(BrotherRole::Builder)
		&& (   engine->getWorkshop()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction
			|| engine->getSpellBeadOrb()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction))
	{
		activeOrder = OrderType::ConstructBuilding;
		if (engine->getWorkshop()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction)
			constructionTarget = engine->getWorkshop();
		else if (engine->getSpellBeadOrb()->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction)
			constructionTarget = engine->getSpellBeadOrb();
		return true;
	}
	return false;
};

bool Brother::checkSwitchToWoodCraft() {
	if (   !inParty
		&& validateRoleExecution(BrotherRole::WoodCrafter)
		&& engine->getWorkshop()->craftingDeque.size() > 0
		&& engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTopOrItsEmpty())
	{
		activeOrder = OrderType::CraftItem;
		return true;
	}
	return false;
};

bool Brother::checkSwitchToSpellBeadCraft() {
	if (   !inParty
		&& validateRoleExecution(BrotherRole::SpellBeadCrafter)
		&& engine->getSpellBeadOrb()->craftingDeque.size() > 0
		&& engine->getSpellBeadOrb()->hasEnoughResourcesForCraftingDequeTopOrItsEmpty())
	{
		activeOrder = OrderType::CraftSpellBeads;
		return true;
	}
	return false;
};

void Brother::checkCharge(const float& _seconds, const float& _designatedPosition) {

};

void Brother::checkWeaponSwing(const float& _seconds) {
	if (attackTarget->position.x > position.x)
		facingRight = true;
	else
		facingRight = false;
	if (swingCountdown <= (swingSpeed + swingSpeedExtra) / 3.0f) {
		activeOrder = OrderType::SwingWeaponFinish;
		if (mainHandWeaponOrTool != NULL) {
			if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon)
				SoundManager::playSound({SoundOrigin::Brother, SoundReason::SpearThrust}, engine->getVolume(position));
			else if (   mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon
					 || mainHandWeaponOrTool->type == EquipmentType::Tool)
				SoundManager::playSound({SoundOrigin::Brother, SoundReason::WeaponSwing}, engine->getVolume(position));
		}
	}
	if (   attackTarget != NULL
		&& (   mainHandWeaponOrTool == NULL
		    || mainHandWeaponOrTool->type != EquipmentType::Bow))
	{
		// chase the attack target while swinging
		float distanceBetweenThisAndTarget{std::abs(position.x - attackTarget->position.x)};
		if (distanceBetweenThisAndTarget > attackRange + attackRangeExtra + attackTarget->attackRange)
			move(_seconds, attackTarget->position.x, NULL);
	}
};

void Brother::checkWeaponSwingFinish(const float& _seconds) {
	if (attackTarget->position.x > position.x)
		facingRight = true;
	else
		facingRight = false;
	if (   swingCountdown <= 0.0f
		&& attackTarget->hp > 0)
	{
		activeOrder = OrderType::Follow;
		bool swingSuccess{false};
		if (   mainHandWeaponOrTool != NULL
			&& mainHandWeaponOrTool->type == EquipmentType::MagicStaff)
		{
			swingSuccess = true;
		} else if (getSkillLevel(SkillName::Hitting) >= 100)
			swingSuccess = true;
		else {
			if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Hitting)))
				swingSuccess = true;
			attemptToLearn(SkillName::Hitting);
		}
		if (   !swingSuccess
			&& mainHandWeaponOrTool != NULL
			&& mainHandWeaponOrTool->type == EquipmentType::Bow)
		{
			float yOffset{attackTarget->position.y <= 200.0f ? antiAirbornArcherArrowOriginYOffset : antiGroundArcherArrowOriginYOffset};
			engine->launchArrow(new Arrow(	this,
											{position.x, position.y + yOffset},
											lengthenVector(normalizeVector({attackTarget->position.x - position.x,
													attackTarget->position.y - position.y - yOffset - 90.0f + (45.0f * (float)randomIntFromZeroTo(12))}),
												2000.0f),
											0,
											attackTarget,
											false));
			attemptToLearn(SkillName::Hitting);	// as a reward for wasting an arrow for nothing, the brother learns faster while training with the bow
		}
		if (swingSuccess) {
			int effectiveAttackDamage{attackDamage};
			bool weaponSkillSuccess{false};
			if (   mainHandWeaponOrTool != NULL
				&& mainHandWeaponOrTool->type == EquipmentType::Bow)
			{
				int effectiveAttackDamage{attackDamage};
				if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Archer))) {
					effectiveAttackDamage += attackDamageExtra;
					weaponSkillSuccess = true;
				}
				attemptToLearn(SkillName::Archer);
				float yOffset{attackTarget->position.y <= 200.0f ? antiAirbornArcherArrowOriginYOffset : antiGroundArcherArrowOriginYOffset};
				engine->launchArrow(new Arrow(	this,
												{position.x, position.y + yOffset},
												lengthenVector(normalizeVector({attackTarget->position.x - position.x,
														attackTarget->position.y - position.y - yOffset - 30.0f + (15.0f * (float)randomIntFromZeroTo(4))}),
													3000.0f + static_cast<Bow*>(mainHandWeaponOrTool)->projectileSpeedExtra),
												effectiveAttackDamage,
												attackTarget,
												false));
			} else if (   mainHandWeaponOrTool != NULL
					   && mainHandWeaponOrTool->type == EquipmentType::MagicStaff)
			{
				float distanceBetweenThisAndTarget{calculateDistance(sf::Vector2f{position.x, position.y + antiAirbornArcherArrowOriginYOffset}, sf::Vector2f{attackTarget->position.x, 575.0f})};
				bool throwToTheRight{attackTarget->position.x > position.x ? true : false};
				sf::Vector2f movement{(throwToTheRight ? 1.0f : -1.0f) * 650.0f * distanceBetweenThisAndTarget / 1250.0f, -1000.0f};
				if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Wizard))) {
					effectiveAttackDamage += attackDamageExtra;
					weaponSkillSuccess = true;
				}
				engine->launchSpellOrb(new SpellOrb(Force::MenOfTheOrder, SpellOrbType::GravityFireball, {position.x, position.y + antiAirbornArcherArrowOriginYOffset}, movement, 20.0f, effectiveAttackDamage, NULL, false));
				attemptToLearn(SkillName::Wizard);
			} else {
				if (   mainHandWeaponOrTool != NULL
					&& mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon)
				{
					if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Swordsman))) {
						effectiveAttackDamage += attackDamageExtra;
						weaponSkillSuccess = true;
						SoundManager::playSound({SoundOrigin::Sword, SoundReason::Hit}, engine->getVolume(position));
					}
					attemptToLearn(SkillName::Swordsman);
				} else if (   mainHandWeaponOrTool != NULL
					       && mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon)
				{
					if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Lancer))) {
						effectiveAttackDamage += attackDamageExtra;
						weaponSkillSuccess = true;
					    SoundManager::playSound({SoundOrigin::Spear, SoundReason::Hit}, engine->getVolume(position));
					}
					attemptToLearn(SkillName::Lancer);
				}
				attackTarget->getHurt(effectiveAttackDamage, position);
			}
			if (   mainHandWeaponOrTool != NULL
				&& weaponSkillSuccess)
			{
				mainHandWeaponOrTool->decreaseDurability();
				if (mainHandWeaponOrTool->durability == 0) {
					I_Equipment* brokenMainHand{mainHandWeaponOrTool};
					mainHandWeaponOrTool->brother = NULL;
					unequipMainHandWeaponOrTool();
					engine->notifyAboutBrokenEquipment(&name, brokenMainHand);
				}
				engine->notifyAboutBrotherChange(this, NULL);
				engine->notifyAboutInventoryChange();
			}
		}
		swingRecoveryCountdown = swingRecoverySpeed + swingRecoverySpeedExtra;
		attackTarget = NULL;
	} else if (attackTarget != NULL) {
		float distanceBetweenThisAndTarget{calculateDistance(position, attackTarget->position)};
		if ((int)distanceBetweenThisAndTarget > attackRange + attackRangeExtra + attackTarget->attackRange)
			move(_seconds, attackTarget->position.x, NULL);
		if (attackTarget->hp == 0) {
			if (   activeOrder == OrderType::SwingWeaponFinish
				&& mainHandWeaponOrTool != NULL
				&& mainHandWeaponOrTool->type == EquipmentType::Bow)
			{
				if (inParty)
					engine->refundArrowToParty();
				else
					engine->refundArrowToStockpile();
			}
			attackTarget = NULL;
			activeOrder = OrderType::Follow;
		}
	}
};

void Brother::checkBuildingHammerSwing(const float& _seconds) {
	if (hammerSwingCountdown <= 0.0f) {
		hammerSwingRecoveryCountdown = hammerSwingRecoverySpeed + hammerSwingRecoverySpeedExtra;
		bool hasAHammerEquiped{   mainHandWeaponOrTool != NULL
							   && mainHandWeaponOrTool->type == EquipmentType::Tool
							   && static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType == ToolType::Hammer};
		if (constructionTarget->depositedResourcesForConstruction.at(ResourceType::Wood) >= Atlas::woodNeededPerConstruction) {
			constructionTarget->registerConstructionProgress(getSkillLevel(SkillName::Building) / (hasAHammerEquiped ? 1 : 2));
			attemptToLearn(SkillName::Building);
			if (hasAHammerEquiped) {
				mainHandWeaponOrTool->decreaseDurability();
				if (mainHandWeaponOrTool->durability == 0) {
					engine->notifyAboutBrokenEquipment(&name, mainHandWeaponOrTool);
					mainHandWeaponOrTool->brother = NULL;
					mainHandWeaponOrTool = NULL;
				}
				engine->notifyAboutBrotherChange(this, NULL);
				engine->notifyAboutInventoryChange();
			}
		}
		activeOrder = OrderType::ConstructBuilding;
	}
};

void Brother::checkCraftingHammerSwing(const float& _seconds) {
	if (hammerSwingCountdown <= 0.0f) {
		hammerSwingRecoveryCountdown = hammerSwingRecoverySpeed + hammerSwingRecoverySpeedExtra;
		bool hasAHammerEquiped{   mainHandWeaponOrTool != NULL
							   && mainHandWeaponOrTool->type == EquipmentType::Tool
							   && static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType == ToolType::Hammer};
		if (   engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTopOrItsEmpty()
			&& engine->getWorkshop()->craftingDeque.size() > 0)
		{
			engine->getWorkshop()->registerCraftingProgress(getSkillLevel(SkillName::WoodCrafting) / (hasAHammerEquiped ? 1 : 2));
			attemptToLearn(SkillName::WoodCrafting);
			if (hasAHammerEquiped) {
				mainHandWeaponOrTool->decreaseDurability();
				if (mainHandWeaponOrTool->durability == 0) {
					engine->notifyAboutBrokenEquipment(&name, mainHandWeaponOrTool);
					mainHandWeaponOrTool->brother = NULL;
					mainHandWeaponOrTool = NULL;
				}
				engine->notifyAboutBrotherChange(this, NULL);
				engine->notifyAboutInventoryChange();
			}
		}
		activeOrder = OrderType::CraftItem;
	}
};

void Brother::checkSwingSpellBeadCrafter(const float& _seconds) {
	if (spellBeadCraftingCountdown <= 0.0f) {
		spellBeadCraftingRecoveryCountdown = spellBeadCraftingRecoverySpeed + spellBeadCraftingRecoverySpeedExtra;
		if (   engine->getSpellBeadOrb()->depositedResourcesForCrafting.at(ResourceType::Herbs) >= 100
			&& engine->getSpellBeadOrb()->craftingDeque.size() > 0)
		{
			engine->getSpellBeadOrb()->registerCraftingProgress(getSkillLevel(SkillName::SpellBeadCrafting));
			attemptToLearn(SkillName::SpellBeadCrafting);
		}
		activeOrder = OrderType::CraftSpellBeads;
	}
};

void Brother::checkInitiateHarvest(const float& _designatedPosition) {
	for (unsigned int i{0}; i < engine->getInteractibleDoodads()->size(); i++) {
		InteractibleDoodad* doodad{engine->getInteractibleDoodads()->at(i)};
		if (   std::abs(doodad->position.x - position.x) < 100.0f
			&& doodad->remainingHarvestAmount > 0
			&& position.x == _designatedPosition
			&& checkIfRoleForResourceIsActive(doodad)
			&& (   mainHandWeaponOrTool != NULL
				|| hp > 1)) {
			if (doodad->position.x < position.x)
				facingRight = false;
			else
				facingRight = true;
			harvestTarget = doodad;
			activeOrder = OrderType::Harvest;
			engine->acknowledgeHarvestInitiation(this);
			if (   mainHandWeaponOrTool != NULL
				&& mainHandWeaponOrTool->type == EquipmentType::Tool
				&& Atlas::toolTypeFitsResourceType(static_cast<I_Tool*>(mainHandWeaponOrTool)->toolType, doodad->resourceType))
				harvestCountdown = (harvestSpeed + harvestSpeedExtra) / 2.0f;
			else
				harvestCountdown = harvestSpeed + harvestSpeedExtra;
		}
	}
};

void Brother::checkOngoingConstruction(const float& _seconds) {
	if (   hp > 0
		&& hammerSwingRecoveryCountdown <= 0.0f)
	{
		if (position.x != constructionTarget->position.x + 50.0f)
			move(_seconds, constructionTarget->position.x + 50.0f, NULL);
		else {
			if (   !inParty
				&& validateRoleExecution(BrotherRole::Builder)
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

void Brother::checkOngoingCrafting(const float& _seconds) {
	if (   hp > 0
		&& hammerSwingRecoveryCountdown <= 0.0f)
	{
		if (position.x != engine->getWorkshop()->position.x - 50.0f)
			move(_seconds, engine->getWorkshop()->position.x - 50.0f, NULL);
		else {
			if (   !inParty
				&& validateRoleExecution(BrotherRole::WoodCrafter)
				&& engine->getWorkshop()->craftingDeque.size() > 0
				&& engine->getWorkshop()->hasEnoughResourcesForCraftingDequeTopOrItsEmpty())
			{
				activeOrder = OrderType::SwingCraftingHammer;
				hammerSwingCountdown = hammerSwingSpeed + hammerSwingSpeedExtra;
			} else {
				activeOrder = OrderType::Rest;
			}
		}
	}
};

void Brother::checkOngoingSpellBeadCrafting(const float& _seconds) {
	if (   hp > 0
		&& spellBeadCraftingRecoveryCountdown <= 0.0f)
	{
		if (position.x != engine->getSpellBeadOrb()->position.x - 50.0f)
			move(_seconds, engine->getSpellBeadOrb()->position.x - 50.0f, NULL);
		else {
			if (   !inParty
				&& validateRoleExecution(BrotherRole::SpellBeadCrafter)
				&& engine->getSpellBeadOrb()->craftingDeque.size() > 0
				&& engine->getSpellBeadOrb()->hasEnoughResourcesForCraftingDequeTopOrItsEmpty())
			{
				activeOrder = OrderType::SwingSpellBeadCrafter;
				spellBeadCraftingCountdown = spellBeadCraftingSpeed + spellBeadCraftingSpeedExtra;
			} else
				activeOrder = OrderType::Rest;
		}
	}
};

void Brother::checkOngoingHarvest() {
	if (   hp > 0
		&& harvestCountdown <= 0.0f) {
		// harvest complete
		engine->acknowledgeHarvest(harvestTarget, determineHarvestAmount());
		if (mainHandWeaponOrTool != NULL) {
			mainHandWeaponOrTool->decreaseDurability();
			if (mainHandWeaponOrTool->durability == 0) {
				engine->notifyAboutBrokenEquipment(&name, mainHandWeaponOrTool);
				mainHandWeaponOrTool->brother = NULL;
				mainHandWeaponOrTool = NULL;
			}
			engine->notifyAboutBrotherChange(this, NULL);
			engine->notifyAboutInventoryChange();
		} else {
			if (hp > 1)
				hp--;
			SoundManager::playSound({SoundOrigin::Brother, SoundReason::Hurt}, engine->getVolume(position));
		}
		harvestTarget = NULL;
		activeOrder = OrderType::Follow;
	}
};

I_Attackable* Brother::determineAttackTargetWithinAttackRange(const AttackTargetDeterminationMode& _mode) {
	I_Attackable* attackTargetWithinAttackRange{NULL};
	for (std::vector<WebbingDevil*>::iterator	it{engine->getEightLeggedDevils()	->begin()}; it != engine->getEightLeggedDevils()->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	for (std::vector<CursingDevil*>::iterator	it{engine->getCursingDevils()		->begin()}; it != engine->getCursingDevils()	->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	for (std::vector<WebbingDevil*>::iterator	it{engine->getWebbingDevils()		->begin()}; it != engine->getWebbingDevils()	->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	for (std::vector<Goblin*>::iterator			it{engine->getGoblins()				->begin()}; it != engine->getGoblins()			->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	for (std::vector<GoblinMage*>::iterator		it{engine->getGoblinMages()			->begin()}; it != engine->getGoblinMages()		->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	for (std::vector<Webbing*>::iterator		it{engine->getWebbings()			->begin()}; it != engine->getWebbings()			->end() && attackTargetWithinAttackRange == NULL; it++)
		if (validateAttackable(*it, _mode))
			return *it;
	return attackTargetWithinAttackRange;
};

bool Brother::validateAttackable(I_Attackable* _attackableUnit, const AttackTargetDeterminationMode& _mode) {
	if (   _attackableUnit->hp > 0
		&& (   _attackableUnit->attackableType == AttackableType::Webbing
		    || static_cast<I_Unit*>(_attackableUnit)->activeOrder != OrderType::Spawn)
		&& (int)calculateDistance(position, _attackableUnit->position) <= attackRange + attackRangeExtra + _attackableUnit->attackRange)
	{
		if (   mainHandWeaponOrTool == NULL
			|| mainHandWeaponOrTool->type != EquipmentType::Bow)
			return true;
		else if (   (   _mode == AttackTargetDeterminationMode::ValidateForFreeLineOfFire
				     && theLineOfFireIsClear(_attackableUnit))
				 || _mode == AttackTargetDeterminationMode::AnyEnemyWithinAttackRange)
			return true;
	}
	return false;
};

bool Brother::theLineOfFireIsClear(I_Attackable* _target) {
	for (unsigned int i{0}; i < engine->getBrothers()->size(); i++) {
		if (theOtherBrotherIsInLineOfFire(_target, engine->getBrothers()->at(i)))
			return false;
	}
	return true;
};

bool Brother::theOtherBrotherIsInLineOfFire(I_Attackable* _target, Brother* _brother) {
	if (_brother == this)
		return false;
	if (_brother->webbed)
		return false;
	if (_brother->hp == 0)
		return false;
	if (_brother->inParty != inParty)
		return false;
	float yOffset{_target->position.y <= 200.0f ? antiAirbornArcherArrowOriginYOffset : antiGroundArcherArrowOriginYOffset};
	Line lineOfFire{position.x, position.y + yOffset, _target->position.x, _target->position.y};
	return lineOfFire.distanceTo(_brother->position.x, _brother->position.y) < 130.0f;
};

int Brother::determineHarvestAmount() {
	int harvestSkillLevel{0};
	if (   harvestTarget->resourceType == ResourceType::Wood
		|| harvestTarget->resourceType == ResourceType::ShadeWood)
		harvestSkillLevel = getSkillLevel(SkillName::HarvestWood);
	else
		harvestSkillLevel = getSkillLevel(SkillName::HarvestHerbs);
	int harvestAmount{harvestSkillLevel};
	bool unfittingTool{true};
	if (mainHandWeaponOrTool != NULL)
		if (mainHandWeaponOrTool->type == EquipmentType::Tool) {
			I_Tool* tool{static_cast<I_Tool*>(mainHandWeaponOrTool)};
			if (Atlas::toolTypeFitsResourceType(tool->toolType, harvestTarget->resourceType))
				unfittingTool = false;
		}
	if (unfittingTool) {
		harvestAmount = harvestAmount / 2;
		if (harvestAmount > 20)
			harvestAmount = 20;
	}
	if (harvestSkillLevel < 100)
		if (   harvestTarget->resourceType == ResourceType::Wood
			|| harvestTarget->resourceType == ResourceType::ShadeWood)
			attemptToLearn(SkillName::HarvestWood);
		else
			attemptToLearn(SkillName::HarvestHerbs);
	return harvestAmount;
};

void Brother::getHurt(const int& _amount, const sf::Vector2f& _attackerPosition) {
	if (hp > 0) {
		bool attackBlocked{false};
		int damage(_amount);
		if (   shield != NULL
			&& blockCooldown <= 0.0f
			&& activeOrder != OrderType::Harvest
			&& (   (   _attackerPosition.x <  position.x
			        && !facingRight)
				|| (   _attackerPosition.x >= position.x
					&& facingRight)))
		{
			if (getSkillLevel(SkillName::Blocking) >= 100)
				attackBlocked = true;
			else {
				if (Atlas::rollChanceToSucceed(getSkillLevel(SkillName::Blocking)))
					attackBlocked = true;
				attemptToLearn(SkillName::Blocking);
			}
			blockCooldown = blockSpeed + blockSpeedExtra;
			if (attackBlocked) {
				SoundManager::playSound({SoundOrigin::WoodenShield, SoundReason::Block}, engine->getVolume(position));
				damage -= shield->blockValue;
				if (damage < 0)
					damage = 0;
				shield->decreaseDurability();
				if (shield->durability == 0) {
					Shield* brokenShield{shield};
					shield->brother = NULL;
					unequipShield();
					engine->notifyAboutBrokenEquipment(&name, brokenShield);
				}
				engine->notifyAboutBrotherChange(this, NULL);
				engine->notifyAboutInventoryChange();
			}
		}
		hp -= damage;
		if (hp < 0)
			hp = 0;
		if (   !attackBlocked
			&& damage > 0)
			SoundManager::playSound({SoundOrigin::Brother, SoundReason::Hurt}, engine->getVolume(position) + 500.0f);
		if (   hp     > 0
			&& damage > 0) {
			attemptToLearn(SkillName::Toughness);
		}
		if (hp == 0)
			die();
	}
};

void Brother::getHealed(const int& _amount) {
	if (   hp > 0
		&& hp < maxHp) {
		hp += _amount;
		if (hp > maxHp)
			hp = maxHp;
		SoundManager::playSound({SoundOrigin::SpellOrb, SoundReason::Heal}, engine->getVolume(position));
	}
};

bool Brother::containsMouseAt(const sf::Vector2i& _mousePosition) {
    float yOffset{0.0f};
    if (!inParty) {
        if (   activeOrder == OrderType::SwingBuildingHammer
				 || activeOrder == OrderType::SwingCraftingHammer
                 || activeOrder == OrderType::SwingSpellBeadCrafter)
            yOffset = -550.0f;
        else if (activeOrder == OrderType::ConstructBuilding) {
            float brothersDistanceToBuilding{std::abs(constructionTarget->position.x + 50.0f - position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        } else if (activeOrder == OrderType::CraftItem) {
            float brothersDistanceToBuilding{std::abs(engine->getWorkshop()->position.x - 50.0f - position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        } else if (activeOrder == OrderType::CraftSpellBeads) {
            float brothersDistanceToBuilding{std::abs(engine->getSpellBeadOrb()->position.x - 50.0f - position.x)};
            yOffset = -550.0f + (brothersDistanceToBuilding > 150.0f ? 150.0f : brothersDistanceToBuilding);
        }
    }
	return calculateDistance({position.x, position.y + yOffset}, _mousePosition) < 145.0f;
};

void Brother::improveSkillExperience(const SkillName& _skillName, const int& _experience) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		if (it->second.second < 100)
			it->second.first += _experience;
	} else
		skills.insert({_skillName, {_experience, 0}});
	if (skills.at(_skillName).first >= 10000) {
		skills.at(_skillName).first -= 10000;
		improveSkillLevel(_skillName, 1);
	}
};

void Brother::improveSkillLevel(const SkillName& _skillName, const int& _level) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		if (it->second.second < 100) {
			it->second.second += _level;
			if (it->second.second > 100)
				it->second.second = 100;
		}
	} else
		skills.insert({_skillName, {0, _level}});
	if (   _skillName == SkillName::Toughness
		&& skills.at(SkillName::Toughness).second % 10 == 0)
		maxHp++;
	engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + " improved in " + convertSkillNameToString(_skillName) + " to " + std::to_string(skills.at(_skillName).second), &Atlas::pleasentNotificationTextFillColor));
};

void Brother::reduceSkill(const SkillName& _skillName, const int& _level) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		int oldSkillLevel{it->second.second};
		it->second.second -= _level;
		if (it->second.second < 0)
			it->second.second = 0;
		int newSkillLevel{it->second.second};
		int deltaInSkillLevel{std::abs(oldSkillLevel - newSkillLevel)};
		if (deltaInSkillLevel > 0) {
			engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + "'s skill " + convertSkillNameToString(_skillName) + " reduced from " + std::to_string(oldSkillLevel) + " to " + std::to_string(newSkillLevel), &Atlas::unpleasentNotificationTextFillColor));
		}
		if (   _skillName == SkillName::Toughness
			&& oldSkillLevel / 10 > newSkillLevel / 10)
		{
			maxHp--;
		}
	}
};

int Brother::getExperiencePoints(const SkillName& _skillName) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		return it->second.first;
	}
	return 0;
};

int Brother::getSkillLevel(const SkillName& _skillName) {
	auto it = skills.find(_skillName);
	if (it != skills.end()) {
		return it->second.second;
	}
	return 0;
};

bool Brother::checkIfRoleForResourceIsActive(InteractibleDoodad* _doodad) {
	switch (_doodad->resourceType) {
		case ResourceType::Herbs:
		case ResourceType::SpiderSilk:
			return validateRoleExecution(BrotherRole::HerbHarvester);
		case ResourceType::ShadeWood:
		case ResourceType::Wood:
			return validateRoleExecution(BrotherRole::WoodHarvester);
		default:
			std::cout << "ERROR in Brother.cpp -> Brother::checkIfRoleForResourceIsActive on line #" << __LINE__ << ". Unknown resourceType." << std::endl;
			break;
	};
	return false;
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
	if (mainHandWeaponOrTool->type == EquipmentType::Bow) {
		Bow* bow{static_cast<Bow*>(mainHandWeaponOrTool)};
		attackRangeExtra += bow->attackRangeExtra;
		attackDamageExtra += bow->attackDamageExtra;
		swingSpeedExtra += bow->swingSpeedExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::MagicStaff) {
		FireStaff* fireStaff{static_cast<FireStaff*>(mainHandWeaponOrTool)};
		attackRangeExtra += fireStaff->attackRangeExtra;
		attackDamageExtra += fireStaff->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
		Spear* spear{static_cast<Spear*>(mainHandWeaponOrTool)};
		attackRangeExtra += spear->attackRangeExtra;
		attackDamageExtra += spear->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
		Sword* sword{static_cast<Sword*>(mainHandWeaponOrTool)};
		attackDamageExtra += sword->attackDamageExtra;
	}
	if (   mainHandWeaponOrTool->twoHander
		&& shield != NULL)
		engine->divorce(this, shield);
};

void Brother::unequipMainHandWeaponOrTool() {
	if (mainHandWeaponOrTool->type == EquipmentType::Bow) {
		Bow* bow{static_cast<Bow*>(mainHandWeaponOrTool)};
		attackRangeExtra -= bow->attackRangeExtra;
		attackDamageExtra -= bow->attackDamageExtra;
		swingSpeedExtra -= bow->swingSpeedExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::MagicStaff) {
		FireStaff* fireStaff{static_cast<FireStaff*>(mainHandWeaponOrTool)};
		attackRangeExtra -= fireStaff->attackRangeExtra;
		attackDamageExtra -= fireStaff->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::LongRangeMeleeWeapon) {
		Spear* spear{static_cast<Spear*>(mainHandWeaponOrTool)};
		attackRangeExtra -= spear->attackRangeExtra;
		attackDamageExtra -= spear->attackDamageExtra;
	} else if (mainHandWeaponOrTool->type == EquipmentType::ShortRangeMeleeWeapon) {
		Sword* sword{static_cast<Sword*>(mainHandWeaponOrTool)};
		attackDamageExtra -= sword->attackDamageExtra;
	}
	mainHandWeaponOrTool = NULL;
};

bool Brother::heCouldAttack() {
	if (mainHandWeaponOrTool == NULL)
		return true;
	if (mainHandWeaponOrTool->type != EquipmentType::Bow)
		return true;
	if (engine->gotAnArrowForAnArcherToShoot(this))
		return true;
	return false;
};

void Brother::die() {
	hp = 0;
	reduceSkill(SkillName::Archer, 2);
	reduceSkill(SkillName::Blocking, 2);
	reduceSkill(SkillName::Building, 2);
	reduceSkill(SkillName::HarvestHerbs, 2);
	reduceSkill(SkillName::HarvestWood, 2);
	reduceSkill(SkillName::Hitting, 2);
	reduceSkill(SkillName::SpellBeadCrafting, 2);
	reduceSkill(SkillName::Toughness, 2);
	reduceSkill(SkillName::WoodCrafting, 2);
	engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + " was incapacitated.", &Atlas::unpleasentNotificationTextFillColor));
};

void Brother::attemptToLearn(const SkillName& _skillName) {
	switch (engine->getLearningSetting()) {
		case LearningSetting::Random:
			if (Atlas::rollChanceToImprove(getSkillLevel(_skillName)))
				improveSkillLevel(_skillName, 1);
			break;
		case LearningSetting::Incremental:
			improveSkillExperience(_skillName, Atlas::calculateExperiencePointGainForSkill(getSkillLevel(_skillName)));
			break;
		default:
			std::cout << "ERROR in Brother.cpp->Brother::attemptToLearn on line #" << __LINE__ << ". Unknown learningType." << std::endl;
			break;
	}
};

void Brother::getWebbed() {
	activeOrder = OrderType::Follow;
	webbed = true;
};

bool Brother::validateRoleExecution(const BrotherRole& _role) {
	return roles.at(_role).first
		&& (   roles.at(_role).second
			|| Atlas::equipmentFitsBrotherRole(mainHandWeaponOrTool, _role));
};

void Brother::executeAutoEquip() {
	if (   engine->getCurrentLocation() == TravelLocation::Campsite
		|| !inParty)
	{
		if (   mainHandWeaponOrTool == NULL
			&& autoEquipMainHand != EquipmentType::NONE)
		{
			for (unsigned int i{0}; i < engine->getInventory()->size() && mainHandWeaponOrTool == NULL; i++) {
				I_Equipment* equipment{engine->getInventory()->at(i)};
				if (   equipment->brother == NULL
					&& equipment->type == autoEquipMainHand
					&& (   equipment->type != EquipmentType::Tool
					    || static_cast<I_Tool*>(equipment)->toolType == autoEquipToolType))
				{
					equipMainHandWeaponOrTool(equipment);
					equipment->brother = this;
					std::string notificationMainHandDescriptor{""};
					if (   equipment->type == EquipmentType::Bow
						|| equipment->type == EquipmentType::ShortRangeMeleeWeapon
						|| equipment->type == EquipmentType::LongRangeMeleeWeapon)
						notificationMainHandDescriptor = convertEquipmentTypeToString(equipment->type);
					else if (equipment->type == EquipmentType::Tool)
						notificationMainHandDescriptor = convertToolTypeToString(static_cast<I_Tool*>(equipment)->toolType);
					engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + " autoequipped a " + notificationMainHandDescriptor + ".", &Atlas::buttonTextColor));
					engine->notifyAboutInventoryChange();
				}
			}
		}
		if (   shield == NULL
			&& (   mainHandWeaponOrTool == NULL
				|| !mainHandWeaponOrTool->twoHander)
			&& autoEquipShield != EquipmentType::NONE) {
			for (unsigned int i{0}; i < engine->getInventory()->size() && shield == NULL; i++) {
				I_Equipment* equipment{engine->getInventory()->at(i)};
				if (   equipment->brother == NULL
					&& equipment->type == autoEquipShield
					&& (   equipment->type == EquipmentType::Buckler
						|| equipment->type == EquipmentType::TowerShield))
				{
					equipShield(static_cast<Shield*>(equipment));
					equipment->brother = this;
					engine->notifyAboutBrotherChange(this, new Notification("Brother " + name + " autoequipped a " + convertEquipmentTypeToString(equipment->type), &Atlas::buttonTextColor));
					engine->notifyAboutInventoryChange();
				}
			}
		}
	}
};