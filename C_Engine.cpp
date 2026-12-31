#include "C_Engine.hpp"

C_Engine::C_Engine()
    :   healConfigOrb({0.0f, 0.0f}, &castingSpeedSetting, &healingStrength)
{
    Vector2f resolution(
        {(float)VideoMode::getDesktopMode().size.x,
         (float)VideoMode::getDesktopMode().size.y}
    );
    window.create(
        VideoMode({(unsigned int)(((int)(resolution.x) * 3) / 4),
                   (unsigned int)(((int)(resolution.y) * 3) / 4)}),
        "Men of the Order",
        Style::Default,
        State::Windowed
    );
    window.setVerticalSyncEnabled(true);
    window.setMouseCursorVisible(false);
    xRenderBoundary = 750;

    if (!arialFont.openFromFile("arial.ttf"))
        std::cout << "ERROR in C_Engine.cpp->C_Engine::C_Engine on line #" << __LINE__ << ". Couldn't load font from file 'arial.ttf'." << std::endl;
    debugText = new sf::Text(arialFont);
    helpText = new sf::Text(arialFont);
    zoneTitleText = new sf::Text(arialFont);
    zoneTitleText->setCharacterSize(40);
    zoneTitleText->setFillColor(sf::Color::White);
    playerPosition = {0.0f, 400.0f};
    Atlas::load();
    altButtonDown = false;
    debugModeEnabled = false;
    f2ButtonDown = true;
    
    for (unsigned int i{0}; i < (int)ResourceType::COUNT; i++) {
        stockpileResources.insert({static_cast<ResourceType>(i), 0});
        partyResources.insert({static_cast<ResourceType>(i), 0});
    }
    for (unsigned int i{0}; i <= 6; i++)
        party.insert({i, NULL});
    clearLevel();
    currentLocation = TravelLocation::Campsite;
    learningSetting = LearningSetting::Incremental;

    spellBeadOrb = new Building(this, BuildingType::SpellBeadOrb);
    spellBeadOrb->position = {580.0f, 270.0f};
    spellBeadOrb->leftContainsMouseAtCorrector = -75;
	spellBeadOrb->rightContainsMouseAtCorrector = -40;
	spellBeadOrb->topContainsMouseAtCorrector = 250;
	spellBeadOrb->bottomContainsMouseAtCorrector = 275;
    workshop = new Building(this, BuildingType::Workshop);
    workshop->position = {-600.0f, 220.0f};
    workshop->leftContainsMouseAtCorrector = -100;
	workshop->rightContainsMouseAtCorrector = -100;
	workshop->topContainsMouseAtCorrector = 175;
	workshop->bottomContainsMouseAtCorrector = 215;

    prepareSprites();
    prepareResourceIcons();
    prepareMenus();
    mainMenu->open = true;
};

void C_Engine::start() {
    Clock clock;
    resetViewsAndRenderBounds();
    while (window.isOpen()) {
        Time dt{clock.restart()};
        float elapsedSeconds{dt.asSeconds()};
        if (elapsedSeconds > 0.05f)
            elapsedSeconds = 0.05f;
        relativeMousePosition = {(int)(Mouse::getPosition().x - window.getPosition().x -  8 - (gameWorldView.getSize().x / 2) + gameWorldView.getCenter().x),
                                 (int)(Mouse::getPosition().y - window.getPosition().y - 30 - (gameWorldView.getSize().y / 2) + gameWorldView.getCenter().y)};
        input();
        update(elapsedSeconds);
        draw();
    }
};

Building* C_Engine::getSpellBeadOrb() {
    return spellBeadOrb;
};

Building* C_Engine::getWorkshop() {
    return workshop;
};

std::vector<Brother*>* C_Engine::getBrothers() {
    return &brothers;
};

std::vector<CursingDevil*>* C_Engine::getCursingDevils() {
    return &cursingDevils;
};

std::vector<WebbingDevil*>* C_Engine::getEightLeggedDevils() {
    return &eightLeggedDevils;
};

std::vector<Goblin*>* C_Engine::getGoblins() {
    return &goblins;
};

std::vector<GoblinMage*>* C_Engine::getGoblinMages() {
    return &goblinMages;
};

std::vector<Webbing*>* C_Engine::getWebbings() {
    return &webbings;
};

std::vector<WebbingDevil*>* C_Engine::getWebbingDevils() {
    return &webbingDevils;
};

std::vector<InteractibleDoodad*>* C_Engine::getInteractibleDoodads() {
    return &interactibleDoodads;
};

std::map<ResourceType, int>* C_Engine::getStockpile() {
    return &stockpileResources;
};

