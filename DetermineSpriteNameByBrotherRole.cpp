#pragma once
#include <iostream>
#include "SpriteName.hpp"
#include "BrotherRole.hpp"

inline SpriteName determineSpriteNameByBrotherRole(const BrotherRole& _role) {
	switch (_role) {
		case BrotherRole::Protector:
			return SpriteName::Protector;
		case BrotherRole::Harvester:
			return SpriteName::Harvester;
		default:
			std::cout << "ERROR in determineSpriteNameByBrotherRole.cpp::determineSpriteNameByBrotherRole on line #"
				      << __LINE__ << ". Unknown BrotherRole." << std::endl;
			break;
	}
	return SpriteName::Tree;
};