#include "C_Engine.hpp"

void C_Engine::drawGUI() {
    window.setView(guiView);
    cursorSprite.setColor(sf::Color::White);

    if (!gamePaused) {
        for (std::vector<InteractibleDoodad*>::iterator it{interactibleDoodads.begin()}; it != interactibleDoodads.end(); it++) {
		    InteractibleDoodad* id{*it};
            if (   std::abs(relativeMousePosition.x - id->position) < 130
                && relativeMousePosition.y > 300
                && relativeMousePosition.y < 575)
            {
                if (altModeActive)
                    drawInteractibleDoodadInfoWindow(id);
                cursorSprite.setColor(sf::Color::Blue);
            }
        }

        for (std::vector<Goblin*>::iterator it{goblins.begin()}; it != goblins.end(); it++) {
		    Goblin* goblin{*it};
            if (   std::abs(relativeMousePosition.x - goblin->position) < 80
                && relativeMousePosition.y > 400
                && relativeMousePosition.y < 600)
            {
                if (altModeActive)
                    drawGoblinInfoWindow(goblin);
                cursorSprite.setColor(sf::Color::Red);
            }
        }

        if (   std::abs(relativeMousePosition.x - protector->position) < 100
            && relativeMousePosition.y > 300
            && relativeMousePosition.y < 600)
        {
            if (altModeActive)
                drawProtectorInfoWindow(protector);
            cursorSprite.setColor(sf::Color::Green);
        }

        if (   std::abs(relativeMousePosition.x - harvester->position) < 100
            && relativeMousePosition.y > 300
            && relativeMousePosition.y < 600)
        {
            if (altModeActive)
                drawHarvesterInfoWindow(harvester);
            cursorSprite.setColor(sf::Color::Green);
        }

        if (altModeActive) {
            rectangle.setFillColor(sf::Color::Black);
            rectangle.setPosition({0.0f, 35.0f});
            rectangle.setSize({200.0f, 180.0f});
            window.draw(rectangle);
            float yOffset{40.0f};
            helpText.setPosition({0.0f, yOffset});
            helpText.setString("Inventory");
            helpText.setFillColor(sf::Color::Yellow);
            window.draw(helpText);
            if (playerWood > 0) {
                yOffset += 35.0f;
                helpText.setPosition({0.0f, yOffset});
                helpText.setString("Wood : " +  std::to_string(playerWood));
                helpText.setFillColor(sf::Color::Yellow);
                window.draw(helpText);
            }
            if (playerHerbs > 0) {
                yOffset += 35.0f;
                helpText.setPosition({0.0f, yOffset});
                helpText.setString("Herbs : " +  std::to_string(playerHerbs));
                helpText.setFillColor(sf::Color::Yellow);
                window.draw(helpText);
            }
        }
    } else {
        rectangle.setFillColor({0, 0, 0, 150});
        rectangle.setSize(guiView.getSize());
        window.draw(rectangle);
    }

    if (altModeActive) {
        rectangle.setFillColor(sf::Color::Black);
        rectangle.setPosition({0.0f, 0.0f});
        rectangle.setSize({40.0f, 35.0f});
        window.draw(rectangle);
        helpText.setPosition({0.0f, 0.0f});
        helpText.setString("Alt");
        helpText.setFillColor(sf::Color::Blue);
        window.draw(helpText);
    }

    if (   gamePaused
        && !travelMenuOpen) {
        sf::RectangleShape rectangle{{400.0f, 200.0f}};
        rectangle.setPosition(guiView.getCenter().x - 200.0f, guiView.getCenter().y - 100.f);
        rectangle.setFillColor(sf::Color::Black);
        window.draw(rectangle);
        helpText.setFillColor(sf::Color::Blue);
        helpText.setString("Paused");
        helpText.setPosition(guiView.getCenter().x - 48.0f, guiView.getCenter().y - 17.0f);
        window.draw(helpText);
    }

    if (travelMenuOpen) {
        travelMenu.draw(&window, buttonUnderMouse);
    }

    if (debugModeEnabled) {
        debugText.setPosition((Vector2f)mousePosRelativeToTopLeftCornerOfWindow);
        debugText.setString("(" + std::to_string(mousePosRelativeToTopLeftCornerOfWindow.x) + " | " + std::to_string(mousePosRelativeToTopLeftCornerOfWindow.y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 20.0f);
        debugText.setString("relativeMousePosition: (" + std::to_string(relativeMousePosition.x) + " | " + std::to_string(relativeMousePosition.y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 50.0f);
        debugText.setString("gameWorldView.size: (" + std::to_string((int)gameWorldView.getSize().x) + " | " + std::to_string((int)gameWorldView.getSize().y) + ")");
        window.draw(debugText);
        debugText.setPosition(0.0f, 80.0f);
        debugText.setString("gameWorldView.center: (" + std::to_string((int)gameWorldView.getCenter().x) + " | " + std::to_string((int)gameWorldView.getCenter().y) + ")");
        window.draw(debugText);
    }

    cursorSprite.setPosition((Vector2f)mousePosRelativeToTopLeftCornerOfWindow);
    window.draw(cursorSprite);
};

void C_Engine::drawInteractibleDoodadInfoWindow(InteractibleDoodad* _id) {
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 15), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    rectangle.setSize({350.0f, 200.0f});
    window.draw(rectangle);
    helpText.setString(convertInteractibleDoodadTypeToString(_id->interactibleDoodadType));
    helpText.setFillColor(sf::Color::Blue);
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    window.draw(helpText);
    helpText.setString("ResourceType: " + convertResourceTypeToString(_id->resourceType));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 50)});
    window.draw(helpText);
    helpText.setString("Quantity: " + std::to_string(_id->remainingHarvestAmount));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 85)});
    window.draw(helpText);
};

