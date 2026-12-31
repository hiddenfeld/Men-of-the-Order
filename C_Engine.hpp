#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <ctime>
#include <cmath>
#include <direct.h>
#include <vector>
#include <unordered_map>
#include <iostream>
#include <iterator>
#include <fstream>
#include <string>
#include <sstream>
#include <math.h>
#include <set>
#include <sys/stat.h>
#include <memory>
#include "I_Engine.hpp"
#include "ArrowHead.hpp"
#include "Atlas.hpp"
#include "Bow.hpp"
#include "Brother.hpp"
#include "BrotherMenu.hpp"
#include "Building.hpp"
#include "Button.hpp"
#include "CastingSpeedSetting.hpp"
#include "CountDownByUtility.cpp"
#include "CraftingBuildingMenu.hpp"
#include "CraftingProcess.hpp"
#include "CursingDevil.hpp"
#include "DetermineSpriteNameByBrotherRole.cpp"
#include "Difficulty.hpp"
#include "EarieMagicPulse.hpp"
#include "EnumsToStringUtility.cpp"
#include "Explosion.hpp"
#include "FireStaff.hpp"
#include "Goblin.hpp"
#include "GoblinMage.hpp"
#include "Hammer.hpp"
#include "Hatchet.hpp"
#include "HealConfigOrb.hpp"
#include "InteractibleDoodad.hpp"
#include "InventoryCard.hpp"
#include "Notification.hpp"
#include "FormatStringUtility.cpp"
#include "Pythagoras.cpp"
#include "RandomIntFromZeroTo.cpp"
#include "ResourceIcon.hpp"
#include "Sickle.hpp"
#include "SpellOrb.hpp"
#include "Sword.hpp"
#include "TravelLocation.hpp"
#include "VectorMathUtility.cpp"
#include "Webbing.hpp"
#include "WebbingDevil.hpp"

using namespace sf;

class C_Engine : public I_Engine {
    LearningSetting learningSetting;

    RenderWindow window;
    View gameWorldView;
    View foregroundView;
    View guiView;

    Sprite* arrowSprite;
    Sprite* arrowsSprite;
    Sprite* arrowsResourceIconSprite;
    Sprite* arrowHeadSprite;
    Sprite* brotherSprite;
    Sprite* bushSprite;
    Sprite* campsiteBackgroundSprite;
    Sprite* checkboxSprite;
    Sprite* cursingDevilSprite;
    Sprite* cursorSprite;
    Sprite* deadTreeSprite;
    Sprite* dirtRoadInTheMountainsSprite;
    Sprite* dirtRoadInTheWoodsSprite;
    Sprite* dirtRoadInTheDarkWoodsSprite;
    Sprite* equipmentSprite;
    Sprite* fireStaffSprite;
    Sprite* goblinSprite;
    Sprite* goblinMageSprite;
    Sprite* healConfigOrbSprite;
    Sprite* herbResourceIconSprite;
    Sprite* inventoryCardSprite;
    Sprite* logSprite;
    Sprite* shadeLogSprite;
    Sprite* shadeWoodResourceIconSprite;
    Sprite* slowingWebSprite;
    Sprite* spellBeadOrbSprite;
    Sprite* spellBeadResourceIconSprite;
    Sprite* spiderSilkResourceIconSprite;
    Sprite* squireSprite;
    Sprite* treeSprite;
    Sprite* webbedTreeSprite;
    Sprite* webbingSprite;
    Sprite* webbingDevilSprite;
    Sprite* shadewoodLongBowSprite;
    Sprite* shadewoodShortBowSprite;
    Sprite* shadewoodLongBowInventoryIconSprite;
    Sprite* shadewoodShortBowInventoryIconSprite;
    Sprite* woodenHammerSprite;
    Sprite* woodenHatchetSprite;
    Sprite* woodenBucklerSprite;
    Sprite* woodenSickleSprite;
    Sprite* woodenSpearSprite;
    Sprite* woodenSwordSprite;
    Sprite* woodenTowerShieldSprite;
    Sprite* woodResourceIconSprite;
    Sprite* workshopSprite;

