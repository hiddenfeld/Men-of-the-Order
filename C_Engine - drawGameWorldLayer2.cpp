#include "C_Engine.hpp"

void C_Engine::drawGameWorldLayer2() {
    window.setView(foregroundView);
    foregroundView.setCenter({playerPosition.x * 2.0f, playerPosition.y});
    drawLevelForeground();
};

void C_Engine::drawLevelForeground() {
    treeSprite->setScale({1.7f, 1.7f});
    treeSprite->setColor({255, 255, 255, 150});
    for (std::vector<int>::iterator it{foregroundTreePositions.begin()}; it != foregroundTreePositions.end(); it++) {
        if (   *it == 0
            && currentLocation == TravelLocation::Campsite)
            continue;
        treeSprite->setPosition({(float)(*it - Atlas::spriteBounds.at(SpriteName::Tree).size.x / 2), 500.0f});
        if (std::abs(foregroundView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*treeSprite);
    }
    treeSprite->setScale({1.0f, 1.0f});
    treeSprite->setColor({255, 255, 255, 255});

    deadTreeSprite->setScale({1.7f, 1.7f});
    deadTreeSprite->setColor({255, 255, 255, 150});
    for (std::vector<int>::iterator it{foregroundDeadTreePositions.begin()}; it != foregroundDeadTreePositions.end(); it++) {
        if (   *it == 0
            && currentLocation == TravelLocation::Campsite)
            continue;
        deadTreeSprite->setPosition({(float)*it, 800.0f});
        if (std::abs(foregroundView.getCenter().x - *it) < xRenderBoundary)
            window.draw(*deadTreeSprite);
    }
    deadTreeSprite->setScale({1.0f, 1.0f});
    deadTreeSprite->setColor({255, 255, 255, 255});
};