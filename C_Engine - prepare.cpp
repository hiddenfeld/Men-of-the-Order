#include "C_Engine.hpp"

void C_Engine::prepareSprites() {
    arrowSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Arrow));
    arrowSprite->setOrigin({71.5f, 4.5f});
    arrowsSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Arrows));
    arrowsResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ArrowsResourceIcon));
    arrowHeadSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ArrowHead));
    arrowHeadSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::ArrowHead).size.x  / 2.0f,
                                (float)Atlas::spriteBounds.at(SpriteName::ArrowHead).size.y / 2.0f});
    bushSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Bush));
    brotherSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Protector));
    brotherSprite->setOrigin({130.0f, 145.0f});
    campsiteBackgroundSprite = new sf::Sprite(Atlas::textures.at(SpriteName::CampsiteBackground));
    campsiteBackgroundSprite->setPosition({-1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).size.x / 2.0f),
                                           -1.0f * ((float)Atlas::spriteBounds.at(SpriteName::CampsiteBackground).size.y / 2.0f) + 548.0f});
    checkboxSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Checkbox));
    cursingDevilSprite = new sf::Sprite(Atlas::textures.at(SpriteName::CursingDevil));
    cursingDevilSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::CursingDevil).size.x / 2.0f,
                                   (float)Atlas::spriteBounds.at(SpriteName::CursingDevil).size.y / 2.0f});
    cursorSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Cursor));
    deadTreeSprite = new sf::Sprite(Atlas::textures.at(SpriteName::DeadTree));
    deadTreeSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::DeadTree).size.x / 2.0f,
                               (float)Atlas::spriteBounds.at(SpriteName::DeadTree).size.y / 2.0f});
    dirtRoadInTheMountainsSprite = new sf::Sprite(Atlas::textures.at(SpriteName::DirtRoadInTheMountains));
    dirtRoadInTheWoodsSprite = new sf::Sprite(Atlas::textures.at(SpriteName::DirtRoadInTheWoods));
    dirtRoadInTheDarkWoodsSprite = new sf::Sprite(Atlas::textures.at(SpriteName::DirtRoadInTheDarkWoods));
    fireStaffSprite = new sf::Sprite(Atlas::textures.at(SpriteName::FireStaff));
    fireStaffSprite->setOrigin({8.0f, 115.0f});
    goblinSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Goblin));
    goblinSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::Goblin).size.x / 2.0f,
                             (float)Atlas::spriteBounds.at(SpriteName::Goblin).size.y / 2.0f});
    goblinMageSprite = new sf::Sprite(Atlas::textures.at(SpriteName::GoblinMage));
    goblinMageSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::GoblinMage).size.x / 2.0f,
                                 (float)Atlas::spriteBounds.at(SpriteName::GoblinMage).size.y / 2.0f});
    herbResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::HerbResourceIcon));
    logSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Log));
    shadeLogSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadeLog));
    shadeLogSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::ShadeLog).size.x / 2.0f,
                               (float)Atlas::spriteBounds.at(SpriteName::ShadeLog).size.y / 2.0f});
    shadeWoodResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadeWoodResourceIcon));
    shadewoodLongBowSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadewoodLongBow));
    shadewoodLongBowSprite->setOrigin({2.0f, 105.0f});
    shadewoodLongBowInventoryIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadewoodLongBowInventoryIcon));
    shadewoodShortBowSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadewoodShortBow));
    shadewoodShortBowSprite->setOrigin({2.0f, 70.0f});
    shadewoodShortBowInventoryIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::ShadewoodShortBowInventoryIcon));
    slowingWebSprite = new sf::Sprite(Atlas::textures.at(SpriteName::SlowingWeb));
    slowingWebSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::SlowingWeb).size.x / 2.0f,
                                 (float)Atlas::spriteBounds.at(SpriteName::SlowingWeb).size.y / 2.0f});
    spellBeadOrbSprite = new sf::Sprite(Atlas::textures.at(SpriteName::SpellBeadOrb));
    spellBeadOrbSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).size.x / 2.0f,
                                   (float)Atlas::spriteBounds.at(SpriteName::SpellBeadOrb).size.y / 2.0f});
    spellBeadResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::SpellBeadResourceIcon));
    spiderSilkResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::SpiderSilkResourceIcon));
    squireSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Squire));
    squireSprite->setTextureRect(Atlas::spriteBounds.at(SpriteName::Squire));
    treeSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Tree));
    webbedTreeSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WebbedTree));
    webbedTreeSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::WebbedTree).size.x  / 2.0f, 550.0f});
    webbingSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Webbing));
    webbingSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::Webbing).size.x / 2.0f,
                              (float)Atlas::spriteBounds.at(SpriteName::Webbing).size.y / 2.0f});
    webbingDevilSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WebbingDevil));
    webbingDevilSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::WebbingDevil).size.x / 2.0f,
                                   (float)Atlas::spriteBounds.at(SpriteName::WebbingDevil).size.y / 2.0f});
    woodenHammerSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenHammer));
    woodenHammerSprite->setOrigin({54.0f, 73.f});
    woodenHatchetSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenHatchet));
    woodenHatchetSprite->setOrigin({34.0f, 104.f});
    woodenBucklerSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenBuckler));
    woodenBucklerSprite->setOrigin({46.0f, 60.0f});
    woodenSickleSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenSickle));
    woodenSickleSprite->setOrigin({40.0f, 68.0f});
    woodenSpearSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenSpear));
    woodenSpearSprite->setOrigin({90.0f, 218.0f});
    woodenSwordSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenSword));
    woodenSwordSprite->setOrigin({43.0f, 100.0f});
    woodenTowerShieldSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodenTowerShield));
    woodenTowerShieldSprite->setOrigin({60.0f, 95.0f});
    woodResourceIconSprite = new sf::Sprite(Atlas::textures.at(SpriteName::WoodResourceIcon));
    workshopSprite = new sf::Sprite(Atlas::textures.at(SpriteName::Workshop));
    workshopSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::Workshop).size.x / 2.0f,
                               (float)Atlas::spriteBounds.at(SpriteName::Workshop).size.y / 2.0f});
    healConfigOrbSprite = new sf::Sprite(Atlas::textures.at(SpriteName::HealConfigOrb));
    healConfigOrbSprite->setOrigin({(float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).size.x / 2.0f,
                                    (float)Atlas::spriteBounds.at(SpriteName::HealConfigOrb).size.y / 2.0f});
};

