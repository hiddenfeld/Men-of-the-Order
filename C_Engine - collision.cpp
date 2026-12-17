#include "C_Engine.hpp"

bool C_Engine::collisionToTheLeftDetected(const Vector2f& _potentialCollidorPosition, const Force& _force) {
    if (_force == Force::Monsters) {
        for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++)
		    if (collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end(); it++)
		    if (collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end(); it++)
		    if (collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<WebbingDevil*>::iterator it{eightLeggedDevils.begin()}; it != eightLeggedDevils.end(); it++)
		    if (collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
    } else if (_force == Force::MenOfTheOrder) {
        if (currentLocation == TravelLocation::Campsite) {
            for (std::vector<Brother*>::iterator it{brothers.begin()}; it != brothers.end(); it++)
		        if (collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, *it))
                    return true;
        } else { // TODO update this logic if brothers one day actually fight and kite enemies at the campsite, while the player is out and about
            for (std::map<unsigned int, Brother*>::iterator it{party.begin()}; it != party.end(); it++)
		        if (   it->second != NULL
                    && collisionToTheLeftDetectedForAttackable(_potentialCollidorPosition, it->second))
                    return true;
        }
    }
    if (_potentialCollidorPosition.x < leftEdgeOfTheMap)
        return true;
    return false;
};

bool C_Engine::collisionToTheRightDetected(const Vector2f& _potentialCollidorPosition, const Force& _force) {
    if (_force == Force::Monsters) {
        for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++)
		    if (collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<GoblinMage*>::iterator it{goblinMages.begin()}; it != goblinMages.end(); it++)
		    if (collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<WebbingDevil*>::iterator it{webbingDevils.begin()}; it != webbingDevils.end(); it++)
		    if (collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
        for (std::vector<WebbingDevil*>::iterator it{eightLeggedDevils.begin()}; it != eightLeggedDevils.end(); it++)
		    if (collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, *it))
                return true;
    } else if (_force == Force::MenOfTheOrder) {
        if (currentLocation == TravelLocation::Campsite) {
            for (std::vector<Brother*>::iterator it{brothers.begin()}; it != brothers.end(); it++)
		        if (collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, *it))
                    return true;
        } else { // TODO update this logic if brothers one day actually fight and kite enemies at the campsite, while the player is out and about
            for (std::map<unsigned int, Brother*>::iterator it{party.begin()}; it != party.end(); it++)
		        if (   it->second != NULL
                    && collisionToTheRightDetectedForAttackable(_potentialCollidorPosition, it->second))
                    return true;
        }
    }
    if (_potentialCollidorPosition.x > rightEdgeOfTheMap)
        return true;
    return false;
};

bool C_Engine::collisionToTheLeftDetectedForAttackable(const Vector2f& _potentialCollidorPosition, I_Attackable* _potentialObstacle) {
	if (_potentialObstacle->hp > 0) {
		float distanceBetweenThisAndTarget{std::abs(_potentialCollidorPosition.x - _potentialObstacle->position.x)};
		if (   distanceBetweenThisAndTarget <= 100.0f + (float)_potentialObstacle->attackRange - 50.0f
            && _potentialObstacle->position.x < _potentialCollidorPosition.x)
			return true;
	}
    return false;
};

bool C_Engine::collisionToTheRightDetectedForAttackable(const Vector2f& _potentialCollidorPosition, I_Attackable* _potentialObstacle) {
	if (_potentialObstacle->hp > 0) {
		float distanceBetweenCollidorAndObstacle{std::abs(_potentialCollidorPosition.x - _potentialObstacle->position.x)};
		if (   distanceBetweenCollidorAndObstacle <= 100.0f + (float)_potentialObstacle->attackRange - 50.0f
            && _potentialObstacle->position.x > _potentialCollidorPosition.x)
			return true;
	}
    return false;
};