#pragma once
#include "SFML/Graphics.hpp"
#include "ResourceType.hpp"

struct ResourceIcon {
	ResourceType resourceType;
	sf::Vector2f position;
	float width;
	float height;
	sf::Sprite* sprite;

	ResourceIcon(const ResourceType&, const sf::Vector2f&, const float&, const float&, sf::Sprite*);

	bool containsMouseAt(const sf::Vector2i&);
	void draw(sf::RenderWindow*);
	void setPosition(const sf::Vector2f);
};