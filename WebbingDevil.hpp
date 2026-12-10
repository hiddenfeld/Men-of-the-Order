#pragma once
#include "GoblinMage.hpp"

struct WebbingDevil : public GoblinMage {

	WebbingDevil(I_Engine*, const int&, const int&, const int&);

	void checkWeaponSwing(const float&);
};