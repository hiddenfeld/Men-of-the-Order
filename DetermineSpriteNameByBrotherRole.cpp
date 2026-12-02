#pragma once
#include <iostream>
#include "SpriteName.hpp"
#include "BrotherRole.hpp"

inline SpriteName determineSpriteNameByBrotherRole(const BrotherRole& _role) {
	switch (_role) {
		case BrotherRole::None:
			return SpriteName::Protector;
		case BrotherRole::Builder:
			return SpriteName::Harvester;
		case BrotherRole::WoodHarvester:
			return SpriteName::Harvester;
		case BrotherRole::HerbHarvester:
			return SpriteName::Harvester;
		default:
			std::cout << "ERROR in determineSpriteNameByBrotherRole.cpp::determineSpriteNameByBrotherRole on line #"
				      << __LINE__ << ". Unknown BrotherRole." << std::endl;
			break;
	}
	return SpriteName::Tree;
};