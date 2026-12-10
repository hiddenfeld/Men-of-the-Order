#pragma once
#include "I_Attackable.hpp"
#include "SoundManager.hpp"

struct Brother;

struct Webbing : public I_Attackable {
	Brother* webbedBrother{NULL};

	Webbing(I_Engine*, Brother*, const int&, const int&);

	void getHurt(const int&, const int&);
};