#include "C_Engine.hpp"

void C_Engine::update(const float& _elapsedSeconds) {
	SoundManager::update();
	secondsClock += _elapsedSeconds;
	if (secondsClock >= 60.0f) {
		secondsClock -= 60.0f;
		minutesClock++;
	}
	inMissionSecondsClock += _elapsedSeconds;
	if (inMissionSecondsClock >= 60.0f) {
		inMissionSecondsClock -= 60.0f;
		inMissionMinutesClock++;
	}
	if (gamePaused)
		updatePausedGame(_elapsedSeconds);
	else
		updateRunningGame(_elapsedSeconds);
	for (unsigned int i{0}; i < notifications.size(); i++) {
		notifications.at(i)->update(_elapsedSeconds);
		if (notifications.at(i)->age > 5.0f) {
			delete(notifications.at(i));
			notifications.at(i) = NULL;
		}
    }
	auto it{remove_if(notifications.begin(), notifications.end(), [&](Notification* _notification){return _notification == NULL;})};
    if (it != notifications.end())
        notifications.erase(it, notifications.end());
};