void C_Engine::prepareResourceIcons() {
    resourceIcons.push_back({ResourceType::Wood         , {  0.0f, 0.0f}, 120.0f, 120.0f, woodResourceIconSprite       });
    resourceIcons.push_back({ResourceType::Herbs        , {120.0f, 0.0f}, 120.0f, 120.0f, herbResourceIconSprite       });
    resourceIcons.push_back({ResourceType::SpellBeads   , {240.0f, 0.0f}, 120.0f, 120.0f, spellBeadResourceIconSprite  });
    resourceIcons.push_back({ResourceType::ShadeWood    , {360.0f, 0.0f}, 120.0f, 120.0f, shadeWoodResourceIconSprite  });
    resourceIcons.push_back({ResourceType::SpiderSilk   , {480.0f, 0.0f}, 120.0f, 120.0f, spiderSilkResourceIconSprite });
    resourceIcons.push_back({ResourceType::Arrows       , {600.0f, 0.0f}, 120.0f, 120.0f, arrowsResourceIconSprite     });
};

void C_Engine::prepareMenus() {
    prepareMainMenu();
    prepareTravelMenu();
    prepareBrotherMenu();
    prepareInventoryMenu();
    prepareSpellBeadOrbMenu();
    prepareWorkshopMenu();
};

void C_Engine::prepareMainMenu() {
    mainMenu = new Menu(arialFont);
    mainMenu->rectangle = sf::RectangleShape({400.0f, 750.0f});
    mainMenu->rectangle.setFillColor(sf::Color::Black);
    mainMenu->headline.setFillColor(sf::Color::White);
    mainMenu->headline.setString("Main menu");
    mainMenu->headline.setFont(arialFont);
    mainMenu->headline.setCharacterSize(30);
    mainMenu->buttons.push_back(new Button(ButtonFunction::NewGame,
                                          {0.0f, 0.0f},
                                          "New Game...",
                                          arialFont));
    mainMenu->buttons.push_back(new Button(ButtonFunction::Save,
                                          {0.0f, 0.0f},
                                          "Save",
                                          arialFont));
    mainMenu->buttons.at(1)->enabled = false;
    mainMenu->buttons.push_back(new Button(ButtonFunction::Load,
                                          {0.0f, 0.0f},
                                          "Load...",
                                          arialFont));
    mainMenu->buttons.push_back(new Button(ButtonFunction::ExitGame,
                                          {0.0f, 0.0f},
                                          "Exit game",
                                          arialFont));
    mainMenu->buttons.push_back(createNewCloseButton());
    mainMenu->buttons.at(mainMenu->buttons.size() - 1)->enabled = false;
    Menu* chooseSaveSlotMenu{new Menu(arialFont)};
    chooseSaveSlotMenu->rectangle = sf::RectangleShape({590.0f, 550.0f});
    chooseSaveSlotMenu->rectangle.setFillColor(sf::Color::Black);
    chooseSaveSlotMenu->headline.setFillColor(sf::Color::White);
    chooseSaveSlotMenu->headline.setCharacterSize(30);
    chooseSaveSlotMenu->headline.setFont(arialFont);
    chooseSaveSlotMenu->headline.setString("Choose save slot");
    chooseSaveSlotMenu->parentMenu = mainMenu;
    for (unsigned int i{0}; i < 9; i++) {
        Button* saveSlotButton{new Button(ButtonFunction::ChooseSaveSlot,
                                          {0.0f, 0.0f},
                                          "Slot " + std::to_string(i + 1),
                                          arialFont)};
        saveSlotButton->rectangle.setSize({140.0f, 70.0f});
        saveSlotButton->functionFactor = i;
        saveSlotButton->rowIndex = (float)((int)i / 3);
        saveSlotButton->columnIndex = (float)((int)i % 3);
        saveSlotButton->alignmentType = ButtonAlignmentType::HorizontalList;
        chooseSaveSlotMenu->buttons.push_back(saveSlotButton);
    }
    chooseSaveSlotMenu->buttonColumnWidth = 170.0f;
    chooseSaveSlotMenu->buttonRowHeight = 100.0f;
    chooseSaveSlotMenu->buttons.push_back(createNewCloseButton());
    mainMenu->subMenus.push_back(*chooseSaveSlotMenu);
    Menu* chooseDifficultyMenu{new Menu(arialFont)};
    chooseDifficultyMenu->rectangle = sf::RectangleShape({400.0f, 530.0f});
    chooseDifficultyMenu->rectangle.setFillColor(sf::Color::Black);
    chooseDifficultyMenu->headline.setFillColor(sf::Color::White);
    chooseDifficultyMenu->headline.setCharacterSize(30);
    chooseDifficultyMenu->headline.setFont(arialFont);
    chooseDifficultyMenu->headline.setString("Choose difficulty");
    chooseDifficultyMenu->parentMenu = mainMenu;
    chooseDifficultyMenu->buttons.push_back(new Button(ButtonFunction::ChooseEasyDifficulty,
                                        {0.0f, 0.0f},
                                        "Easy",
                                        arialFont));
    chooseDifficultyMenu->buttons.push_back(new Button(ButtonFunction::ChooseMediumDifficulty,
                                        {0.0f, 0.0f},
                                        "Medium",
                                        arialFont));
    chooseDifficultyMenu->buttons.push_back(new Button(ButtonFunction::ChooseHardDifficulty,
                                        {0.0f, 0.0f},
                                        "Hard",
                                        arialFont));
    chooseDifficultyMenu->buttons.push_back(createNewCloseButton());
    mainMenu->subMenus.push_back(*chooseDifficultyMenu);
};

