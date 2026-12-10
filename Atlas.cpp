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

bool Atlas::loaded{false};
int Atlas::distanceBetweenPositions{175};
int Atlas::woodNeededPerConstruction{50};
std::map<SpriteName, sf::Texture> Atlas::textures;
std::map<SpriteName, sf::Texture> Atlas::textureOverlays;
std::map<std::pair<SpriteName, OrderType>, sf::Vector2i> Atlas::mainHandAttachmentCoordinates;
std::map<SpriteName, sf::Vector2i> Atlas::shieldAttachmentCoordinates;
std::map<SpriteName, IntRect> Atlas::spriteBounds;
std::map<ItemName, std::string> Atlas::itemDescriptions;
std::map<BuildingType, SpriteName> Atlas::buildingTypeSpriteNames;
std::map<ItemName, SpriteName> Atlas::itemNameSpriteNames;
std::map<ItemName, EquipmentType> Atlas::itemNameEquipmentTypes;
std::map<ItemName, ResourceType> Atlas::itemNameResourceTypes;
std::map<ItemName, ToolType> Atlas::itemNameToolTypes;
std::map<ItemName, int> Atlas::itemNameStrength;
std::map<ItemName, float> Atlas::itemNameBlockAcceleration;
std::map<ItemName, float> Atlas::itemNameSlowDown;
std::map<ItemName, int> Atlas::itemNameAttackRangeExtra;
std::map<std::pair<SoundOrigin, SoundReason>, std::vector<sf::SoundBuffer>> Atlas::bufferedSounds;
std::map<BuildingType, std::map<ItemName, std::map<ResourceType, int>>> Atlas::recipes;

