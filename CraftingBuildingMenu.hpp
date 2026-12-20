#pragma once
#include "Menu.hpp"
#include "BuildingType.hpp"

struct CraftingBuildingMenu : public Menu {
	std::vector<InventoryCard*> secondaryInventoryCards;
	int additionalUnrenderedCraftingProcessesInDeque{0};

	CraftingBuildingMenu(const sf::Font&);

	void draw(sf::RenderWindow*, Button*, ArrowHead*);
	void realignAccordingToView(const sf::View&);
	void realignAccordingToViewCenter(const sf::View&);
    void realignAccordingToViewTop(const sf::View&);
	void refreshArrowHeadControls(const int&, const BuildingType&);
};