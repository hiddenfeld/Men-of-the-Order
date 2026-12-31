#pragma once

#include <iostream>
#include <string>
#include "AttackableType.hpp"
#include "BrotherRole.hpp"
#include "BuffType.hpp"
#include "BuildingType.hpp"
#include "EquipmentType.hpp"
#include "InteractibleDoodadType.hpp"
#include "ItemName.hpp"
#include "OrderType.hpp"
#include "ResourceType.hpp"
#include "SkillName.hpp"
#include "ToolType.hpp"
#include "TravelLocation.hpp"

inline std::string convertInteractibleDoodadTypeToString(const InteractibleDoodadType& _idt) {
	switch (_idt) {
		case InteractibleDoodadType::Bush:
			return "Bush";
		case InteractibleDoodadType::Log:
			return "Log";
		case InteractibleDoodadType::ShadeLog:
			return "Shade log";
		case InteractibleDoodadType::WebbedTree:
			return "Webbed tree";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertInteractibleDoodadTypeToString on line #" << __LINE__ << ". Unknown InteractibleDoodadType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertResourceTypeToString(const ResourceType& _rt) {
	switch (_rt) {
		case ResourceType::Arrows:
			return "Arrows";
		case ResourceType::Herbs:
			return "Herbs";
		case ResourceType::ShadeWood:
			return "Shade wood";
		case ResourceType::SpellBeads:
			return "Spell beads";
		case ResourceType::SpiderSilk:
			return "Spider silk";
		case ResourceType::Wood:
			return "Wood";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertResourceTypeToString on line #" << __LINE__ << ". Unknown ResourceType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertBrotherRoleToString(const BrotherRole& _br) {
	switch (_br) {
		case BrotherRole::NONE:
			return "None";
		case BrotherRole::Builder:
			return "Builder";
		case BrotherRole::HerbHarvester:
			return "Herbs harvester";
		case BrotherRole::WoodCrafter:
			return "Wood crafter";
		case BrotherRole::WoodHarvester:
			return "Wood harvester";
		case BrotherRole::SpellBeadCrafter:
			return "Spell bead crafter";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertBrotherRoleToString on line #" << __LINE__ << ". Unknown BrotherRole." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertEquipmentTypeToString(const EquipmentType& _et) {
	switch (_et) {
		case EquipmentType::NONE:
			return "None";
		case EquipmentType::Bow:
			return "Bow";
		case EquipmentType::Buckler:
			return "Buckler";
		case EquipmentType::MagicStaff:
			return "Magic staff";
		case EquipmentType::LongRangeMeleeWeapon:
			return "Long range melee weapon";
		case EquipmentType::ShortRangeMeleeWeapon:
			return "Short range melee weapon";
		case EquipmentType::Tool:
			return "Tool";
		case EquipmentType::TowerShield:
			return "Tower shield";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertEquipmentTypeToString on line #" << __LINE__ << ". Unknown EquipmentType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertEquipmentTypeToShortString(const EquipmentType& _et) {
	switch (_et) {
		case EquipmentType::NONE:
			return "None";
		case EquipmentType::Bow:
			return "Bow";
		case EquipmentType::Buckler:
			return "Buckler";
		case EquipmentType::MagicStaff:
			return "Magic staff";
		case EquipmentType::LongRangeMeleeWeapon:
			return "Spear";
		case EquipmentType::ShortRangeMeleeWeapon:
			return "Sword";
		case EquipmentType::Tool:
			return "Tool";
		case EquipmentType::TowerShield:
			return "Tower shield";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertEquipmentTypeToShortString on line #" << __LINE__ << ". Unknown EquipmentType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertToolTypeToString(const ToolType& _tt) {
	switch (_tt) {
		case ToolType::Hammer:
			return "Hammer";
		case ToolType::Hatchet:
			return "Hatchet";
		case ToolType::Sickle:
			return "Sickle";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertToolTypeToString on line #" << __LINE__ << ". Unknown ToolType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertSkillNameToString(const SkillName& _sn) {
	switch (_sn) {
		case SkillName::Archer:
			return "Archer";
		case SkillName::Blocking:
			return "Blocking";
		case SkillName::Building:
			return "Building";
		case SkillName::HarvestHerbs:
			return "Harvesting herbs";
		case SkillName::HarvestWood:
			return "Harvesting wood";
		case SkillName::Hitting:
			return "Hitting";
		case SkillName::Lancer:
			return "Lancer";
		case SkillName::Toughness:
			return "Toughness";
		case SkillName::SpellBeadCrafting:
			return "Spell bead crafting";
		case SkillName::Swordsman:
			return "Swordsman";
		case SkillName::Wizard:
			return "Wizard";
		case SkillName::WoodCrafting:
			return "Wood crafting";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertSkillNameToString on line #" << __LINE__ << ". Unknown SkillName." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertItemNameToString(const ItemName& _in) {
	switch (_in) {
		case ItemName::NONE:
			return "None";
		case ItemName::Arrows:
			return "Arrows";
		case ItemName::FireStaff:
			return "Fire staff";
		case ItemName::ShadewoodLongBow:
			return "Shadewood long bow";
		case ItemName::ShadewoodShortBow:
			return "Shadewood short bow";
		case ItemName::SpellBeads:
			return "Spell beads";
		case ItemName::WoodenHammer:
			return "Wooden hammer";
		case ItemName::WoodenHatchet:
			return "Wooden hatchet";
		case ItemName::WoodenBuckler:
			return "Wooden buckler";
		case ItemName::WoodenSickle:
			return "Wooden sickle";
		case ItemName::WoodenSpear:
			return "Wooden spear";
		case ItemName::WoodenSword:
			return "Wooden sword";
		case ItemName::WoodenTowerShield:
			return "Wooden tower shield";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertItemNameToString on line #" << __LINE__ << ". Unknown ItemName." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertBuildingTypeToString(const BuildingType& _bt) {
	switch (_bt) {
		case BuildingType::NONE:
			return "None";
		case BuildingType::SpellBeadOrb:
			return "Spell bead orb";
		case BuildingType::Workshop:
			return "Workshop";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertBuildingTypeToString on line #" << __LINE__ << ". Unknown BuildingType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertOrderTypeToString(const OrderType& _ot) {
	switch (_ot) {
		case OrderType::NONE:
			return "None";
		case OrderType::Charge:
			return "Charge";
		case OrderType::ConstructBuilding:
			return "Construct building";
		case OrderType::CraftItem:
			return "Craft item";
		case OrderType::CraftSpellBeads:
			return "Craft spell beads";
		case OrderType::Follow:
			return "Follow";
		case OrderType::Harvest:
			return "Harvest";
		case OrderType::Kite:
			return "Kite";
		case OrderType::Patrol:
			return "Patrol";
		case OrderType::Rest:
			return "Rest";
		case OrderType::SwingBuildingHammer:
			return "Swing building hammer";
		case OrderType::SwingCraftingHammer:
			return "Swing crafting hammer";
		case OrderType::SwingSpellBeadCrafter:
			return "Swing spell bead crafter";
		case OrderType::SwingWeapon:
			return "Swing weapon";
		case OrderType::SwingWeaponFinish:
			return "Swing weapon finish";
		case OrderType::WaitForWeaponCooldownToWearOff:
			return "Wait for weapon cooldown to wear off";
		case OrderType::Swerve:
			return "Swerve";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertOrderTypeToString on line #" << __LINE__ << ". Unknown OrderType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertAttackableTypeToString(const AttackableType& _at) {
	switch (_at) {
		case AttackableType::Brother:
			return "Brother";
		case AttackableType::Goblin:
			return "Goblin";
		case AttackableType::GoblinMage:
			return "Goblin mage";
		case AttackableType::Webbing:
			return "Webbing";
		case AttackableType::WebbingDevil:
			return "Webbing devil";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertAttackableTypeToString on line #" << __LINE__ << ". Unknown AttackableType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertBuffTypeToString(const BuffType& _bt) {
	switch (_bt) {
		case BuffType::Slow:
			return "Slow";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertBuffTypeToString on line #" << __LINE__ << ". Unknown BuffType." << std::endl;
			break;
	}
	return "<NULL>";
};

inline std::string convertTravelLocationToString(const TravelLocation& _tl) {
	switch (_tl) {
		case TravelLocation::Campsite:
			return "Campsite";
		case TravelLocation::Woods:
			return "Serene clearing";
		case TravelLocation::HardWoods:
			return "Duskwood";
		case TravelLocation::WebbyWoods:
			return "Wetlands";
		case TravelLocation::HardWebbyWoods:
			return "Haunted grove";
		case TravelLocation::Mountains:
			return "Barren hills";
		case TravelLocation::HardMountains:
			return "Red canyon";
		default:
			std::cout << "ERROR in EnumsToStringUtility.cpp::convertTravelLocationToString on line #" << __LINE__ << ". Unknown TravelLocation." << std::endl;
			break;
	}
	return "<NULL>";
};