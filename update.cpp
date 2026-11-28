#include "C_Engine.hpp"

void C_Engine::update(const float& _elapsedSeconds) {
	SoundManager::update();
	if (gamePaused)
		updatePausedGame(_elapsedSeconds);
	else
		updateRunningGame(_elapsedSeconds);
};