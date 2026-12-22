#include "C_Engine.hpp"

void C_Engine::drawGameWorldLayer3() {
    window.setView(gameWorldView);
    gameWorldView.setCenter(playerPosition);
	drawHealthBars();
};

void C_Engine::drawHealthBars() {
    for (unsigned int i{0}; i < webbings.size(); i++)
        drawMonsterHealthBar(webbings.at(i));
    for (unsigned int i{0}; i < goblins.size(); i++)
        drawMonsterHealthBar(goblins.at(i));
    for (unsigned int i{0}; i < goblinMages.size(); i++)
        drawMonsterHealthBar(goblinMages.at(i));
    for (unsigned int i{0}; i < webbingDevils.size(); i++)
        drawMonsterHealthBar(webbingDevils.at(i));
    for (unsigned int i{0}; i < eightLeggedDevils.size(); i++)
        drawMonsterHealthBar(eightLeggedDevils.at(i));
    for (unsigned int i{0}; i < cursingDevils.size(); i++)
        drawMonsterHealthBar(cursingDevils.at(i));
    for (int i{(int)party.size() - 1}; i >= 0; i--)
        drawBrotherHealthBar(party.at(i), i);
};

void C_Engine::drawHealthBar(const sf::Vector2f& _position, const int& _heightIndex, const int& _value, const int& _maxValue, const sf::Color& _color, const sf::Color& _backGroundColor) {
    sf::RectangleShape healthBarRectangle;
    healthBarRectangle.setSize({80.0f, 20.0f});
    healthBarRectangle.setOrigin({40.0f, 10.0f});
    healthBarRectangle.setPosition({_position.x, _position.y + 180.0f + 20.0f * _heightIndex});
    healthBarRectangle.setFillColor(_backGroundColor);
    healthBarRectangle.setOutlineThickness(4);
    healthBarRectangle.setOutlineColor(sf::Color::Black);
    window.draw(healthBarRectangle);
    healthBarRectangle.setSize({80.0f * ((float)_value / (float)_maxValue), 20.0f});
    healthBarRectangle.setPosition({_position.x, _position.y + 180.0f + 20.0f * _heightIndex});
    healthBarRectangle.setFillColor(_color);
    healthBarRectangle.setOutlineThickness(0);
    window.draw(healthBarRectangle);
};

void C_Engine::drawMonsterHealthBar(I_Attackable* _monster) {
    if (calculateDistance(_monster->position, playerPosition) > renderDistanceBoundary)
        return;
    if (   _monster == NULL
        || _monster->hp == 0)
        return;
    drawHealthBar(_monster->position, (int)_monster->groupIndex, _monster->hp, _monster->maxHp, Atlas::monsterHealthBarColor, Atlas::monsterHealthBarBackgroundColor);
};

void C_Engine::drawBrotherHealthBar(I_Attackable* _brother, const int& _index) {
    if (   _brother == NULL
        || _brother->hp == 0
        || _brother->hp == _brother->maxHp)
        return;
    drawHealthBar(_brother->position, _index, _brother->hp, _brother->maxHp, Atlas::brotherHealthBarColor, Atlas::brotherHealthBarBackgroundColor);
};