    int xRenderBoundary;
    float renderDistanceBoundary;
    std::vector<int> backgroundTreePositions;
    std::vector<int> backgroundDeadTreePositions;
    std::vector<int> foregroundTreePositions;
    std::vector<int> foregroundDeadTreePositions;
    std::vector<InteractibleDoodad*> interactibleDoodads;

    bool playerFacingRight;
    sf::Vector2f playerPosition;
    float playerSpellOrbLaunchCooldown{0.0f};
    float playerSpellOrbLaunchSpeed{2.4f};
    float playerEMPCooldown{0.0f};
    float playerEMPSpeed{3.0f};
    float frontBrotherPosition1;
    float frontBrotherPosition2;
    float frontBrotherPosition3;
    float frontBrotherPosition4;
    float backBrotherPosition1;
    float backBrotherPosition2;
    float backBrotherPosition3;
    std::vector<I_Equipment*> inventory;
    std::map<ResourceType, int> stockpileResources;
    std::map<ResourceType, int> partyResources;
    int inventorySlotAttachedToCursor{-1};
    TravelLocation currentLocation;
    CastingSpeedSetting castingSpeedSetting{CastingSpeedSetting::Slow};
    int healingStrength{1};
    Difficulty difficulty;
    float secondsClock{0.0f};
    int minutesClock{0};
    float inMissionSecondsClock{0.0f};
    int inMissionMinutesClock{0};
    int respawnTriggeredAt{0};
    float spawnWebbingDevilCooldown{0.0f};
    int saveSlot{-1};
    bool gameWorldInitiated{false};

    float leftEdgeOfTheMap{0};
    float rightEdgeOfTheMap{0};
    std::vector<Brother*> brothers;
    std::vector<CursingDevil*> cursingDevils;
    std::vector<Goblin*> goblins;
    std::vector<GoblinMage*> goblinMages;
    std::vector<WebbingDevil*> eightLeggedDevils;
    std::vector<WebbingDevil*> webbingDevils;
    std::vector<Webbing*> webbings;
    std::map<unsigned int, Brother*> party;

    std::vector<Arrow*> arrows;
    std::vector<SpellOrb*> spellOrbs;
    std::vector<EarieMagicPulse*> emps;
    std::vector<Explosion*> explosions;
    Building* spellBeadOrb;
    Building* workshop;

    Font arialFont;
    sf::Text* debugText;
    sf::Text* helpText;
    sf::Text* zoneTitleText;
    sf::RectangleShape rectangle;

    HealConfigOrb healConfigOrb;
    std::vector<ResourceIcon> resourceIcons;
    Menu* mainMenu;
    ButtonFunction mainMenuTempFunction{ButtonFunction::NewGame};
    Menu* travelMenu;
    BrotherMenu* brotherMenu;
    Menu* inventoryMenu;
    CraftingBuildingMenu* spellBeadOrbMenu;
    CraftingBuildingMenu* workshopMenu;
    std::vector<Notification*> notifications;
    int revivalCost{10};

    bool aButtonDown{false};
    bool cButtonDown{false};
    bool dButtonDown{false};
    bool eButtonDown{false};
    bool hButtonDown{false};
    bool iButtonDown{false};
    bool tButtonDown{false};
    bool oButtonDown{false};
    bool wButtonDown{false};
    bool pauseButtonDown{false};
    bool escapeButtonDown{false};
    bool spaceButtonDown{false};
    bool leftShiftButtonDown{false};
    bool leftMouseButtonDown{false};
    bool rightMouseButtonDown{false};
    float doubleTapAButtonTimeWindow{0.0f};
    float doubleTapDButtonTimeWindow{0.0f};
    bool debugModeEnabled;
    bool f2ButtonDown;
    bool altButtonDown;
    bool gamePaused{false};
    ArrowHead* arrowHeadUnderMouse{NULL};
    Button* buttonUnderMouse{NULL};
    Checkbox* checkboxUnderMouse{NULL};
    Brother* brotherUnderMouse{NULL};
    InventoryCard* inventoryCardUnderMouse{NULL};
    Menu* menuUnderMouse{NULL};
    Building* buildingUnderMouse{NULL};
    ResourceIcon* resourceIconUnderMouse{NULL};