void C_Engine::acknowledgeHarvestInitiation(Brother* _brother) {
    alertWebbingDevil(_brother);
};

void C_Engine::acknowledgeHarvest(InteractibleDoodad* _interactibleDoodad, const int& _amount) {
    partyResources.at(_interactibleDoodad->resourceType) += _amount;
    switch (_interactibleDoodad->resourceType) {
        case ResourceType::Wood:
        case ResourceType::ShadeWood:
            SoundManager::playSound({SoundOrigin::Brother, SoundReason::HarvestWood         }, getVolume(_interactibleDoodad->position));
            break;
        case ResourceType::Herbs:
            SoundManager::playSound({SoundOrigin::Brother, SoundReason::HarvestHerbs        }, getVolume(_interactibleDoodad->position));
            break;
        case ResourceType::SpiderSilk:
            SoundManager::playSound({SoundOrigin::Brother, SoundReason::HarvestSpiderSilk   }, getVolume(_interactibleDoodad->position));
            break;
        default:
            std::cout << "ERROR in C_Engine::acknowledgeHarvest on line #" << __LINE__ << ". Unknown resourceType." << std::endl;
            break;
    };
    _interactibleDoodad->remainingHarvestAmount -= 100;
};

I_Unit* C_Engine::ascertainClosestValidAttackTargetForMonster(I_Unit* _monster) {
    float shortestDistance{99999.0f};
    I_Unit* closestTarget{NULL};
    if (currentLocation == TravelLocation::Campsite) {
        for (unsigned int i{0}; i < brothers.size(); i++)
            if (   brothers.at(i) != NULL
                && brothers.at(i)->hp > 0
                && !brothers.at(i)->webbed)
            {
                float distanceToBrother{std::abs(_monster->position.x - brothers.at(i)->position.x)};
                if (distanceToBrother < shortestDistance) {
                    shortestDistance = distanceToBrother;
                    closestTarget = brothers.at(i);
                }
            }
    } else
        for (unsigned int i{0}; i < party.size(); i++)
            if (   party.at(i) != NULL
                && party.at(i)->hp > 0
                && !party.at(i)->webbed)
            {
                float distanceToPartyMember{std::abs(_monster->position.x - party.at(i)->position.x)};
                if (distanceToPartyMember < shortestDistance) {
                    shortestDistance = distanceToPartyMember;
                    closestTarget = party.at(i);
                }
            }
    return closestTarget;
};

void C_Engine::notifyAboutBrotherChange(Brother* _brother, Notification* _notification) {
    if (_notification != NULL)
        notifications.push_back(_notification);
    if (   brotherMenu->open
        && brotherMenu->brother == _brother)
        refreshBrotherMenu(_brother);
};

void C_Engine::notifyAboutInventoryChange() {
    if (inventoryMenu->open)
        refreshInventoryMenu();
};

void C_Engine::notifyAboutConstructionProgress(Building* _building, Notification* _notification) {
    if (_notification != NULL)
        notifications.push_back(_notification);
    if (_building == spellBeadOrb)
        refreshSpellBeadOrbMenu();
    else if (_building == workshop)
        refreshWorkshopMenu();
    if (currentLocation == TravelLocation::Campsite)
        SoundManager::playSound({SoundOrigin::Brother, SoundReason::BuildingHammerHit}, getVolume(workshop->position));
};

void C_Engine::notifyAboutWorkshopCraftingProgress(Notification* _notification) {
    if (_notification != NULL)
        notifications.push_back(_notification);
    if (currentLocation == TravelLocation::Campsite)
        SoundManager::playSound({SoundOrigin::Brother, SoundReason::CraftingHammerHit}, getVolume(workshop->position));
    refreshWorkshopMenu();
};
void C_Engine::notifyAboutSpellBeadOrbCraftingProgress(Notification* _notification) {
    if (_notification != NULL)
        notifications.push_back(_notification);
    if (currentLocation == TravelLocation::Campsite)
        SoundManager::playSound({SoundOrigin::Brother, SoundReason::SpellBeadCrafterHit}, getVolume(spellBeadOrb->position));
    refreshSpellBeadOrbMenu();
};

void C_Engine::createNewItemFromCraftingProcessAndPushItIntoTheInventory(CraftingProcess* _cp) {
    inventory.push_back(createItem(*_cp));
    refreshInventoryMenu();
};

void C_Engine::launchArrow(Arrow* _arrow) {
    arrows.push_back(_arrow);
    SoundManager::playSound({SoundOrigin::Arrow, SoundReason::Spawn}, getVolume(_arrow->position));
};

