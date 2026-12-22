#include "Atlas.hpp"

sf::Color Atlas::buttonRectangleColor				{  50,  50,  50, 255};
sf::Color Atlas::buttonTextColor					{ 100, 100, 205, 255};
sf::Color Atlas::disabledButtonRectangleColor		{  25,  25,  25, 255};
sf::Color Atlas::disabledButtonTextColor			{  75,  75, 155, 255};
sf::Color Atlas::highlightedButtonRectangleColor	{  70,  70,  70, 255};
sf::Color Atlas::highlightedButtonTextColor			{ 200, 200, 255, 255};
sf::Color Atlas::pleasentNotificationTextFillColor  { 100, 255, 100, 255};
sf::Color Atlas::warningNotificationTextFillColor   { 255, 255, 100, 255};
sf::Color Atlas::unpleasentNotificationTextFillColor{ 255, 125, 125, 255};
sf::Color Atlas::closeButtonTextColor				{ 255, 105, 105, 255};
sf::Color Atlas::highlightedCloseButtonTextColor	{ 255, 175, 175, 255};
sf::Color Atlas::highlightedArrowHeadColor			{ 200, 200, 255, 255};
sf::Color Atlas::invisibleColor						{ 255, 255, 255,   0};
sf::Color Atlas::arrowHeadColor						{ 100, 100, 205, 255};
sf::Color Atlas::disabledArrowHeadColor				{  75,  75,  75, 255};
sf::Color Atlas::inventoryCardRectangleFillColor	{   0,   0,   0, 255};
sf::Color Atlas::inventoryCardRectangleOutlineColor	{ 125, 125, 125, 255};
sf::Color Atlas::brotherHealthBarColor				{ 100, 100, 250, 255};
sf::Color Atlas::brotherHealthBarBackgroundColor	{ 150,   0,   0, 150};
sf::Color Atlas::monsterHealthBarColor				{ 175, 175,   0, 255};
sf::Color Atlas::monsterHealthBarBackgroundColor	{ 150, 150, 150, 150};

bool Atlas::loaded{false};
float Atlas::distanceBetweenPositions{175.0f};
int Atlas::woodNeededPerConstruction{50};
std::map<SpriteName, sf::Texture> Atlas::textures;
std::map<SpriteName, sf::Texture> Atlas::textureOverlays;
std::map<std::pair<SpriteName, OrderType>, sf::Vector2i> Atlas::mainHandAttachmentCoordinatesOLD;
std::map<std::pair<SpriteName, RenderPose>, sf::Vector2i> Atlas::mainHandAttachmentCoordinates;
std::map<std::pair<SpriteName, RenderPose>, float> Atlas::mainHandAttachmentRotations;
std::map<SpriteName, sf::Vector2i> Atlas::shieldAttachmentCoordinates;
std::map<SpriteName, IntRect> Atlas::spriteBounds;
std::map<SpriteName, std::map<EquipmentType, std::map<OrderType, RenderPose>>> Atlas::animatedSpritePoses;
std::map<SpriteName, std::map<RenderPose, IntRect>> Atlas::renderPoseIntRects;
std::map<ItemName, std::string> Atlas::itemDescriptions;
std::map<BuildingType, SpriteName> Atlas::buildingTypeSpriteNames;
std::map<ItemName, SpriteName> Atlas::itemNameSpriteNames;
std::map<ItemName, SpriteName> Atlas::itemNameInventorySpriteNames;
std::map<ItemName, EquipmentType> Atlas::itemNameEquipmentTypes;
std::map<ItemName, ResourceType> Atlas::itemNameResourceTypes;
std::map<ItemName, ToolType> Atlas::itemNameToolTypes;
std::map<ItemName, int> Atlas::itemNameStrength;
std::map<ItemName, float> Atlas::itemNameBlockAcceleration;
std::map<ItemName, float> Atlas::itemNameSlowDown;
std::map<ItemName, int> Atlas::itemNameAttackRangeExtra;
std::map<ItemName, float> Atlas::itemNameSwingSpeedExtra;
std::map<ItemName, float> Atlas::itemNameProjectileSpeedExtra;
std::map<Difficulty, std::map<AttackableType, int>> Atlas::difficultyAttackableHp;
std::map<Difficulty, std::map<AttackableType, int>> Atlas::difficultyAttackableMovementSpeed;
std::map<Difficulty, std::map<AttackableType, int>> Atlas::difficultyAttackableAttackRange;
std::map<Difficulty, std::map<AttackableType, float>> Atlas::difficultyAttackableSwingSpeed;
std::map<Difficulty, std::map<AttackableType, float>> Atlas::difficultyAttackableSwingRecoverySpeed;
std::map<Difficulty, std::map<AttackableType, float>> Atlas::difficultyAttackableBlockSpeed;
std::map<Difficulty, std::map<AttackableType, float>> Atlas::difficultyAttackableHarvestSpeed;
std::map<std::pair<SoundOrigin, SoundReason>, std::vector<sf::SoundBuffer>> Atlas::bufferedSounds;
std::map<BuildingType, std::map<ItemName, std::map<ResourceType, int>>> Atlas::recipes;

