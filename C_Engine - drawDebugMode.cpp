#include "C_Engine.hpp"

void C_Engine::drawPositionBelow(I_Attackable* _attackable) {
    debugText->setString("(" + formCropStr(_attackable->position.x) + "|" + formCropStr(_attackable->position.y) + ")");
    debugText->setPosition({_attackable->position.x - 50.0f, _attackable->position.y + 155.0f});
    window.draw(*debugText);
};

void C_Engine::drawPositionAndOrderBelow(I_Unit* _unit) {
    debugText->setString("(" + formCropStr(_unit->position.x) + "|" + formCropStr(_unit->position.y) + ")");
    debugText->setPosition({_unit->position.x - 50.0f, _unit->position.y + 155.0f});
    window.draw(*debugText);
    debugText->setString("activeOrder: " + convertOrderTypeToString(_unit->activeOrder));
    debugText->setPosition({_unit->position.x - 50.0f, _unit->position.y + 185.0f});
    window.draw(*debugText);
};