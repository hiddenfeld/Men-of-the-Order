#pragma once
#include "Menu.hpp"
#include "Brother.hpp"

struct BrotherMenu : public Menu {
	Brother* brother{NULL};

	BrotherMenu(const sf::Font&);
};