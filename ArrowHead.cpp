#include "ArrowHead.hpp"

ArrowHead::ArrowHead(
	const ArrowHeadAlignmentType& _alignmentType,
	const ArrowHeadVariant& _variant,
	const ButtonFunction& _function,
	const sf::Vector2f& _position,
	sf::Sprite* _sprite)
	:	alignmentType(_alignmentType),
		variant(_variant),
		function(_function),
		position(_position),
		sprite(_sprite)
{
    color			 = &Atlas::arrowHeadColor;
    highlightedColor = &Atlas::highlightedArrowHeadColor;
    disabledColor	 = &Atlas::disabledArrowHeadColor;
};

void ArrowHead::drawDisabled(sf::RenderWindow* _window) {
	sprite->setColor(*disabledColor);
	applyVariantToSprite();
	_window->draw(*sprite);
};
void ArrowHead::draw(sf::RenderWindow* _window) {
	sprite->setColor(*color);
	applyVariantToSprite();
	_window->draw(*sprite);
};
void ArrowHead::drawHighlighted(sf::RenderWindow* _window) {
	sprite->setColor(*highlightedColor);
	applyVariantToSprite();
	_window->draw(*sprite);
};

void ArrowHead::realignAccordingToMenuRectangle(sf::RectangleShape* _rectangle, I_Menu* _menu) {
	if (alignmentType == ArrowHeadAlignmentType::LeftBound)
		position = {_rectangle->getPosition().x + _menu->getLeftContentMargin() + (float)Atlas::spriteBounds.at(SpriteName::ArrowHead).size.x / 2.0f,
					_rectangle->getPosition().y + _rectangle->getSize().y / 2.0f};
	else if (alignmentType == ArrowHeadAlignmentType::TopBound)
		position = {_rectangle->getPosition().x + _rectangle->getSize().x / 2.0f,
					_rectangle->getPosition().y + 60.0f + (float)Atlas::spriteBounds.at(SpriteName::ArrowHead).size.y / 2.0f};
	else if (alignmentType == ArrowHeadAlignmentType::RightBound)
		position = {_rectangle->getPosition().x + _rectangle->getSize().x - _menu->getRightContentMargin() - Atlas::spriteBounds.at(SpriteName::ArrowHead).size.x / 2.0f,
					_rectangle->getPosition().y + _rectangle->getSize().y / 2.0f};
	else if (alignmentType == ArrowHeadAlignmentType::BottomBound)
		position = {_rectangle->getPosition().x + _rectangle->getSize().x / 2.0f,
					_rectangle->getPosition().y + _rectangle->getSize().y - 60.0f - (float)Atlas::spriteBounds.at(SpriteName::ArrowHead).size.y / 2.0f};
};

bool ArrowHead::containsMouseAt(const sf::Vector2i& _mousePos) const {
	if (_mousePos.x < position.x - Atlas::spriteBounds.at(SpriteName::ArrowHead).size.x / 2)
		return false;
	if (_mousePos.y < position.y - Atlas::spriteBounds.at(SpriteName::ArrowHead).size.y / 2)
		return false;
	if (_mousePos.x > position.x + Atlas::spriteBounds.at(SpriteName::ArrowHead).size.x / 2)
		return false;
	if (_mousePos.y > position.y + Atlas::spriteBounds.at(SpriteName::ArrowHead).size.y / 2)
		return false;
	return true;
};

void ArrowHead::applyVariantToSprite() {
	sprite->setPosition(position);
	switch (variant) {
		case ArrowHeadVariant::PointToTheLeft:
			sprite->setRotation(sf::degrees(180));
			break;
		case ArrowHeadVariant::PointToTheTop:
			sprite->setRotation(sf::degrees(-90));
			break;
		case ArrowHeadVariant::PointToTheRight:
			sprite->setRotation(sf::degrees(0));
			break;
		case ArrowHeadVariant::PointToTheBottom:
			sprite->setRotation(sf::degrees(90));
			break;
		default:
			std::cout << "ERROR in ArrowHead.cpp->ArrowHead::applyVariantToSprite in line #" << __LINE__ << ". Unknown arrowHeadVariant." << std::endl;
			break;
	};
};