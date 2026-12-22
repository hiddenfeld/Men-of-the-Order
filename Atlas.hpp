#pragma once
#include <iostream>
#include <map>
#include "SFML/Audio.hpp"
#include "SFML/Graphics.hpp"
#include "I_Equipment.hpp"
#include "I_Tool.hpp"
#include "AttackableType.hpp"
#include "BrotherRole.hpp"
#include "BuildingType.hpp"
#include "Difficulty.hpp"
#include "EquipmentType.hpp"
#include "Force.hpp"
#include "FrameName.hpp"
#include "ItemName.hpp"
#include "OrderType.hpp"
#include "RandomIntFromZeroTo.cpp"
#include "RenderPose.hpp"
#include "ResourceType.hpp"
#include "SoundOrigin.hpp"
#include "SoundReason.hpp"
#include "SpriteName.hpp"
#include "ToolType.hpp"

using sf::IntRect;

struct Atlas {
	static sf::Color pleasentNotificationTextFillColor;
	static sf::Color warningNotificationTextFillColor;
	static sf::Color unpleasentNotificationTextFillColor;
	static sf::Color disabledButtonRectangleColor;
	static sf::Color buttonRectangleColor;
	static sf::Color highlightedButtonRectangleColor;
	static sf::Color disabledButtonTextColor;
	static sf::Color buttonTextColor;
	static sf::Color highlightedButtonTextColor;
	static sf::Color closeButtonTextColor;
	static sf::Color highlightedCloseButtonTextColor;
	static sf::Color highlightedArrowHeadColor;
	static sf::Color invisibleColor;
	static sf::Color arrowHeadColor;
	static sf::Color disabledArrowHeadColor;
	static sf::Color inventoryCardRectangleFillColor;
	static sf::Color inventoryCardRectangleOutlineColor;
	static sf::Color brotherHealthBarColor;
	static sf::Color brotherHealthBarBackgroundColor;
	static sf::Color monsterHealthBarColor;
	static sf::Color monsterHealthBarBackgroundColor;
	static bool loaded;
	static float distanceBetweenPositions;
	static int woodNeededPerConstruction;
	static std::map<SpriteName, sf::Texture> textures;
	static std::map<SpriteName, sf::Texture> textureOverlays;
	static std::map<std::pair<SpriteName, OrderType>, sf::Vector2i> mainHandAttachmentCoordinatesOLD;
	static std::map<std::pair<SpriteName, RenderPose>, sf::Vector2i> mainHandAttachmentCoordinates;
	static std::map<std::pair<SpriteName, RenderPose>, float> mainHandAttachmentRotations;
	static std::map<SpriteName, sf::Vector2i> shieldAttachmentCoordinates;
	static std::map<SpriteName, IntRect> spriteBounds;
	static std::map<SpriteName, std::map<EquipmentType, std::map<OrderType, RenderPose>>> animatedSpritePoses;
	static std::map<SpriteName, std::map<RenderPose, IntRect>> renderPoseIntRects;
	static std::map<ItemName, std::string> itemDescriptions;
	static std::map<BuildingType, SpriteName> buildingTypeSpriteNames;
	static std::map<ItemName, SpriteName> itemNameSpriteNames;
	static std::map<ItemName, SpriteName> itemNameInventorySpriteNames;
	static std::map<ItemName, EquipmentType> itemNameEquipmentTypes;
	static std::map<ItemName, ResourceType> itemNameResourceTypes;
	static std::map<ItemName, ToolType> itemNameToolTypes;
	static std::map<ItemName, int> itemNameStrength;
	static std::map<ItemName, float> itemNameBlockAcceleration;
	static std::map<ItemName, float> itemNameSlowDown;
	static std::map<ItemName, int> itemNameAttackRangeExtra;
	static std::map<ItemName, float> itemNameSwingSpeedExtra;
	static std::map<ItemName, float> itemNameProjectileSpeedExtra;
	static std::map<Difficulty, std::map<AttackableType, int>> difficultyAttackableHp;
	static std::map<Difficulty, std::map<AttackableType, int>> difficultyAttackableMovementSpeed;
	static std::map<Difficulty, std::map<AttackableType, int>> difficultyAttackableAttackRange;
	static std::map<Difficulty, std::map<AttackableType, float>> difficultyAttackableSwingSpeed;
	static std::map<Difficulty, std::map<AttackableType, float>> difficultyAttackableSwingRecoverySpeed;
	static std::map<Difficulty, std::map<AttackableType, float>> difficultyAttackableBlockSpeed;
	static std::map<Difficulty, std::map<AttackableType, float>> difficultyAttackableHarvestSpeed;
	static std::map<std::pair<SoundOrigin, SoundReason>, std::vector<sf::SoundBuffer>> bufferedSounds;
	static std::map<BuildingType, std::map<ItemName, std::map<ResourceType, int>>> recipes;

	static void load();
	static void loadAnimatedSpritePoses();
	static void loadRenderPoseIntRects();
	static void loadSounds();
	static void loadSoundBuffer(sf::SoundBuffer&, const std::string&);
	static void loadSpriteBounds();
	static void loadTexturesAndTheirOverlays();
	static bool forcesAreEnemies(const Force&, const Force&);
	static bool rollChanceToSucceed(const int&);
	static bool rollChanceToImprove(const int&);
	static int calculateChanceToImprove(const int&);
	static int calculateExperiencePointGainForSkill(const int&);
	static sf::Texture newTexture(const std::string&);
	static bool toolTypeFitsResourceType(const ToolType&, const ResourceType&);
	static bool equipmentFitsBrotherRole(I_Equipment*, const BrotherRole&);
};