void C_Engine::launchSpellOrb(SpellOrb* _orb) {
    if (   _orb->type == SpellOrbType::Fireball
        || _orb->type == SpellOrbType::GravityFireball)
        SoundManager::playSound({SoundOrigin::Fireball, SoundReason::Spawn}, getVolume(_orb->position));
    spellOrbs.push_back(_orb);
};

int C_Engine::getWorldViewCenterY() {
    return (int)gameWorldView.getCenter().y;
};

float C_Engine::getLeftEdgeOfTheMap() {
    return leftEdgeOfTheMap;
};

float C_Engine::getRightEdgeOfTheMap() {
    return rightEdgeOfTheMap;
};

std::vector<I_Equipment*>* C_Engine::getInventory() {
    return &inventory;
};

TravelLocation C_Engine::getCurrentLocation() {
    return currentLocation;
};

bool C_Engine::gotAnArrowForAnArcherToShoot(Brother* _brother) {
    if (  !_brother->inParty
        && stockpileResources.at(ResourceType::Arrows) > 0)
        return true;
    if (   _brother->inParty
        && currentLocation != TravelLocation::Campsite
        && partyResources.at(ResourceType::Arrows) > 0)
        return true;
    if (   currentLocation == TravelLocation::Campsite
        && stockpileResources.at(ResourceType::Arrows) > 0)
        return true;
    return false;
};

void C_Engine::consumeResources(
    Brother* _consumingBrother,
    const ResourceType& _resourceType,
    const int& _amount)
{
    if (_consumingBrother != NULL) {
        if (   _consumingBrother->inParty
            && currentLocation != TravelLocation::Campsite)
        {
            partyResources.at(_resourceType) -= _amount;
        } else {
            stockpileResources.at(_resourceType) -= _amount;
        }
    } else {
        if (currentLocation != TravelLocation::Campsite)
        {
            partyResources.at(_resourceType) -= _amount;
        } else {
            stockpileResources.at(_resourceType) -= _amount;
        }
    }
};

LearningSetting C_Engine::getLearningSetting() {
    return learningSetting;
};

void C_Engine::receiveNewWebbing(Webbing* _newWebbing) {
    webbings.push_back(_newWebbing);
};

void C_Engine::refundArrowToParty() {
    partyResources.at(ResourceType::Arrows)++;
};

void C_Engine::refundArrowToStockpile() {
    stockpileResources.at(ResourceType::Arrows)++;
};

void C_Engine::marry(Brother* _brother, I_Equipment* _equipment) {
    switch (_equipment->type) {
        case EquipmentType::Bow:
        case EquipmentType::MagicStaff:
        case EquipmentType::LongRangeMeleeWeapon:
        case EquipmentType::ShortRangeMeleeWeapon:
        case EquipmentType::Tool: {
            if (_brother->mainHandWeaponOrTool != NULL)
                divorce(_brother, _brother->mainHandWeaponOrTool);
            _brother->equipMainHandWeaponOrTool(_equipment);
            break;
        }
        case EquipmentType::Buckler:
        case EquipmentType::TowerShield: {
            if (_brother->shield != NULL)
                divorce(_brother, _brother->shield);
            _brother->equipShield(static_cast<Shield*>(_equipment));
            break;
        }
        default:
            std::cout << "ERROR in C_Engine::marry on line #" << __LINE__ << ". Unknown equipmentType." << std::endl;
            break;
    };
    if (_equipment->brother != NULL)
        divorce(_equipment->brother, _equipment);
    _equipment->brother = _brother;
};

void C_Engine::divorce(Brother* _brother, I_Equipment* _equipment) {
    if (_brother->mainHandWeaponOrTool == _equipment)
        _brother->unequipMainHandWeaponOrTool();
    else if (_brother->shield == _equipment)
        _brother->unequipShield();
    if (currentLocation != TravelLocation::Campsite)
        _equipment->wasUnequippedDuringAdventure = true;
    if (_equipment->brother == _brother)
        _equipment->brother = NULL;
};

void C_Engine::alertWebbingDevil(Brother* _brother) {
    if (   currentLocation == TravelLocation::WebbyWoods
        || currentLocation == TravelLocation::HardWebbyWoods)
    {   
        if (spawnWebbingDevilCooldown <= 0.0f) {
            spawnWebbingDevilCooldown += 300.0f;
            float xSummandOrSubtrahend{0.0f};
            if (playerPosition.x < _brother->position.x)
                xSummandOrSubtrahend = 200.0f;
            else 
                xSummandOrSubtrahend = -200.0f;
            webbingDevils.push_back(new WebbingDevil(this, _brother, {_brother->position.x + xSummandOrSubtrahend, 520.0f}, {_brother->position.x - xSummandOrSubtrahend * 3.0f, 520.0f}, {_brother->position.x + xSummandOrSubtrahend * 3.0f, 520.0f}, xSummandOrSubtrahend < 0.0f));
            SoundManager::playSound({SoundOrigin::WebbingDevil, SoundReason::Spawn}, std::abs(_brother->position.x - playerPosition.x));
        } else {
             spawnWebbingDevilCooldown -= 5.0f;
             if (spawnWebbingDevilCooldown < 0.0f)
                 spawnWebbingDevilCooldown = 0.0f;
        }
    }
};

