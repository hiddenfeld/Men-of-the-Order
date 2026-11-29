#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cmath>
#include <direct.h>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <math.h>
#include <set>
#include <sys/stat.h>
#include <memory>
#include "I_Engine.hpp"
#include "Atlas.hpp"
#include "Brother.hpp"
#include "Button.hpp"
#include "CountDownByUtility.cpp"
#include "EnumsToStringUtility.cpp"
#include "Goblin.hpp"
#include "InteractibleDoodad.hpp"
#include "Menu.hpp"
#include "Pythagoras.cpp"
#include "RandomIntFromZeroTo.cpp"
#include "SpellOrb.hpp"
#include "TravelLocation.hpp"
#include "VectorMathUtility.cpp"

using namespace sf;

class C_Engine : public I_Engine {
    RenderWindow window;
    View gameWorldView;
    View foregroundView;
    View guiView;
    Texture dirtRoadInTheWoodsSpritesheet;
    Sprite dirtRoadInTheWoodsSprite;
    Texture goblinSpritesheet;
    Sprite goblinSprite;
    Texture protectorSpritesheet;
    Sprite protectorSprite;
    Texture cursorSpritesheet;
    Sprite cursorSprite;
    Texture bushSpritesheet;
    Sprite bushSprite;
    Texture logSpritesheet;
    Sprite logSprite;
    Texture treeSpritesheet;
    Sprite treeSprite;
    Texture squireSpritesheet;
    Sprite squireSprite;
    Texture harvesterSpritesheet;
    Sprite harvesterSprite;
    Texture campsiteBackgroundSpritesheet;
    Sprite campsiteBackgroundSprite;

    int xRenderBoundary;
    std::vector<int> backgroundTreePositions;
    std::vector<int> foregroundTreePositions;
    std::vector<InteractibleDoodad*> interactibleDoodads;

    bool playerFacingRight;
    int playerPosition;
    float playerSpellOrbLaunchCooldown{0.0f};
    float playerSpellOrbLaunchSpeed{1.0f};
    int designatedProtectorPosition;
    int designatedHarvesterPosition;
    int playerWood{0};
    int playerHerbs{0};

    std::vector<Goblin*> goblins;
    Brother* protector;
    Brother* harvester;

    std::vector<SpellOrb*> spellOrbs;

    Font arialFont;
    sf::Text debugText;
    sf::Text helpText;
    sf::RectangleShape rectangle;

    TravelLocation currentLocation;
    Menu travelMenu;

    bool aButtonPressed{false};
    bool dButtonPressed{false};
    bool tButtonDown{false};
    bool pauseButtonDown{false};
    bool escapeKeyDown{false};
    bool leftShiftButtonDown{false};
    bool leftMouseButtonDown{false};
    bool rightMouseButtonDown{false};
    float doubleTapAButtonTimeWindow{0.0f};
    float doubleTapDButtonTimeWindow{0.0f};
    bool debugModeEnabled;
    bool f2Enabled;
    bool altModeActive;
    bool travelMenuOpen{false};
    bool gamePaused{false};
    Button* buttonUnderMouse{NULL};

    sf::Vector2i relativeMousePosition;
    void input();
    Vector2i mousePosRelativeToTopLeftCornerOfWindow;
	Vector2i ascertainMousePosRelativeToTopLeftCornerOfWindow(const Vector2i&) const;
    void resetViewsAndRenderBounds();
    void inputTriggersSpellOrbShot();
    void togglePaused();
    void toggleTravelMenu();
    void determineButtonUnderMouse();
    void leftClick();
    void escape();

    void update(const float&);
    void updatePausedGame(const float&);
    void updateRunningGame(const float&);
    void countDownCooldownsAndTimewindows(const float&);
    void updateSpellOrbs(const float&);
    void updateGoblins(const float&);

    void draw();
    void drawGameWorld();
    void drawLevelBackground();
    void drawInteractibleDoodads();
    void drawInteractibleDoodad(InteractibleDoodad*);
    void drawUnits();
    void drawGoblins();
    void drawGoblin(Goblin*);
    void drawProtector();
    void drawSquire();
    void drawHarvester();
    void drawSpellOrbs();
    void drawSpellOrb(SpellOrb*);
    void drawLevelForeground();
    void drawGUI();
    void drawInteractibleDoodadInfoWindow(InteractibleDoodad*);
    void drawGoblinInfoWindow(Goblin*);
    void drawProtectorInfoWindow(Brother*);
    void drawHarvesterInfoWindow(Brother*);
    int calculateMissingHealthPercentile(const int&, const int&);

    void clearLevel();
    void generateForestLevel();
    void generateCampsiteLevel();
    void spawnNewPlayer();
    void spawnPlayerIntoLevel();
    void travelToWoods();
    void travelToCampsite();

public:
    C_Engine();

    void start();
    void save();
    std::vector<Goblin*>* getGoblins();
    I_Unit* getProtector();
    I_Unit* getHarvester();
    std::vector<InteractibleDoodad*>* getInteractibleDoodads();
    void acknowledgeHarvest(InteractibleDoodad*, const int&);
};