    sf::Vector2i relativeMousePosition;

    void prepareSprites();
    void prepareResourceIcons();
    void prepareMenus();
    void prepareMainMenu();
    void prepareTravelMenu();
    void prepareBrotherMenu();
    void prepareInventoryMenu();
    void prepareSpellBeadOrbMenu();
    void prepareWorkshopMenu();
    Button* createNewEquipButton(const ButtonFunction&, const float&, const float&);
    Button* createNewCloseButton();
    void alertWebbingDevil(Brother*);
    void killAndDisarmWebbedBrothers();
    void resetLevelCooldowns();

    void input();
    Vector2i mousePosRelativeToTopLeftCornerOfWindow;
	Vector2i ascertainMousePosRelativeToTopLeftCornerOfWindow(const Vector2i&) const;
    void resetViewsAndRenderBounds();
    void togglePaused();
    void toggleTravelMenu();
    void toggleInventoryMenu();
    void toggleSpellBeadOrbMenu();
    void toggleWorkshopMenu();
    void determineArrowHeadUnderMouse();
    void determineButtonUnderMouse();
    void determineCheckboxUnderMouse();
    void determineBrotherUnderMouse();
    void determineInventoryCardUnderMouse();
    void determineMenuUnderMouse();
    void determineBuildingUnderMouse();
    void determineResourceIconUnderMouse();
    void openBrotherMenu(Brother*);
    void refreshBrotherMenu(Brother*);
    void refreshInventoryMenu();
    void refreshInventoryCardOntoInventorySlot(InventoryCard*, I_Equipment*, const bool&);
    void refreshSpellBeadOrbMenu();
    void refreshSpellBeadOrbCardWithoutRecipe(InventoryCard*);
    void refreshSpellBeadOrbCardOntoRecipe(InventoryCard*,
                                           const std::pair<ItemName, std::map<ResourceType, int>>&);
    void refreshWorkshopMenu();
    void refreshWorkshopCardWithoutRecipe(InventoryCard*);
    void refreshWorkshopCardOntoRecipe(InventoryCard*,
                                       const std::pair<ItemName, std::map<ResourceType, int>>&);
    int ascertainPartyPosition(Brother*);
    std::string convertPartyPositionToString(const int&);
    void leftClick();
    void rightClick();
    void executeButtonFunction(const ButtonFunction&);
    void executeButtonFunctionEquipItem(const int&);
    void escape();
    void travelToCampsite();
    void travelToEasyWoods();
    void travelToHarderWoods();
    void travelToWebbyWoods();
    void travelToHardWebbyWoods();
    void travelToMountains();
    void travelToHardMountains();
    void stockpilePartyResourcesAndEquipment();
    void takeResourcesOntoAdventure();
    void removeIncapacitatedBrothersFromParty();
    void rePositionInactiveBrothersAtCampsite();
    void rePositionPartyAtCampsite();
    void reviveTheFallen();
    void reviveFallenBrother(Brother*);
    void choosePositionForBrotherInMenu(const int&);
    void scrollLeft();
    void scrollUp();
    void scrollRight();
    void scrollDown();
    I_Menu* determineDominantMenu();
    void enqueueItemRecipeIntoCraftingQueue();
    void unqueueItemRecipeFromCraftingQueue();
    bool thereAreNoBrothersCurrentlyWithThisOrder(const OrderType&);
    void movePlayerToTheLeft();
    void movePlayerToTheRight();
    bool collisionToTheLeftDetectedForAttackable(const Vector2f&, I_Attackable*);
    bool collisionToTheRightDetectedForAttackable(const Vector2f&, I_Attackable*);