void Atlas::load() {
	if (loaded) {
		return;
	}
	loaded = true;

	textures.insert({SpriteName::Arrow					, newTexture("spritesheets/arrow.png"					)});
	textures.insert({SpriteName::Arrows					, newTexture("spritesheets/arrows.png"					)});
	textures.insert({SpriteName::ArrowsResourceIcon		, newTexture("spritesheets/arrowsResourceIcon.png"		)});
	textures.insert({SpriteName::ArrowHead				, newTexture("spritesheets/arrow head.png"				)});
	textures.insert({SpriteName::Bush					, newTexture("spritesheets/bush.png"					)});
	textures.insert({SpriteName::CampsiteBackground		, newTexture("spritesheets/campsite.jpg"				)});
	textures.insert({SpriteName::Cursor					, newTexture("spritesheets/cursor.png"					)});
	textures.insert({SpriteName::DirtRoadInTheWoods		, newTexture("spritesheets/dirtRoadInTheWoods.jpg"		)});
	textures.insert({SpriteName::Goblin					, newTexture("spritesheets/goblin.png"					)});
	textures.insert({SpriteName::GoblinMage				, newTexture("spritesheets/goblin mage.png"				)});
	textures.insert({SpriteName::Harvester				, newTexture("spritesheets/harvester.png"				)});
	textures.insert({SpriteName::HealConfigOrb			, newTexture("spritesheets/heal config orb.png"			)});
	textures.insert({SpriteName::HerbResourceIcon		, newTexture("spritesheets/herb resource icon.png"		)});
	textures.insert({SpriteName::Log					, newTexture("spritesheets/log.png"						)});
	textures.insert({SpriteName::SpellBeadOrb			, newTexture("spritesheets/spell bead orb.png"			)});
	textures.insert({SpriteName::Protector				, newTexture("spritesheets/protector.png"				)});
	textures.insert({SpriteName::SpellBeadResourceIcon	, newTexture("spritesheets/spell bead resource icon.png")});
	textures.insert({SpriteName::Squire					, newTexture("spritesheets/squire.png"					)});
	textures.insert({SpriteName::Tree					, newTexture("spritesheets/tree.png"					)});
	textures.insert({SpriteName::WoodenBow				, newTexture("spritesheets/wooden bow.png"				)});
	textures.insert({SpriteName::WoodenHammer			, newTexture("spritesheets/wooden hammer.png"			)});
	textures.insert({SpriteName::WoodenHatchet			, newTexture("spritesheets/wooden hatchet.png"			)});
	textures.insert({SpriteName::WoodenBuckler			, newTexture("spritesheets/wooden buckler.png"			)});
	textures.insert({SpriteName::WoodenSickle			, newTexture("spritesheets/wooden sickle.png"			)});
	textures.insert({SpriteName::WoodenSpear			, newTexture("spritesheets/wooden spear.png"			)});
	textures.insert({SpriteName::WoodenSword			, newTexture("spritesheets/wooden sword.png"			)});
	textures.insert({SpriteName::WoodenTowerShield		, newTexture("spritesheets/wooden tower shield.png"		)});
	textures.insert({SpriteName::WoodResourceIcon		, newTexture("spritesheets/wood resource icon.png"		)});
	textures.insert({SpriteName::Workshop				, newTexture("spritesheets/workshop.png"				)});

	textureOverlays.insert({SpriteName::Protector		, newTexture("spritesheets/protector overlay.png"		)});

	spriteBounds.insert({SpriteName::Arrow    				, {0, 0,  110,	  7}});
	spriteBounds.insert({SpriteName::Arrows    				, {0, 0,   50,	 62}});
	spriteBounds.insert({SpriteName::ArrowsResourceIcon		, {0, 0,  120,	120}});
	spriteBounds.insert({SpriteName::ArrowHead				, {0, 0,   86,  127}});
	spriteBounds.insert({SpriteName::Bush					, {0, 0,  270,  290}});
	spriteBounds.insert({SpriteName::CampsiteBackground		, {0, 0, 3010, 1694}});
	spriteBounds.insert({SpriteName::Cursor					, {0, 0,   26,   26}});
	spriteBounds.insert({SpriteName::DirtRoadInTheWoods		, {0, 0, 1175, 1689}});
	spriteBounds.insert({SpriteName::Goblin					, {0, 0,  160,  220}});
	spriteBounds.insert({SpriteName::GoblinMage				, {0, 0,  160,  220}});
	spriteBounds.insert({SpriteName::Harvester				, {0, 0,  260,  295}});
	spriteBounds.insert({SpriteName::HealConfigOrb			, {0, 0,  254,  254}});
	spriteBounds.insert({SpriteName::HerbResourceIcon		, {0, 0,  120,  120}});
	spriteBounds.insert({SpriteName::Log					, {0, 0,  360,  180}});
	spriteBounds.insert({SpriteName::Protector				, {0, 0,  260,  295}});
	spriteBounds.insert({SpriteName::SpellBeadOrb			, {0, 0,  313,  460}});
	spriteBounds.insert({SpriteName::SpellBeadResourceIcon	, {0, 0,  120,  120}});
	spriteBounds.insert({SpriteName::Squire					, {0, 0,  260,  295}});
	spriteBounds.insert({SpriteName::Tree					, {0, 0,  476,  449}});
	spriteBounds.insert({SpriteName::WoodenBow				, {0, 0,  111,  129}});
	spriteBounds.insert({SpriteName::WoodenHammer			, {0, 0,   63,   87}});
	spriteBounds.insert({SpriteName::WoodenHatchet			, {0, 0,   39,  114}});
	spriteBounds.insert({SpriteName::WoodenBuckler			, {0, 0,   93,  121}});
	spriteBounds.insert({SpriteName::WoodenSickle			, {0, 0,   50,   80}});
	spriteBounds.insert({SpriteName::WoodenSpear			, {0, 0,  126,  280}});
	spriteBounds.insert({SpriteName::WoodenSword			, {0, 0,   52,  111}});
	spriteBounds.insert({SpriteName::WoodenTowerShield		, {0, 0,  111,  210}});
	spriteBounds.insert({SpriteName::WoodResourceIcon		, {0, 0,  120,  120}});
	spriteBounds.insert({SpriteName::Workshop				, {0, 0,  730,  575}});

	itemDescriptions.insert({ItemName::WoodenBow		, "Allows to shoot arrows at enemies from a distance, if there is nothing in the way"});
	itemDescriptions.insert({ItemName::WoodenHammer		, "Enables efficient building & crafting"	});
	itemDescriptions.insert({ItemName::WoodenHatchet	, "Enables efficient wood harvesting"		});
	itemDescriptions.insert({ItemName::WoodenBuckler    , "Enables blocking of enemy attacks"		});
	itemDescriptions.insert({ItemName::WoodenSickle     , "Enables efficient herb harvesting"		});
	itemDescriptions.insert({ItemName::WoodenSpear		, "Long range melee two hander granting bonus attack damage and range"});
	itemDescriptions.insert({ItemName::WoodenSword      , "Boosts melee attack damage"				});
	itemDescriptions.insert({ItemName::WoodenTowerShield, "Enables swift blocking of enemy attacks"	});

	buildingTypeSpriteNames.insert({BuildingType::SpellBeadOrb	, SpriteName::SpellBeadOrb	});
	buildingTypeSpriteNames.insert({BuildingType::Workshop		, SpriteName::Workshop		});

	itemNameSpriteNames.insert({ItemName::Arrows			, SpriteName::Arrows				});
	itemNameSpriteNames.insert({ItemName::SpellBeads		, SpriteName::SpellBeadResourceIcon	});
	itemNameSpriteNames.insert({ItemName::WoodenBow			, SpriteName::WoodenBow				});
	itemNameSpriteNames.insert({ItemName::WoodenHammer		, SpriteName::WoodenHammer			});
	itemNameSpriteNames.insert({ItemName::WoodenHatchet		, SpriteName::WoodenHatchet			});
	itemNameSpriteNames.insert({ItemName::WoodenBuckler		, SpriteName::WoodenBuckler			});
	itemNameSpriteNames.insert({ItemName::WoodenSickle		, SpriteName::WoodenSickle			});
	itemNameSpriteNames.insert({ItemName::WoodenSpear		, SpriteName::WoodenSpear			});
	itemNameSpriteNames.insert({ItemName::WoodenSword		, SpriteName::WoodenSword			});
	itemNameSpriteNames.insert({ItemName::WoodenTowerShield	, SpriteName::WoodenTowerShield		});

	itemNameEquipmentTypes.insert({ItemName::Arrows				, EquipmentType::None					});
	itemNameEquipmentTypes.insert({ItemName::SpellBeads			, EquipmentType::None					});
	itemNameEquipmentTypes.insert({ItemName::WoodenBow			, EquipmentType::Bow					});
	itemNameEquipmentTypes.insert({ItemName::WoodenHammer		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenHatchet		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenBuckler		, EquipmentType::Shield					});
	itemNameEquipmentTypes.insert({ItemName::WoodenSickle		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenSpear		, EquipmentType::LongRangeMeleeWeapon	});
	itemNameEquipmentTypes.insert({ItemName::WoodenSword		, EquipmentType::ShortRangeMeleeWeapon	});
	itemNameEquipmentTypes.insert({ItemName::WoodenTowerShield	, EquipmentType::Shield					});

	itemNameResourceTypes.insert({ItemName::Arrows				, ResourceType::Arrows					});
	itemNameResourceTypes.insert({ItemName::SpellBeads			, ResourceType::SpellBeads				});

	itemNameToolTypes.insert({ItemName::WoodenHammer	, ToolType::Hammer});
	itemNameToolTypes.insert({ItemName::WoodenHatchet	, ToolType::Hatchet});
	itemNameToolTypes.insert({ItemName::WoodenSickle	, ToolType::Sickle});

	itemNameStrength.insert({ItemName::WoodenBow		, 1});
	itemNameStrength.insert({ItemName::WoodenBuckler	, 1});
	itemNameStrength.insert({ItemName::WoodenSpear		, 1});
	itemNameStrength.insert({ItemName::WoodenSword		, 1});
	itemNameStrength.insert({ItemName::WoodenTowerShield, 2});
	itemNameBlockAcceleration.insert({ItemName::WoodenBuckler		, 0.0f});
	itemNameBlockAcceleration.insert({ItemName::WoodenTowerShield	, 0.5f});
	itemNameSlowDown.insert({ItemName::WoodenBuckler	, 0.0f});
	itemNameSlowDown.insert({ItemName::WoodenTowerShield, 0.2f});
	itemNameAttackRangeExtra.insert({ItemName::WoodenBow	, 800});
	itemNameAttackRangeExtra.insert({ItemName::WoodenSpear	, 110});

	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::None							}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::Rest							}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::ConstructBuilding				}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::CraftItem						}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::CraftSpellBeads				}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::Follow							}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::Patrol							}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::WaitForWeaponCooldownToWearOff	}, {25, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::SwingWeapon					}, {85,  28}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::SwingBuildingHammer			}, {85,  28}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::SwingCraftingHammer			}, {85,  28}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::SwingSpellBeadCrafter			}, {85,  28}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Protector, OrderType::Charge							}, {85,  28}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::None							}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::Rest							}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::ConstructBuilding				}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::CraftItem						}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::CraftSpellBeads				}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::Follow							}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::Patrol							}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::WaitForWeaponCooldownToWearOff	}, {13, 155}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::SwingWeapon					}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::Harvest						}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::SwingBuildingHammer			}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::SwingCraftingHammer			}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::SwingSpellBeadCrafter			}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Spearman	, OrderType::Charge							}, {35, 160}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::None							}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::Rest							}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::ConstructBuilding				}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::CraftItem						}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::CraftSpellBeads				}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::Follow							}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::Patrol							}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::WaitForWeaponCooldownToWearOff	}, {30, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::SwingWeapon					}, {98, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::Harvest						}, {98, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::SwingBuildingHammer			}, {98, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::SwingCraftingHammer			}, {98, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::SwingSpellBeadCrafter			}, {98, 145}});
	mainHandAttachmentCoordinates.insert({{SpriteName::Harvester, OrderType::Charge							}, {98, 145}});

	shieldAttachmentCoordinates.insert({SpriteName::Protector, {-80, 140}});
	shieldAttachmentCoordinates.insert({SpriteName::Harvester, {-80, 140}});

	std::vector<sf::SoundBuffer> localSounds;
	sf::SoundBuffer buffer;
	buffer.loadFromFile("sounds/humanHurt1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/humanHurt2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/humanHurt3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::Hurt				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/metalHit1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/metalHit2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/metalHit3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::MetalShield	, SoundReason::Block			}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/leatherHit1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/leatherHit2.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::WoodenShield	, SoundReason::Block			}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/equipPickUp1.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Gui			, SoundReason::EquipPickUp		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/equipPutDown1.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Gui			, SoundReason::EquipPutDown		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/heal1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/heal2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/heal3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::SpellOrb		, SoundReason::Heal				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/spellCast1.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::SpellOrb		, SoundReason::Spawn			}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/hitDirt1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/hitDirt2.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::SpellOrb		, SoundReason::Hurt				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/wood1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/wood2.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::HarvestWood		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/herbs1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/herbs2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/herbs3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::HarvestHerbs		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/petiteHammerHit1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/petiteHammerHit2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/petiteHammerHit3.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/petiteHammerHit4.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::CraftingHammerHit}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/hammerHitsNail1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/hammerHitsNail2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/hammerHitsNail3.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/hammerHitsNail4.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/hammerHitsNail5.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::BuildingHammerHit}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/tweakSetting1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/tweakSetting2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/tweakSetting3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Gui			, SoundReason::TweakSetting		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/buttonPressed1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/buttonPressed2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/buttonPressed3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Gui			, SoundReason::ButtonPressed	}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/shockWave1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/shockWave2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/shockWave3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::EMP			, SoundReason::Spawn			}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/goblinHurt1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/goblinHurt2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/goblinHurt3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Goblin			, SoundReason::Hurt				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/goblinDie1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/goblinDie2.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Goblin			, SoundReason::Die				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/spearThrust1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spearThrust2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spearThrust3.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spearThrust4.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spearThrust5.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spearThrust6.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::SpearThrust		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/weaponSwing1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing3.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing4.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing5.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing6.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing7.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing8.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/weaponSwing9.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::WeaponSwing		}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/arrowHit1.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Arrow			, SoundReason::Hit				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/shootArrow1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/shootArrow2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/shootArrow3.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/shootArrow4.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Arrow			, SoundReason::Spawn				}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/spellBeadCrafting1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spellBeadCrafting2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/spellBeadCrafting3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::SpellBeadCrafterHit	}, localSounds});
	localSounds.clear();
	buffer.loadFromFile("sounds/drawBow1.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/drawBow2.ogg");
	localSounds.push_back(buffer);
	buffer.loadFromFile("sounds/drawBow3.ogg");
	localSounds.push_back(buffer);
	bufferedSounds.insert({{SoundOrigin::Brother		, SoundReason::DrawBow				}, localSounds});

	recipes.insert({BuildingType::Workshop, {{ItemName::Arrows				, {{ResourceType::Wood,  50},
																			   {ResourceType::Herbs, 50}}},
											 {ItemName::WoodenBow			, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenHammer		, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenHatchet		, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenBuckler		, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenSickle		, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenSword			, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenSpear			, {{ResourceType::Wood,  25}}},
											 {ItemName::WoodenTowerShield	, {{ResourceType::Wood, 250}}}}});
	recipes.insert({BuildingType::SpellBeadOrb, {{ItemName::SpellBeads	, {{ResourceType::Herbs, 100}}}}});
};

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
	texture.loadFromFile(_path);
	return texture;
};

bool Atlas::toolTypeMatchesResourceType(
	const ToolType&     _toolType,
	const ResourceType& _resourceType)
{
	if (   _toolType     == ToolType::Hatchet
		&& _resourceType == ResourceType::Wood)
		return true;
	if (   _toolType     == ToolType::Sickle
		&& _resourceType == ResourceType::Herbs)
		return true;
	return false;
};