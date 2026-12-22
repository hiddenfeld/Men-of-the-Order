#include "C_Engine.hpp"

void C_Engine::drawGameWorld() {
	drawGameWorldLayer1();	// landscape, doodads, units, buildings, projectiles
	drawGameWorldLayer2();	// foreground trees and cosmetics
	drawGameWorldLayer3();	// health bars of units and monsters
};