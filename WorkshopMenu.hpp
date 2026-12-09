#pragma once
#include "Menu.hpp"

struct CraftingBuildingMenu : public Menu {
	std::vector<InventoryCard*> secondaryInventoryCards;
	int additionalUnrenderedCraftingProcessesInDeque{0};

	void draw(sf::RenderWindow*, Button*, ArrowHead*);
	void realignAccordingToView(const sf::View&);
	void realignAccordingToViewCenter(const sf::View&);
    void realignAccordingToViewTop(const sf::View&);
};