void C_Engine::killAndDisarmWebbedBrothers() {
    for (unsigned int i{0}; i < brothers.size(); i++) {
        if (brothers.at(i)->webbed) {
            brothers.at(i)->webbed = false;
            brothers.at(i)->die();
            if (brothers.at(i)->shield != NULL) {
                brothers.at(i)->shield->durability = 0;
                Shield* brokenShield{brothers.at(i)->shield};
                divorce(brothers.at(i), brothers.at(i)->shield);
                notifyAboutBrokenEquipment(&brothers.at(i)->name, brokenShield);
            }
            if (brothers.at(i)->mainHandWeaponOrTool != NULL) {
                brothers.at(i)->mainHandWeaponOrTool->durability = 0;
                I_Equipment* mainHand{brothers.at(i)->mainHandWeaponOrTool};
                divorce(brothers.at(i), brothers.at(i)->mainHandWeaponOrTool);
                notifyAboutBrokenEquipment(&brothers.at(i)->name, mainHand);
            }
        }
    }
};

void C_Engine::resetLevelCooldowns() {
    spawnWebbingDevilCooldown = 0.0f;
    inMissionSecondsClock = 0.0f;
    inMissionMinutesClock = 0;
    respawnTriggeredAt = 0;
};

void C_Engine::notifyAboutBrokenEquipment(std::string* _name, I_Equipment* _eq) {
	std::string notificationText{};
	if (_eq->brother != NULL)
		notificationText = "Brother " + _eq->brother->name + "'s ";
    else if (_name != NULL)
        notificationText = "Brother " + *_name + "'s ";
	notificationText = notificationText + convertEquipmentTypeToString(_eq->type) + " has broken";
	notifications.push_back(new Notification(notificationText, &Atlas::warningNotificationTextFillColor));
    updateInventory();
};

I_Equipment* C_Engine::createItem(const CraftingProcess& _cp) {
    return createItem(_cp.itemName, _cp.overAllAccumulatedDurability);
};

I_Equipment* C_Engine::createItem(const ItemName& _itemName, const int& _durability) {
    int durability{_durability};
    if (durability == 0)
        durability++;
	I_Equipment* item{NULL};
	switch (_itemName) {
        case ItemName::FireStaff:
            item = new FireStaff(_itemName, durability, Atlas::itemNameStrength.at(_itemName), Atlas::itemNameAttackRangeExtra.at(_itemName));
            break;
		case ItemName::ShadewoodShortBow:
		case ItemName::ShadewoodLongBow:
			item = new Bow(_itemName, durability, Atlas::itemNameStrength.at(_itemName), Atlas::itemNameAttackRangeExtra.at(_itemName), Atlas::itemNameSwingSpeedExtra.at(_itemName), Atlas::itemNameProjectileSpeedExtra.at(_itemName));
			break;
		case ItemName::WoodenHammer:
			item = new Hammer(_itemName, durability);
			break;
		case ItemName::WoodenHatchet:
			item = new Hatchet(_itemName, durability);
			break;
		case ItemName::WoodenBuckler:
			item = new Shield(_itemName, durability, Atlas::itemNameStrength.at(_itemName));
			break;
		case ItemName::WoodenSickle:
			item = new Sickle(_itemName, durability);
			break;
		case ItemName::WoodenSpear:
			item = new Spear(_itemName, durability, Atlas::itemNameStrength.at(_itemName), Atlas::itemNameAttackRangeExtra.at(_itemName));
			break;
		case ItemName::WoodenSword:
			item = new Sword(_itemName, durability, Atlas::itemNameStrength.at(_itemName));
			break;
		case ItemName::WoodenTowerShield:
			item = new Shield(_itemName, durability, Atlas::itemNameStrength.at(_itemName), Atlas::itemNameBlockAcceleration.at(_itemName), Atlas::itemNameSlowDown.at(_itemName));
			break;
		default:
			std::cout << "ERROR in C_Engine.cpp->C_Engine::createItem on line #" << __LINE__ << ". Unknown itemName." << std::endl;
			break;
	};
	return item;
};

float C_Engine::getVolume(const sf::Vector2f& _position) {
    return calculateDistance(_position, playerPosition) / 2.0f;
};