void C_Engine::prepareTravelMenu() {
    travelMenu = new Menu(arialFont);
    travelMenu->rectangle = sf::RectangleShape({400.0f, 950.0f});
    travelMenu->rectangle.setPosition({guiView.getCenter().x - 200.0f, guiView.getCenter().y - 300.f});
    travelMenu->rectangle.setFillColor(sf::Color::Black);
    travelMenu->headline.setFillColor(sf::Color::Blue);
    travelMenu->headline.setString("Travel");
    travelMenu->headline.setPosition({guiView.getCenter().x - 48.0f, guiView.getCenter().y - 277.0f});
    travelMenu->headline.setFont(arialFont);
    travelMenu->headline.setCharacterSize(30);
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseCampsiteForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::Campsite),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseWoodsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::Woods),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseHardWoodsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::HardWoods),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseWebbyWoodsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::WebbyWoods),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseHardWebbyWoodsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::HardWebbyWoods),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseMountainsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::Mountains),
                                            arialFont));
    travelMenu->buttons.push_back(new Button(ButtonFunction::ChooseHardMountainsForTravel,
                                            {0.0f, 0.0f},
                                            convertTravelLocationToString(TravelLocation::HardMountains),
                                            arialFont));
    travelMenu->buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareBrotherMenu() {
    brotherMenu = new BrotherMenu(arialFont);
    brotherMenu->headline.setFont(arialFont);
    brotherMenu->headline.setCharacterSize(30);
    brotherMenu->headline.setFillColor(sf::Color::Blue);
    brotherMenu->rectangle.setSize({550.0f, 730.0f});
    brotherMenu->rectangle.setFillColor(sf::Color::Black);
    Button* equipmentButton{new Button(ButtonFunction::OpenSubMenu1, {0.0f, 0.0f}, "Equipment...", arialFont)};
    equipmentButton->rectangle.setSize({450.0f, 70.0f});
    brotherMenu->buttons.push_back(equipmentButton);
    Button* positionButton{new Button(ButtonFunction::OpenSubMenu2, {0.0f, 0.0f}, "Position...", arialFont)};
    positionButton->rectangle.setSize({450.0f, 70.0f});
    brotherMenu->buttons.push_back(positionButton);
    Button* roleButton{new Button(ButtonFunction::OpenSubMenu3, {0.0f, 0.0f}, "Roles...", arialFont)};
    roleButton->rectangle.setSize({450.0f, 70.0f});
    brotherMenu->buttons.push_back(roleButton);
    Button* statsButton{new Button(ButtonFunction::OpenSubMenu4, {0.0f, 0.0f}, "Statistics...", arialFont)};
    statsButton->rectangle.setSize({450.0f, 70.0f});
    brotherMenu->buttons.push_back(statsButton);
    Button* skillsButton{new Button(ButtonFunction::OpenSubMenu5, {0.0f, 0.0f}, "Skills...", arialFont)};
    skillsButton->rectangle.setSize({450.0f, 70.0f});
    brotherMenu->buttons.push_back(skillsButton);
    brotherMenu->buttons.push_back(createNewCloseButton());

    Menu* equipMenu{new Menu(arialFont)};
    equipMenu->inventoryCards.push_back(new InventoryCard(inventoryCardSprite, ButtonFunction::OpenInventoryMenuForBrotherEquipmentSubMenu));
    equipMenu->inventoryCards.push_back(new InventoryCard(inventoryCardSprite, ButtonFunction::OpenInventoryMenuForBrotherEquipmentSubMenu));
    equipMenu->inventoryCards.at(0)->rectangle.setSize({370.0f, 400.0f});
    equipMenu->inventoryCards.at(0)->rectangle.setOutlineThickness(10.0f);
    equipMenu->inventoryCards.at(0)->rectangleRenderMode = RectangleRenderMode::Always;
    equipMenu->inventoryCards.at(1)->rectangle.setSize({370.0f, 400.0f});
    equipMenu->inventoryCards.at(1)->rectangle.setOutlineThickness(10.0f);
    equipMenu->inventoryCards.at(1)->rectangleRenderMode = RectangleRenderMode::Always;
    equipMenu->inventoryCardGapWidth = 60.0f;
    equipMenu->leftInventoryCardMargin = 60.0f;
    equipMenu->rectangle.setSize({925.0f, 890.0f});
    equipMenu->rectangle.setFillColor(sf::Color::Black);
	equipMenu->headline.setFont(arialFont);
    equipMenu->headline.setCharacterSize(30);
    equipMenu->headline.setFillColor(sf::Color::Blue);
    Button* unequipMainHandButton{new Button(ButtonFunction::UnequipWeaponOrTool, {0.0f, 0.0f}, "Unequip Main hand", arialFont, 1.0f, 0.0f)};
    unequipMainHandButton->alignmentType = ButtonAlignmentType::HorizontalList;
    unequipMainHandButton->rectangle.setSize({390.0f, 70.0f});
    equipMenu->buttons.push_back(unequipMainHandButton);
    Button* unequipShieldButton{new Button(ButtonFunction::UnequipShield, {0.0f, 0.0f}, "Unequip Shield", arialFont, 1.0f, 1.0f)};
    unequipShieldButton->alignmentType = ButtonAlignmentType::HorizontalList;
    unequipShieldButton->rectangle.setSize({390.0f, 70.0f});
    equipMenu->buttons.push_back(unequipShieldButton);
    Button* autoEquipWeaponButton{new Button(ButtonFunction::OpenSubMenuForChoosingMainHandEquipmentType, {0.0f, 0.0f}, "Autoequip: None", arialFont, 0.0f, 0.0f)};
    autoEquipWeaponButton->alignmentType = ButtonAlignmentType::HorizontalList;
    autoEquipWeaponButton->rectangle.setSize({390.0f, 70.0f});
    equipMenu->buttons.push_back(autoEquipWeaponButton);
    Button* autoEquipShieldButton{new Button(ButtonFunction::OpenSubMenuForChoosingShieldHandEquipmentType, {0.0f, 0.0f}, "Autoequip: None", arialFont, 0.0f, 1.0f)};
    autoEquipShieldButton->alignmentType = ButtonAlignmentType::HorizontalList;
    autoEquipShieldButton->rectangle.setSize({390.0f, 70.0f});
    equipMenu->buttons.push_back(autoEquipShieldButton);
    equipMenu->buttons.push_back(createNewCloseButton());
	equipMenu->linesTempText.setFont(arialFont);
	equipMenu->linesTempText.setCharacterSize(26);
	equipMenu->linesTempText.setFillColor(sf::Color::Blue);
    equipMenu->buttonColumnWidth = 430.0f;
    equipMenu->buttonRowHeight = 110.0f;
    equipMenu->topButtonMargin = 550.0f;
    equipMenu->parentMenu = brotherMenu;
    Menu* chooseMainHandWeaponOrToolAutoEquipTypeMenu{new Menu(arialFont)};
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->rectangle.setSize({800.0f, 950.0f});
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->rectangle.setFillColor(sf::Color::Black);
	chooseMainHandWeaponOrToolAutoEquipTypeMenu->headline.setFont(arialFont);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->headline.setCharacterSize(30);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->headline.setFillColor(sf::Color::Blue);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->parentMenu = equipMenu;
    sf::Vector2f chooseEquipmentTypeButtonSize{380.0f, 70.0f};
    Button* chooseNoneButton{new Button(ButtonFunction::ChooseEquipmentTypeNone, {0.0f, 0.0f}, "None", arialFont, 0.0f, 0.0f)};
    chooseNoneButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseNoneButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseNoneButton);
    Button* chooseBowButton{new Button(ButtonFunction::ChooseEquipmentTypeBow, {0.0f, 0.0f}, "Bow", arialFont, 1.0f, 0.0f)};
    chooseBowButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseBowButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseBowButton);
    Button* chooseShortRangeMeleeWeaponButton{new Button(ButtonFunction::ChooseEquipmentTypeShortRangeMeleeWeapon, {0.0f, 0.0f}, "Sword", arialFont, 2.0f, 0.0f)};
    chooseShortRangeMeleeWeaponButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseShortRangeMeleeWeaponButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseShortRangeMeleeWeaponButton);
    Button* chooseLongRangeMeleeWeaponButton{new Button(ButtonFunction::ChooseEquipmentTypeLongRangeMeleeWeapon, {0.0f, 0.0f}, "Spear", arialFont, 3.0f, 0.0f)};
    chooseLongRangeMeleeWeaponButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseLongRangeMeleeWeaponButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseLongRangeMeleeWeaponButton);
    Button* chooseHammerButton{new Button(ButtonFunction::ChooseEquipmentTypeHammer, {0.0f, 0.0f}, "Hammer", arialFont, 4.0f, 0.0f)};
    chooseHammerButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseHammerButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseHammerButton);
    Button* chooseHatchetButton{new Button(ButtonFunction::ChooseEquipmentTypeHatchet, {0.0f, 0.0f}, "Hatchet", arialFont, 5.0f, 0.0f)};
    chooseHatchetButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseHatchetButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseHatchetButton);
    Button* chooseSickleButton{new Button(ButtonFunction::ChooseEquipmentTypeSickle, {0.0f, 0.0f}, "Sickle", arialFont, 6.0f, 0.0f)};
    chooseSickleButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseSickleButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(chooseSickleButton);
    chooseMainHandWeaponOrToolAutoEquipTypeMenu->buttons.push_back(createNewCloseButton());
    equipMenu->subMenus.push_back(*chooseMainHandWeaponOrToolAutoEquipTypeMenu);
    Menu* chooseShieldAutoEquipTypeMenu{new Menu(arialFont)};
    chooseShieldAutoEquipTypeMenu->rectangle.setSize({800.0f, 600.0f});
    chooseShieldAutoEquipTypeMenu->rectangle.setFillColor(sf::Color::Black);
	chooseShieldAutoEquipTypeMenu->headline.setFont(arialFont);
    chooseShieldAutoEquipTypeMenu->headline.setCharacterSize(30);
    chooseShieldAutoEquipTypeMenu->headline.setFillColor(sf::Color::Blue);
    chooseShieldAutoEquipTypeMenu->parentMenu = equipMenu;
    Button* chooseNoneButton2{new Button(ButtonFunction::ChooseEquipmentTypeNone, {0.0f, 0.0f}, "None", arialFont, 0.0f, 0.0f)};
    chooseNoneButton2->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseNoneButton2->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseShieldAutoEquipTypeMenu->buttons.push_back(chooseNoneButton2);
    Button* chooseBucklerButton{new Button(ButtonFunction::ChooseEquipmentTypeBuckler, {0.0f, 0.0f}, "Buckler", arialFont, 1.0f, 0.0f)};
    chooseBucklerButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseBucklerButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseShieldAutoEquipTypeMenu->buttons.push_back(chooseBucklerButton);
    Button* chooseTowerShieldButton{new Button(ButtonFunction::ChooseEquipmentTypeTowerShield, {0.0f, 0.0f}, "Tower shield", arialFont, 2.0f, 0.0f)};
    chooseTowerShieldButton->alignmentType = ButtonAlignmentType::VerticalListUpperLeftBound;
    chooseTowerShieldButton->rectangle.setSize(chooseEquipmentTypeButtonSize);
    chooseShieldAutoEquipTypeMenu->buttons.push_back(chooseTowerShieldButton);
    chooseShieldAutoEquipTypeMenu->buttons.push_back(createNewCloseButton());
    equipMenu->subMenus.push_back(*chooseShieldAutoEquipTypeMenu);
    brotherMenu->subMenus.push_back(*equipMenu);

    Menu* positionMenu{new Menu(arialFont)};
    positionMenu->alignmentType = MenuAlignmentType::Top;
    positionMenu->rectangle.setSize({1650.0f, 430.0f});
    positionMenu->rectangle.setFillColor(sf::Color::Black);
	positionMenu->headline.setFont(arialFont);
    positionMenu->headline.setCharacterSize(30);
    positionMenu->headline.setFillColor(sf::Color::Blue);
    const sf::Vector2f posButtonSize{140.0f, 70.0f};
    Button* front1Button{new Button(ButtonFunction::ChoosePositionFront1, {0.0f, 0.0f}, "Front 1", arialFont, 1.0f, 0.0f)};
    front1Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front1Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(front1Button);
    Button* front2Button{new Button(ButtonFunction::ChoosePositionFront2, {0.0f, 0.0f}, "Front 2", arialFont, 1.0f, 1.0f)};
    front2Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front2Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(front2Button);
    Button* front3Button{new Button(ButtonFunction::ChoosePositionFront3, {0.0f, 0.0f}, "Front 3", arialFont, 1.0f, 2.0f)};
    front3Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front3Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(front3Button);
    Button* front4Button{new Button(ButtonFunction::ChoosePositionFront4, {0.0f, 0.0f}, "Front 4", arialFont, 1.0f, 3.0f)};
    front4Button->alignmentType = ButtonAlignmentType::HorizontalList;
    front4Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(front4Button);
    Button* noPosButton{new Button(ButtonFunction::ChooseNoPosition, {0.0f, 0.0f}, "- None -", arialFont, 1.0f, 4.0f)};
    noPosButton->alignmentType = ButtonAlignmentType::HorizontalList;
    noPosButton->rectangle.setSize(posButtonSize);
    noPosButton->textColor = &Atlas::closeButtonTextColor;
    noPosButton->highlightedTextColor = &Atlas::highlightedCloseButtonTextColor;
    positionMenu->buttons.push_back(noPosButton);
    Button* back1Button{new Button(ButtonFunction::ChoosePositionBack1, {0.0f, 0.0f}, "Back 1", arialFont, 1.0f, 5.0f)};
    back1Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back1Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(back1Button);
    Button* back2Button{new Button(ButtonFunction::ChoosePositionBack2, {0.0f, 0.0f}, "Back 2", arialFont, 1.0f, 6.0f)};
    back2Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back2Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(back2Button);
    Button* back3Button{new Button(ButtonFunction::ChoosePositionBack3, {0.0f, 0.0f}, "Back 3", arialFont, 1.0f, 7.0f)};
    back3Button->alignmentType = ButtonAlignmentType::HorizontalList;
    back3Button->rectangle.setSize(posButtonSize);
    positionMenu->buttons.push_back(back3Button);
    positionMenu->buttons.push_back(createNewCloseButton());
	positionMenu->linesTempText.setFont(arialFont);
	positionMenu->linesTempText.setCharacterSize(26);
	positionMenu->linesTempText.setFillColor(sf::Color::Blue);
    positionMenu->buttonColumnWidth = (float)Atlas::distanceBetweenPositions;
    positionMenu->parentMenu = brotherMenu;
    brotherMenu->subMenus.push_back(*positionMenu);

    Menu* roleMenu{new Menu(arialFont)};
    roleMenu->rectangle.setSize({650.0f, 680.0f});
    roleMenu->rectangle.setFillColor(sf::Color::Black);
	roleMenu->headline.setFont(arialFont);
    roleMenu->headline.setCharacterSize(30);
    roleMenu->headline.setFillColor(sf::Color::Blue);
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 0.0f, 0.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 1.0f, 0.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 2.0f, 0.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 3.0f, 0.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 4.0f, 0.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 0.0f, 1.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 1.0f, 1.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 2.0f, 1.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 3.0f, 1.0f));
    roleMenu->checkboxes.push_back(new Checkbox(checkboxSprite, 4.0f, 1.0f));
    roleMenu->buttons.push_back(createNewCloseButton());
    roleMenu->table.push_back({"", "Allowed"});
    roleMenu->table.push_back({"Active", "w/o Tool"});
    roleMenu->lines.push_back("Herb harvester");
    roleMenu->lines.push_back("Wood harvester");
    roleMenu->lines.push_back("Builder");
    roleMenu->lines.push_back("Wood crafter");
    roleMenu->lines.push_back("Spell bead crafter");
	roleMenu->linesTempText.setFont(arialFont);
	roleMenu->linesTempText.setCharacterSize(26);
	roleMenu->linesTempText.setFillColor(sf::Color::Blue);
    roleMenu->linesLineHeight = 60.0f;
    roleMenu->topContentMargin = 180.0f;
    roleMenu->topCheckboxMargin = -10.0f;
    roleMenu->topTableMargin = -100.0f;
    roleMenu->leftTableMargin = 320.0f;
    roleMenu->tableColumnWidth = 130.0f;
    roleMenu->rightContentMargin += 20.0f;
    roleMenu->parentMenu = brotherMenu;
    brotherMenu->subMenus.push_back(*roleMenu);

    Menu* statsMenu{new Menu(arialFont)};
    statsMenu->rectangle.setSize({900.0f, 850.0f});
    statsMenu->rectangle.setFillColor(sf::Color::Black);
	statsMenu->headline.setFont(arialFont);
    statsMenu->headline.setCharacterSize(30);
    statsMenu->headline.setFillColor(sf::Color::Blue);
    statsMenu->buttons.push_back(createNewCloseButton());
	statsMenu->linesTempText.setFont(arialFont);
	statsMenu->linesTempText.setCharacterSize(26);
	statsMenu->linesTempText.setFillColor(sf::Color::Blue);
    statsMenu->parentMenu = brotherMenu;
    statsMenu->tableColumnWidth = 480.0f;
    brotherMenu->subMenus.push_back(*statsMenu);

    Menu* skillsMenu{new Menu(arialFont)};
    skillsMenu->rectangle.setSize({450.0f, 680.0f});
    skillsMenu->rectangle.setFillColor(sf::Color::Black);
	skillsMenu->headline.setFont(arialFont);
    skillsMenu->headline.setCharacterSize(30);
    skillsMenu->headline.setFillColor(sf::Color::Blue);
    skillsMenu->buttons.push_back(createNewCloseButton());
	skillsMenu->linesTempText.setFont(arialFont);
	skillsMenu->linesTempText.setCharacterSize(26);
	skillsMenu->linesTempText.setFillColor(sf::Color::Blue);
    skillsMenu->parentMenu = brotherMenu;
    brotherMenu->subMenus.push_back(*skillsMenu);
};

