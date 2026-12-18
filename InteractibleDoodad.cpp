#pragma once
#include "InteractibleDoodad.hpp"

InteractibleDoodad::InteractibleDoodad(
	const sf::Vector2f& _position,
	const InteractibleDoodadType& _interactibleDoodadType,
	const int& _remainingHarvestAmount)
	:	position(_position),
		interactibleDoodadType(_interactibleDoodadType),
		remainingHarvestAmount(_remainingHarvestAmount)
{
	switch (interactibleDoodadType) {
		case InteractibleDoodadType::Bush:
			resourceType = ResourceType::Herbs;
			break;
		case InteractibleDoodadType::ShadeLog:
			resourceType = ResourceType::ShadeWood;
			break;
		case InteractibleDoodadType::WebbedTree:
			resourceType = ResourceType::SpiderSilk;
			break;
		default:
		case InteractibleDoodadType::Log:
			resourceType = ResourceType::Wood;
			break;
	}
};

InteractibleDoodad::InteractibleDoodad(
	const sf::Vector2f& _position,
	const InteractibleDoodadType& _interactibleDoodadType,
	const ResourceType& _resourceType,
	const int& _remainingHarvestAmount)
	:	position(_position),
		interactibleDoodadType(_interactibleDoodadType),
		resourceType(_resourceType),
		remainingHarvestAmount(_remainingHarvestAmount)
{

};