    void update(const float&);
    void updatePausedGame(const float&);
    void updateRunningGame(const float&);
    void countDownCooldownsAndTimewindows(const float&);
    void updatePlayer(const float&);
    void attemptToThrowPlayerSpellOrb();
    void attemptToFirePlayerEMP();
    void updateArrows(const float&);
    bool validateArrowHit(Arrow*, I_Attackable*);
    void updateEMPs(const float&);
    void updateExplosions(const float&);
    void updateSpellOrbs(const float&);
    void updateMonsters(const float&);
    void updateBrothers(const float&);
    void updateParty(const float&);
    void updateInventory();
    void deleteBrokenEquipment();
    void notifyAboutBrokenEquipment(std::string*, I_Equipment*);
    I_Equipment* createItem(const CraftingProcess&);
    I_Equipment* createItem(const ItemName&, const int&);
    void executeExplosionAt(const sf::Vector2f&, const int&);
    void hurtIfNearExplosion(const sf::Vector2f&, const int&, I_Attackable*);

    void draw();
    void drawGameWorld();
    void drawGameWorldLayer1();
    void drawLevelBackground();
    void drawBuildings();
    void drawInteractibleDoodads();
    void drawInteractibleDoodad(InteractibleDoodad*);
    void drawUnits();
    void drawGoblins();
    void drawGoblin(Goblin*);
    void drawGoblinMage(GoblinMage*);
    void drawBrothers();
    void drawBrother(Brother*, const int&);
    void drawProtectorBrother(Brother*, const int&);
    void drawBrotherBody(Brother*, const float&);
    void drawBrotherShield(Brother*, const SpriteName&, const float&);
    void drawBrotherMainHandWeaponOrTool(Brother*, const SpriteName&, const RenderPose&, const float&);
    sf::Sprite* determineSpriteByEquipmentAndOrderType(I_Equipment*, const OrderType&);
    void drawHarvesterBrother(Brother*, const int&);
    void drawSquire();
    void drawSpiders();
    void drawCursingDevil(CursingDevil*);
    void drawWebbingDevil(WebbingDevil*, const sf::Color&);
    void drawWebbings();
    void drawWebbing(Webbing*);
    void drawArrows();
    void drawArrow(Arrow*);
    void drawSpellOrbs();
    void drawSpellOrb(SpellOrb*);
    void drawEMPs();
    void drawEMP(EarieMagicPulse*);
    void drawExplosions();
    void drawExplosion(Explosion*);
    void drawGameWorldLayer2();
    void drawLevelForeground();
    void drawGameWorldLayer3();
    void drawHealthBars();
    void drawHealthBar(const sf::Vector2f&, const int&, const int&, const int&, const sf::Color&, const sf::Color&);
    void drawMonsterHealthBar(I_Attackable*);
    void drawBrotherHealthBar(I_Attackable*, const int&);

    void drawGUI();
    void drawInteractibleDoodadInfoWindow(InteractibleDoodad*);
    void drawGoblinInfoWindow(Goblin*);
    void drawGoblinMageInfoWindow(GoblinMage*);
    void drawWebbingInfoWindow(Webbing*);
    void drawWebbingDevilInfoWindow(WebbingDevil*, const std::string&);
    void drawCursingDevilInfoWindow(CursingDevil*);
    void drawBrotherInfoWindow(Brother*);
    void drawInfoWindow(const Vector2i&, const std::vector<std::string>&, const sf::Color&, const float&);
    void drawInfoWindow(const Vector2i&, const std::vector<std::string>&, const std::vector<sf::Color>&, const float&);
    int calculateMissingHealthPercentile(const int&, const int&);
    void drawNotifications();
    void drawEquipmentAttachedToCursor();
    void drawInventoryCardInfoWindow(InventoryCard*);
    void drawResourceIcons();
    void drawHealConfigOrb();
    void drawZoneTitle();
    void drawPositionBelow(I_Attackable*);
    void drawPositionAndOrderBelow(I_Unit*);