void C_Engine::prepareInventoryMenu() {
    inventoryMenu = new Menu(arialFont);
    inventoryMenu->rectangle.setSize({1190.0f, 1000.0f});
    inventoryMenu->rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadUp{new ArrowHead(ArrowHeadAlignmentType::TopBound, ArrowHeadVariant::PointToTheTop, ButtonFunction::ScrollUp, {0.0f, 0.0f}, arrowHeadSprite)};
    arrowHeadUp->enabled = false;
    inventoryMenu->arrowHeads.push_back(arrowHeadUp);
    ArrowHead* arrowHeadDown{new ArrowHead(ArrowHeadAlignmentType::BottomBound, ArrowHeadVariant::PointToTheBottom, ButtonFunction::ScrollDown, {0.0f, 0.0f}, arrowHeadSprite)};
    inventoryMenu->arrowHeads.push_back(arrowHeadDown);
    inventoryMenu->headline.setFont(arialFont);
    inventoryMenu->headline.setCharacterSize(30);
    inventoryMenu->headline.setFillColor(sf::Color::Yellow);
    inventoryMenu->headline.setString("Inventory");
    inventoryMenu->scrollFrom = 0;
    inventoryMenu->scrollUntil = 23;
    inventoryMenu->scrollLimit = (unsigned int)((int)inventory.size() - 1 >= 0 ? (int)inventory.size() - 1 : 0);
    if (inventoryMenu->scrollUntil >= inventoryMenu->scrollLimit) {
        inventoryMenu->scrollUntil = inventoryMenu->scrollLimit;
        arrowHeadDown->enabled = false;
    }
    for (unsigned int i{0}; i < 24; i++) {
        InventoryCard* inventoryCard{new InventoryCard(inventoryCardSprite)};
        inventoryCard->rectangle.setSize({120.0f, 190.0f});
        inventoryCard->rectangle.setOutlineThickness(2.0f);
        inventoryCard->buttonFunction = ButtonFunction::ChooseItemByInventoryCard;
        inventoryCard->auxiliaryReferenceIndex = i;
        inventoryMenu->inventoryCards.push_back(inventoryCard);
    }
    inventoryMenu->linesTempText.setFont(arialFont);
	inventoryMenu->linesTempText.setCharacterSize(26);
	inventoryMenu->linesTempText.setFillColor(sf::Color::Yellow);
    inventoryMenu->topInventoryCardMargin = 190.0f;
    inventoryMenu->inventoryCardGapWidth = 8.0f;
    inventoryMenu->inventoryCardGapHeight = 8.0f;
    inventoryMenu->leftInventoryCardMargin = 88.0f;
    inventoryMenu->buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareSpellBeadOrbMenu() {
    spellBeadOrbMenu = new CraftingBuildingMenu(arialFont);
    spellBeadOrbMenu->rectangle.setSize({1400.0f, 1000.0f});
    spellBeadOrbMenu->rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    spellBeadOrbMenu->arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, arrowHeadSprite)};
    arrowHeadRight->enabled = false;
    spellBeadOrbMenu->arrowHeads.push_back(arrowHeadRight);
    spellBeadOrbMenu->headline.setFont(arialFont);
    spellBeadOrbMenu->headline.setCharacterSize(30);
    spellBeadOrbMenu->headline.setFillColor(sf::Color::Green);
    spellBeadOrbMenu->headline.setString("Spell bead orb");
    
    spellBeadOrbMenu->scrollFrom  = 0;
    spellBeadOrbMenu->scrollUntil = 7;
    spellBeadOrbMenu->scrollLimit = 7;
    for (unsigned int i{0}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(inventoryCardSprite)};
        inventoryCard->rectangle.setSize({110.0f, 150.0f});
        inventoryCard->buildingType = BuildingType::SpellBeadOrb;
        inventoryCard->buttonFunction = ButtonFunction::EnqueueItemRecipeIntoCraftingDeque;
        spellBeadOrbMenu->inventoryCards.push_back(inventoryCard);
    }
    InventoryCard* inventoryCard1{new InventoryCard(inventoryCardSprite)};
    inventoryCard1->rectangle.setSize({110.0f, 150.0f});
    inventoryCard1->buildingType = BuildingType::SpellBeadOrb;
    inventoryCard1->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
    inventoryCard1->auxiliaryReferenceIndex = 0;
    inventoryCard1->rectangle.setOutlineColor(sf::Color::Green);
    spellBeadOrbMenu->secondaryInventoryCards.push_back(inventoryCard1);
    for (unsigned int i{1}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(inventoryCardSprite)};
        inventoryCard->rectangle.setSize({88.0f, 120.0f});
        inventoryCard->buildingType = BuildingType::SpellBeadOrb;
        inventoryCard->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
        inventoryCard->auxiliaryReferenceIndex = i;
        spellBeadOrbMenu->secondaryInventoryCards.push_back(inventoryCard);
    }
    spellBeadOrbMenu->linesTempText.setFont(arialFont);
	spellBeadOrbMenu->linesTempText.setCharacterSize(26);
	spellBeadOrbMenu->linesTempText.setFillColor(sf::Color::Green);
    spellBeadOrbMenu->buttonColumnWidth = 275.0f;
    spellBeadOrbMenu->leftButtonMargin = 140.0f;
    spellBeadOrbMenu->topButtonMargin = 300.0f;
    spellBeadOrbMenu->topInventoryCardMargin = 400.0f;
    spellBeadOrbMenu->tableColumnWidth = 440.0f;
    spellBeadOrbMenu->inventoryCardGapWidth = 25.0f;
    Button* commitButton{new Button(ButtonFunction::CommitResourcesToConstruction, {0.0f, 0.0f}, "Commit", arialFont)};
    commitButton->rectangle.setSize({200.0f, commitButton->rectangle.getSize().y});
    spellBeadOrbMenu->buttons.push_back(commitButton);
    spellBeadOrbMenu->buttons.push_back(createNewCloseButton());
};

