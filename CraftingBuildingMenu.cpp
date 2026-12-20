#include "CraftingBuildingMenu.hpp"

CraftingBuildingMenu::CraftingBuildingMenu(const sf::Font& _font)
    :   Menu(_font)
{

};

void CraftingBuildingMenu::draw(sf::RenderWindow* _window, Button* _buttonUnderMouse, ArrowHead* _arrowHeadUnderMouse) {
	Menu::draw(_window, _buttonUnderMouse, _arrowHeadUnderMouse);
	for (unsigned int i{0}; i < secondaryInventoryCards.size(); i++) {
		secondaryInventoryCards.at(i)->draw(_window, &linesTempText, this);
	}
    linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin, rectangle.getPosition().y + 660.0f});
    linesTempText.setString("Crafting");
    _window->draw(linesTempText);
    linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin, rectangle.getPosition().y + 690.0f});
    linesTempText.setString("queue:");
    _window->draw(linesTempText);
    linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin, rectangle.getPosition().y + 795.0f});
    linesTempText.setString("Progress:");
    _window->draw(linesTempText);
    if (additionalUnrenderedCraftingProcessesInDeque > 0) {
        linesTempText.setPosition({rectangle.getPosition().x + leftContentMargin + 1100.0f, rectangle.getPosition().y + 677.0f});
        linesTempText.setString("+ " + std::to_string(additionalUnrenderedCraftingProcessesInDeque));
        _window->draw(linesTempText);
    }
};

void CraftingBuildingMenu::realignAccordingToView(const sf::View& _view) {
	if (alignmentType == MenuAlignmentType::Central)
		realignAccordingToViewCenter(_view);
	if (alignmentType == MenuAlignmentType::Top)
		realignAccordingToViewTop(_view);
};

void CraftingBuildingMenu::realignAccordingToViewCenter(const sf::View& _view) {
    Menu::realignAccordingToViewCenter(_view);
    float temp{topInventoryCardMargin};
    float temp2{inventoryCardGapWidth};
    float temp3{leftInventoryCardMargin};
    topInventoryCardMargin = 620.0f;
    inventoryCardGapWidth = 60.0f;
    secondaryInventoryCards.at(0)->realignAccordingToMenuRectangle(&rectangle, 0, this);
    topInventoryCardMargin = 634.0f;
    inventoryCardGapWidth = 30.0f;
    leftInventoryCardMargin = leftInventoryCardMargin + 20.0f;
    for (unsigned int i{1}; i < secondaryInventoryCards.size(); i++)
        secondaryInventoryCards.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    topInventoryCardMargin = temp;
    inventoryCardGapWidth = temp2;
    leftInventoryCardMargin = temp3;
};

void CraftingBuildingMenu::realignAccordingToViewTop(const sf::View& _view) {
    Menu::realignAccordingToViewTop(_view);
    float temp{topInventoryCardMargin};
    float temp2{inventoryCardGapWidth};
    float temp3{leftInventoryCardMargin};
    topInventoryCardMargin = 620.0f;
    inventoryCardGapWidth = 60.0f;
    secondaryInventoryCards.at(0)->realignAccordingToMenuRectangle(&rectangle, 0, this);
    topInventoryCardMargin = 634.0f;
    inventoryCardGapWidth = 30.0f;
    leftInventoryCardMargin = leftInventoryCardMargin + 20.0f;
    for (unsigned int i{1}; i < secondaryInventoryCards.size(); i++)
        secondaryInventoryCards.at(i)->realignAccordingToMenuRectangle(&rectangle, i, this);
    topInventoryCardMargin = temp;
    inventoryCardGapWidth = temp2;
    leftInventoryCardMargin = temp3;
};

void CraftingBuildingMenu::refreshArrowHeadControls(const int& _buildingLevel, const BuildingType& _buildingType) {
    if (_buildingLevel == 0) {
        scrollFrom  = 0;
        scrollUntil = 7;
        scrollLimit = 7;
    } else
        scrollLimit = (unsigned int)(Atlas::recipes.at(_buildingType).size() > 0 ? Atlas::recipes.at(_buildingType).size() - 1: 0);
    if (scrollFrom == 0)
        arrowHeads.at(0)->enabled = false;
    else if (scrollFrom > 0)
        arrowHeads.at(0)->enabled = true;
    if (scrollUntil == scrollLimit)
        arrowHeads.at(1)->enabled = false;
    else if (scrollUntil < scrollLimit)
        arrowHeads.at(1)->enabled = true;
};