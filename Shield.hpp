#pragma once
#include "I_Equipment.hpp"
#include "Atlas.hpp"

struct Shield : public I_Equipment {
	int blockValue;
	float blockingAcceleration{0.0f};	// Should be a positive number to accelerate blocking
	float slowDown{0.0f};			// Should be a positive number to slow everything except blocking
	
	Shield(const ItemName&, const int&, const int&);
	Shield(const ItemName&, const int&, const int&, const float&, const float&);
};