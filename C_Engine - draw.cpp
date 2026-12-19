#include "C_Engine.hpp"

void C_Engine::draw() {
    window.clear(Color::Black);
    
    if (gameWorldInitiated)
        drawGameWorld();
    drawGUI();

    window.display();
};