bool Atlas::forcesAreEnemies(const Force& _blue, const Force& _red) {
	if (_blue == Force::MenOfTheOrder) {
		if (_red == Force::Monsters)
			return true;
	} else if (_blue == Force::Monsters) {
		if (_red == Force::MenOfTheOrder)
			return true;
	}
	return false;
};

bool Atlas::rollChanceToSucceed(const int& _chanceToSucceed) {
	if (_chanceToSucceed >= 100)
		return true;
	if (_chanceToSucceed <=   0)
		return false;
	return _chanceToSucceed >= 1 + randomIntFromZeroTo(99);
};

bool Atlas::rollChanceToImprove(const int& _skillLevel) {
	if (_skillLevel >= 100)
		return false;
	if (_skillLevel <=   0)
		return true;
	return calculateChanceToImprove(_skillLevel) >= 1 + randomIntFromZeroTo(9999);
};

int Atlas::calculateExperiencePointGainForSkill(const int& _skillLevel) {
	if (_skillLevel >= 100)
		return 0;
	if (_skillLevel <=   0)
		return 10000;
	return calculateChanceToImprove(_skillLevel);
};

/*
 Returns the chance to improve at a skill.
 
 Input parameter: const int& _chanceToSucceed
 Return value: The chance to improve as an integer * 100
			   So 100%  is returned as 10000
			   and 13% are returned as  1300
*/
int Atlas::calculateChanceToImprove(const int& _chanceToSucceed) {
	return (int)std::pow(100 - _chanceToSucceed, 2);
};

sf::Texture Atlas::newTexture(const std::string& _path) {
	sf::Texture texture;
	if (!texture.loadFromFile(_path))
		std::cout << "ERROR in Atlas.cpp->Atlas::newTexture on line #" << __LINE__ << ". Couldn't load texture from file '" << _path << "'." << std::endl;
	return texture;
};

bool Atlas::toolTypeFitsResourceType(
	const ToolType&     _toolType,
	const ResourceType& _resourceType)
{
	if (   _toolType     == ToolType::Hatchet
		&& (   _resourceType == ResourceType::Wood
			|| _resourceType == ResourceType::ShadeWood))
		return true;
	if (   _toolType     == ToolType::Sickle
		&& (   _resourceType == ResourceType::Herbs
			|| _resourceType == ResourceType::SpiderSilk))
		return true;
	return false;
};

bool Atlas::equipmentFitsBrotherRole(
	I_Equipment* _equipment,
	const BrotherRole& _brotherRole)
{
	if (_brotherRole == BrotherRole::SpellBeadCrafter)
		return true;
	if (_equipment == NULL)
		return false;
	if (_equipment->type != EquipmentType::Tool)
		return false;
	switch (static_cast<I_Tool*>(_equipment)->toolType) {
		case ToolType::Hammer:
			return _brotherRole == BrotherRole::WoodCrafter
				|| _brotherRole == BrotherRole::Builder;
		case ToolType::Hatchet:
			return _brotherRole == BrotherRole::WoodHarvester;
		case ToolType::Sickle:
			return _brotherRole == BrotherRole::HerbHarvester;
		default:
			std::cout << "ERROR in Atlas.cpp->Atlas::toolTypeFitsBrotherRole in line #" << __LINE__ << ". Unknown toolType." << std::endl;
			break;
	};
	return false;
};