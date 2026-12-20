#pragma once
#include <vector>
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "ArrowHead.hpp"
#include "Button.hpp"
#include "Checkbox.hpp"
#include "InventoryCard.hpp"
#include "MenuAlignmentType.hpp"
#include "ScrollMode.hpp"

struct Menu : public I_Menu {
	bool open{false};
	MenuAlignmentType alignmentType{MenuAlignmentType::Central};
	sf::RectangleShape rectangle;
	sf::Text headline;
	std::vector<ArrowHead*> arrowHeads;
	std::vector<Button*> buttons;
	std::vector<Checkbox*> checkboxes;
	std::vector<InventoryCard*> inventoryCards;
	std::vector<std::string> lines;
	std::vector<std::pair<std::string, std::string>> table;
	sf::Text linesTempText;
	Menu* parentMenu{NULL};
	std::vector<Menu> subMenus;
	unsigned int scrollFrom{0};
	unsigned int scrollUntil{9999};
	unsigned int scrollLimit{9999};
	ScrollMode scrollMode{ScrollMode::Items};
	float linesLineHeight{40.0f};
	float tableLineHeight{40.0f};
	float topContentMargin{80.0f};
	float topButtonMargin{90.0f};
	float topInventoryCardMargin{100.0f};
	float topCheckboxMargin{0.0f};
	float topTableMargin{0.0f};
	float inventoryCardGapWidth{50.0f};
	float inventoryCardGapHeight{50.0f};
	float leftContentMargin{50.0f};
	float leftInventoryCardMargin{180.0f};
	float leftButtonMargin{0.0f};
	float leftTableMargin{0.0f};
	float rightContentMargin{50.0f};
	float tableColumnWidth{300.0f};
	float buttonRowHeight{100.0f};
	float buttonColumnWidth{100.0f};
	float checkboxRowHeight{60.0f};

	void draw(sf::RenderWindow*, Button*, ArrowHead*);
	void drawSelf(sf::RenderWindow*, Button*, ArrowHead*);
	void realignAccordingToView(const sf::View&);
	void realignAccordingToViewCenter(const sf::View&);
	void realignAccordingToViewTop(const sf::View&);

	Menu(const sf::Font&);

	void close();
	float getLinesLineHeight();
	float getTableLineHeight();
	float getTopContentMargin();
	float getTopButtonMargin();
	float getTopInventoryCardMargin();
	float getTopCheckboxMargin();
	float getLeftButtonMargin();
	float getLeftInventoryCardMargin();
	float getLeftContentMargin();
	float getLeftTableMargin();
	float getRightContentMargin();
	float getButtonRowHeight();
	float getButtonColumnWidth();
	float getInventoryCardGapWidth();
	float getInventoryCardGapHeight();
	float getCheckboxRowHeight();

	I_Menu* getOpenMenu();
	void scrollLeft();
	void scrollUp();
	void scrollRight();
	void scrollDown();
	void disableLeftScrollers();
	void disableUpScrollers();
	void disableRightScrollers();
	void disableDownScrollers();
	void enableLeftScrollers();
	void enableUpScrollers();
	void enableRightScrollers();
	void enableDownScrollers();
	bool containsMouseAt(const sf::Vector2i&);
	void recursiveClose(const RecursiveMenuCloseMode&);
};