    void clearLevel();
    void generateForestLevel();
    void generateHardForestLevel();
    void generateWebbyForestLevel();
    void generateHardWebbyForestLevel();
    void generateMountainLevel();
    void generateHardMountainLevel();
    void generateCampsiteLevel();
    void spawnNewPlayerRockBottomBlankSlate();
    void spawnPlayerIntoLevel();
    void startNewGameWithCheatPlayer();
    void startNewGameOnEasy();
    void startNewGameOnMedium();
    void startNewGameOnHard();
    void resetProgress();
    void resetBuilding(Building*);

public:
    C_Engine();

    void start();
    std::string createFileName() const;
    void save();
    void saveGame();
    void saveWorkshop(std::ofstream&);
    void saveSpellBeadOrb(std::ofstream&);
    void saveBuilding(std::ofstream&, const std::string&, Building*);
    void savePlayerSettings(std::ofstream&);
    void saveResources(std::ofstream&);
    void saveInventory(std::ofstream&);
    void saveEquipment(std::ofstream&, I_Equipment*);
    void saveBrothers(std::ofstream&);
    void saveBrother(std::ofstream&, Brother*, std::map<I_Equipment*, int>*, const int&);
    void load();
    void loadSavedGameFromFile(std::ifstream&);
    void adjustIndices();
    void loadBuilding(std::stringstream&, std::string&, Building*);
    Brother* newDefaultBrother(const std::string&);

    Building* getSpellBeadOrb();
    Building* getWorkshop();
    std::vector<Brother*>* getBrothers();
    std::vector<CursingDevil*>* getCursingDevils();
    std::vector<WebbingDevil*>* getEightLeggedDevils();
    std::vector<Goblin*>* getGoblins();
    std::vector<GoblinMage*>* getGoblinMages();
    std::vector<Webbing*>* getWebbings();
    std::vector<WebbingDevil*>* getWebbingDevils();
    std::vector<InteractibleDoodad*>* getInteractibleDoodads();
    std::map<ResourceType, int>* getStockpile();
    void acknowledgeHarvestInitiation(Brother*);
    void acknowledgeHarvest(InteractibleDoodad*, const int&);
    I_Unit* ascertainClosestValidAttackTargetForMonster(I_Unit*);
    void notifyAboutBrotherChange(Brother*, Notification*);
    void notifyAboutInventoryChange();
    void notifyAboutConstructionProgress(Building*, Notification*);
    void notifyAboutWorkshopCraftingProgress(Notification*);
    void notifyAboutSpellBeadOrbCraftingProgress(Notification*);
    void createNewItemFromCraftingProcessAndPushItIntoTheInventory(CraftingProcess*);
    void launchArrow(Arrow*);
    void launchSpellOrb(SpellOrb*);
    int getWorldViewCenterY();
    float getLeftEdgeOfTheMap();
	float getRightEdgeOfTheMap();
    std::vector<I_Equipment*>* getInventory();
    TravelLocation getCurrentLocation();
    bool gotAnArrowForAnArcherToShoot(Brother*);
    void consumeResources(Brother*, const ResourceType&, const int&);
    LearningSetting getLearningSetting();
    void receiveNewWebbing(Webbing*);
    bool collisionToTheLeftDetected(const Vector2f&, const Force&);
    bool collisionToTheRightDetected(const Vector2f&, const Force&);
	void refundArrowToParty();
	void refundArrowToStockpile();
    void marry(Brother*, I_Equipment*);
    void divorce(Brother*, I_Equipment*);
    float getVolume(const sf::Vector2f&);
};