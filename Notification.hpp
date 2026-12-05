#pragma once
#include "SFML/Graphics.hpp"
#include <string>

struct Notification {
	sf::Vector2f position;
	std::string text;
	float age{0.0f};
	sf::Color* textFillColor;

	Notification(const std::string&, sf::Color*);
	Notification(const sf::Vector2f&, const std::string&, sf::Color*);

	void update(const float&);
};