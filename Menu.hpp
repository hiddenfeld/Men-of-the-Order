#pragma once
#include <vector>
#include "SFML/Graphics.hpp"
#include "I_Menu.hpp"
#include "Button.hpp"
#include "MenuAlignmentType.hpp"

struct Menu : public I_Menu {
	bool open{false};
	MenuAlignmentType alignmentType{MenuAlignmentType::Central};
	sf::RectangleShape rectangle;
	sf::Text headline;
	std::vector<Button*> buttons;
	std::vector<std::string> lines;
	std::vector<std::pair<std::string, std::string>> table;
	sf::Text linesTempText;
	std::vector<Menu> subMenus;
	float lineSpacing{40.0f};
	float leftContentMargin{50.0f};
	float rightContentMargin{50.0f};
	float tableColumnSpacing{300.0f};
	float buttonRowHeight{100.0f};
	float buttonColumnWidth{100.0f};

	void draw(sf::RenderWindow*, Button*);
	void realignAccordingToView(const sf::View&);
	void realignAccordingToViewCenter(const sf::View&);
	void realignAccordingToViewTop(const sf::View&);

	float getLeftContentMargin();
	float getRightContentMargin();
	float getButtonRowHeight();
	float getButtonColumnWidth();
};