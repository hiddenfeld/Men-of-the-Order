#include "HealConfigOrb.hpp"

HealConfigOrb::HealConfigOrb(const sf::Vector2f& _position)
	:	position(_position)
{

};

HealConfigOrb::HealConfigOrb(
	const sf::Vector2f& _position,
	CastingSpeedSetting* _castingSpeedSetting,
	int* _strength)
	:	position(_position),
		castingSpeedSetting(_castingSpeedSetting),
		strength(_strength)
{

};

void HealConfigOrb::realignAccordingToView(const sf::View& _view) {
	position.x = (float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).size.x / 2.0f;
	position.y = _view.getSize().y - (float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).size.y / 2.0f;
};

bool HealConfigOrb::containsMouseAt(const sf::Vector2i& _mousePosition) {
	float distanceFromOrbCenterToMouse{calculateDistance(position, _mousePosition)};
	return distanceFromOrbCenterToMouse < 127.0f;
};