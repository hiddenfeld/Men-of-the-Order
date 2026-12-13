#pragma once
#include "SFML/Graphics.hpp"
#include "InteractibleDoodadType.hpp"
#include "ResourceType.hpp"

struct InteractibleDoodad {
	sf::Vector2f position;
	InteractibleDoodadType interactibleDoodadType;
	ResourceType resourceType;
	int remainingHarvestAmount;

	InteractibleDoodad(const sf::Vector2f&, const InteractibleDoodadType&, const int&);
	InteractibleDoodad(const sf::Vector2f&, const InteractibleDoodadType&, const ResourceType&, const int&);
};