void C_Engine::drawGoblinInfoWindow(Goblin* _goblin) {
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 15), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    rectangle.setSize({320.0f, 300.0f});
    window.draw(rectangle);
    helpText.setString("Goblin");
    helpText.setFillColor(sf::Color::Red);
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    window.draw(helpText);
    helpText.setString("HP: " + std::to_string(_goblin->hp) + " / " + std::to_string(_goblin->maxHp));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 50)});
    window.draw(helpText);
    helpText.setString("Dmg: " + std::to_string(_goblin->attackDamage));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 85)});
    window.draw(helpText);
    helpText.setString("Chance to hit: " + std::to_string(_goblin->chanceToHit) + "%");
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 120)});
    window.draw(helpText);
};

void C_Engine::drawProtectorInfoWindow(Brother* _protector) {
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 15), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    rectangle.setSize({320.0f, 300.0f});
    window.draw(rectangle);
    helpText.setString("Protector");
    helpText.setFillColor(sf::Color::Green);
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  15)});
    window.draw(helpText);
    helpText.setString("HP: " + std::to_string(_protector->hp) + " / " + std::to_string(_protector->maxHp));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  50)});
    window.draw(helpText);
    helpText.setString("Dmg: " + std::to_string(_protector->attackDamage));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  85)});
    window.draw(helpText);
    helpText.setString("Chance to hit: " + std::to_string(_protector->chanceToHit) + "%");
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 120)});
    window.draw(helpText);
    helpText.setString("Chance to block: " + std::to_string(_protector->chanceToBlock) + "%");
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 155)});
    window.draw(helpText);
};

void C_Engine::drawHarvesterInfoWindow(Brother* _harvester) {
    rectangle.setFillColor(sf::Color::Black);
    rectangle.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 15), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 15)});
    rectangle.setSize({320.0f, 300.0f});
    window.draw(rectangle);
    helpText.setString("Harvester");
    helpText.setFillColor(sf::Color::Green);
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  15)});
    window.draw(helpText);
    helpText.setString("HP: " + std::to_string(_harvester->hp) + " / " + std::to_string(_harvester->maxHp));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  50)});
    window.draw(helpText);
    helpText.setString("Dmg: " + std::to_string(_harvester->attackDamage));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y +  85)});
    window.draw(helpText);
    helpText.setString("Chance to hit: " + std::to_string(_harvester->chanceToHit) + "%");
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 120)});
    window.draw(helpText);
    helpText.setString("Harvest skill: " + std::to_string(_harvester->harvestSkill));
    helpText.setPosition({(float)(mousePosRelativeToTopLeftCornerOfWindow.x + 25), (float)(mousePosRelativeToTopLeftCornerOfWindow.y + 155)});
    window.draw(helpText);
};