#pragma once
#include "I_Attackable.hpp"
#include "SoundManager.hpp"

struct Webbing : public I_Attackable {
	I_Attackable* webbedVictim{NULL};

	Webbing(I_Engine*, I_Attackable*, const int&, const int&);

	void getHurt(const int&, const int&);
	void getWebbed();
};