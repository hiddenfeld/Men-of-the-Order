#include "I_Attackable.hpp"

I_Attackable::I_Attackable() {
	for (unsigned int i{1}; i < (int)BuffType::COUNT; i++)
		buffs.insert({static_cast<BuffType>(i), 0.0f});
};

void I_Attackable::getWebbed() {
	webbed = true;
};

void I_Attackable::getBuffed(const BuffType& _type, const float& _time) {
	if (_type == BuffType::NONE)
		return;
	if (buffs.at(_type) <= _time / 2.0f)
		buffs.at(_type) = _time;
	else
		buffs.at(_type) += _time / 2.0f;
};

void I_Attackable::countDownBuffs(const float& _seconds){
	for (unsigned int i{1}; i < (int)BuffType::COUNT; i++) {
		if (buffs.at(static_cast<BuffType>(i)) > 0.0f) {
			buffs.at(static_cast<BuffType>(i)) -= _seconds;
			if (buffs.at(static_cast<BuffType>(i)) < 0.0f)
				buffs.at(static_cast<BuffType>(i)) = 0.0f;
		}
	}
};