void C_Engine::prepareWorkshopMenu() {
    workshopMenu = new CraftingBuildingMenu(arialFont);
    workshopMenu->rectangle.setSize({1400.0f, 1000.0f});
    workshopMenu->rectangle.setFillColor(sf::Color::Black);
    ArrowHead* arrowHeadLeft{new ArrowHead(ArrowHeadAlignmentType::LeftBound, ArrowHeadVariant::PointToTheLeft, ButtonFunction::ScrollLeft, {0.0f, 0.0f}, arrowHeadSprite)};
    arrowHeadLeft->enabled = false;
    workshopMenu->arrowHeads.push_back(arrowHeadLeft);
    ArrowHead* arrowHeadRight{new ArrowHead(ArrowHeadAlignmentType::RightBound, ArrowHeadVariant::PointToTheRight, ButtonFunction::ScrollRight, {0.0f, 0.0f}, arrowHeadSprite)};
    arrowHeadRight->enabled = false;
    workshopMenu->arrowHeads.push_back(arrowHeadRight);
    workshopMenu->headline.setFont(arialFont);
    workshopMenu->headline.setCharacterSize(30);
    workshopMenu->headline.setFillColor(sf::Color::Yellow);
    workshopMenu->headline.setString("Workshop");
    
    workshopMenu->scrollFrom  = 0;
    workshopMenu->scrollUntil = 7;
    workshopMenu->scrollLimit = 7;
    for (unsigned int i{0}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(inventoryCardSprite)};
        inventoryCard->rectangle.setSize({110.0f, 150.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::Workshop;
        inventoryCard->buttonFunction = ButtonFunction::EnqueueItemRecipeIntoCraftingDeque;
        workshopMenu->inventoryCards.push_back(inventoryCard);
    }
    InventoryCard* inventoryCard1{new InventoryCard(inventoryCardSprite)};
    inventoryCard1->rectangle.setSize({110.0f, 150.0f});
    inventoryCard1->textRenderMode = TextRenderMode::ScrollOverRectangle;
    inventoryCard1->buildingType = BuildingType::Workshop;
    inventoryCard1->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
    inventoryCard1->auxiliaryReferenceIndex = 0;
    inventoryCard1->rectangle.setOutlineColor(sf::Color::Yellow);
    workshopMenu->secondaryInventoryCards.push_back(inventoryCard1);
    for (unsigned int i{1}; i < 8; i++) {
        InventoryCard* inventoryCard{new InventoryCard(inventoryCardSprite)};
        inventoryCard->rectangle.setSize({88.0f, 120.0f});
        inventoryCard->textRenderMode = TextRenderMode::ScrollOverRectangle;
        inventoryCard->buildingType = BuildingType::Workshop;
        inventoryCard->buttonFunction = ButtonFunction::UnqueueItemRecipeFromCraftingDeque;
        inventoryCard->auxiliaryReferenceIndex = i;
        workshopMenu->secondaryInventoryCards.push_back(inventoryCard);
    }
    workshopMenu->linesTempText.setFont(arialFont);
	workshopMenu->linesTempText.setCharacterSize(26);
	workshopMenu->linesTempText.setFillColor(sf::Color::Yellow);
    workshopMenu->buttonColumnWidth = 275.0f;
    workshopMenu->leftButtonMargin = 140.0f;
    workshopMenu->topButtonMargin = 300.0f;
    workshopMenu->topInventoryCardMargin = 400.0f;
    workshopMenu->tableColumnWidth = 440.0f;
    workshopMenu->inventoryCardGapWidth = 25.0f;
    Button* commitButton{new Button(ButtonFunction::CommitResourcesToConstruction, {0.0f, 0.0f}, "Commit", arialFont)};
    commitButton->rectangle.setSize({200.0f, commitButton->rectangle.getSize().y});
    workshopMenu->buttons.push_back(commitButton);
    workshopMenu->buttons.push_back(createNewCloseButton());
};

Button* C_Engine::createNewEquipButton(const ButtonFunction& _func, const float& _rowIndex, const float& _columnIndex) {
    Button* equipButton{new Button(_func, {0.0f, 0.0f}, "Equip", arialFont, _rowIndex, _columnIndex)};
    equipButton->alignmentType = ButtonAlignmentType::HorizontalList;
    equipButton->rectangle.setSize({140.0f, 70.0f});
    equipButton->disabledTextColor = &Atlas::invisibleColor;
    equipButton->disabledRectangleColor = &Atlas::invisibleColor;
    return equipButton;
};

Button* C_Engine::createNewCloseButton() {
    Button* closeButton{new Button(ButtonFunction::Escape, {0.0f, 0.0f}, "Close", arialFont)};
    closeButton->alignmentType = ButtonAlignmentType::LowerLeftCorner;
    closeButton->textColor = &Atlas::closeButtonTextColor;
    closeButton->highlightedTextColor = &Atlas::highlightedCloseButtonTextColor;
    closeButton->rectangle.setSize({140.0f, closeButton->rectangle.getSize().y});
    return closeButton;
};