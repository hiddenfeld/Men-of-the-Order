#pragma once

struct I_Menu {
	virtual float getLeftContentMargin() = 0;
	virtual float getRightContentMargin() = 0;
	virtual float getButtonRowHeight() = 0;
	virtual float getButtonColumnWidth() = 0;
};