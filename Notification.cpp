#include "Notification.hpp"

Notification::Notification(
	const sf::Vector2f& _position,
	const std::string& _text,
	sf::Color* _textFillColor)
	:	position(_position),
		text(_text),
		textFillColor(_textFillColor)
{

};

void Notification::update(const float& _elapsedSeconds) {
	age += _elapsedSeconds;
};