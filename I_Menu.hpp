#pragma once
#include "SFML/Graphics.hpp"
#include "RecursiveMenuCloseMode.hpp"

struct I_Menu {
	virtual void close() = 0;
	virtual float getLineHeight() = 0;
	virtual float getTopButtonMargin() = 0;
	virtual float getTopInventoryCardMargin() = 0;
	virtual float getLeftButtonMargin() = 0;
	virtual float getLeftInventoryCardMargin() = 0;
	virtual float getLeftContentMargin() = 0;
	virtual float getRightContentMargin() = 0;
	virtual float getButtonRowHeight() = 0;
	virtual float getButtonColumnWidth() = 0;
	virtual float getInventoryCardGapWidth() = 0;
	virtual float getCheckboxRowHeight() = 0;
	virtual I_Menu* getOpenMenu() = 0;
	virtual void scrollLeft() = 0;
	virtual void scrollRight() = 0;
	virtual bool containsMouseAt(const sf::Vector2i&) = 0;
	virtual void recursiveClose(const RecursiveMenuCloseMode&) = 0;
};