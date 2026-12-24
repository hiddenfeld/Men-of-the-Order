#include "Atlas.hpp"

void Atlas::load() {
	if (loaded) {
		return;
	}
	loaded = true;

	difficultyAttackableHp					[Difficulty::Easy][AttackableType::Brother] = 12;
	difficultyAttackableMovementSpeed		[Difficulty::Easy][AttackableType::Brother] = 440;
	difficultyAttackableAttackRange			[Difficulty::Easy][AttackableType::Brother] = 120;
	difficultyAttackableSwingSpeed			[Difficulty::Easy][AttackableType::Brother] = 1.0f;
	difficultyAttackableSwingRecoverySpeed	[Difficulty::Easy][AttackableType::Brother] = 2.0f;
	difficultyAttackableBlockSpeed			[Difficulty::Easy][AttackableType::Brother] = 2.0f;
	difficultyAttackableHarvestSpeed		[Difficulty::Easy][AttackableType::Brother] = 2.5f;
	difficultyAttackableHp					[Difficulty::Medium][AttackableType::Brother] = 10;
	difficultyAttackableMovementSpeed		[Difficulty::Medium][AttackableType::Brother] = 420;
	difficultyAttackableAttackRange			[Difficulty::Medium][AttackableType::Brother] = 115;
	difficultyAttackableSwingSpeed			[Difficulty::Medium][AttackableType::Brother] = 1.0f;
	difficultyAttackableSwingRecoverySpeed	[Difficulty::Medium][AttackableType::Brother] = 2.0f;
	difficultyAttackableBlockSpeed			[Difficulty::Medium][AttackableType::Brother] = 2.0f;
	difficultyAttackableHarvestSpeed		[Difficulty::Medium][AttackableType::Brother] = 2.5f;
	difficultyAttackableHp					[Difficulty::Hard][AttackableType::Brother] = 8;
	difficultyAttackableMovementSpeed		[Difficulty::Hard][AttackableType::Brother] = 400;
	difficultyAttackableAttackRange			[Difficulty::Hard][AttackableType::Brother] = 110;
	difficultyAttackableSwingSpeed			[Difficulty::Hard][AttackableType::Brother] = 1.0f;
	difficultyAttackableSwingRecoverySpeed	[Difficulty::Hard][AttackableType::Brother] = 2.0f;
	difficultyAttackableBlockSpeed			[Difficulty::Hard][AttackableType::Brother] = 2.0f;
	difficultyAttackableHarvestSpeed		[Difficulty::Hard][AttackableType::Brother] = 2.5f;

	loadTexturesAndTheirOverlays();
	loadSpriteBounds();
	loadAnimatedSpritePoses();
	loadRenderPoseIntRects();

	itemDescriptions.insert({ItemName::FireStaff		, "Allows to throw fireballs at enemies from a distance"										});
	itemDescriptions.insert({ItemName::ShadewoodShortBow, "Allows to shoot arrows at enemies from a moderate distance, if there is nothing in the way"	});
	itemDescriptions.insert({ItemName::ShadewoodLongBow , "Allows to shoot arrows at enemies from a huge distance, if there is nothing in the way"		});
	itemDescriptions.insert({ItemName::WoodenHammer		, "Enables efficient building & crafting"														});
	itemDescriptions.insert({ItemName::WoodenHatchet	, "Enables efficient wood harvesting"															});
	itemDescriptions.insert({ItemName::WoodenBuckler    , "Enables blocking of enemy attacks"															});
	itemDescriptions.insert({ItemName::WoodenSickle     , "Enables efficient herb harvesting"															});
	itemDescriptions.insert({ItemName::WoodenSpear		, "Long range melee two hander granting bonus attack damage and range"							});
	itemDescriptions.insert({ItemName::WoodenSword      , "Boosts melee attack damage"																	});
	itemDescriptions.insert({ItemName::WoodenTowerShield, "Enables swift blocking of enemy attacks"														});

	buildingTypeSpriteNames.insert({BuildingType::SpellBeadOrb	, SpriteName::SpellBeadOrb	});
	buildingTypeSpriteNames.insert({BuildingType::Workshop		, SpriteName::Workshop		});

	itemNameSpriteNames.insert({ItemName::Arrows			, SpriteName::Arrows					});
	itemNameSpriteNames.insert({ItemName::FireStaff			, SpriteName::FireStaff					});
	itemNameSpriteNames.insert({ItemName::SpellBeads		, SpriteName::SpellBeadResourceIcon		});
	itemNameSpriteNames.insert({ItemName::ShadewoodShortBow	, SpriteName::ShadewoodShortBow			});
	itemNameSpriteNames.insert({ItemName::ShadewoodLongBow	, SpriteName::ShadewoodLongBow			});
	itemNameSpriteNames.insert({ItemName::WoodenHammer		, SpriteName::WoodenHammer				});
	itemNameSpriteNames.insert({ItemName::WoodenHatchet		, SpriteName::WoodenHatchet				});
	itemNameSpriteNames.insert({ItemName::WoodenBuckler		, SpriteName::WoodenBuckler				});
	itemNameSpriteNames.insert({ItemName::WoodenSickle		, SpriteName::WoodenSickle				});
	itemNameSpriteNames.insert({ItemName::WoodenSpear		, SpriteName::WoodenSpear				});
	itemNameSpriteNames.insert({ItemName::WoodenSword		, SpriteName::WoodenSword				});
	itemNameSpriteNames.insert({ItemName::WoodenTowerShield	, SpriteName::WoodenTowerShield			});

	itemNameInventorySpriteNames.insert({ItemName::Arrows			, SpriteName::Arrows						});
	itemNameInventorySpriteNames.insert({ItemName::FireStaff		, SpriteName::FireStaff						});
	itemNameInventorySpriteNames.insert({ItemName::SpellBeads		, SpriteName::SpellBeadResourceIcon			});
	itemNameInventorySpriteNames.insert({ItemName::ShadewoodShortBow, SpriteName::ShadewoodShortBowInventoryIcon});
	itemNameInventorySpriteNames.insert({ItemName::ShadewoodLongBow	, SpriteName::ShadewoodLongBowInventoryIcon	});
	itemNameInventorySpriteNames.insert({ItemName::WoodenHammer		, SpriteName::WoodenHammer					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenHatchet	, SpriteName::WoodenHatchet					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenBuckler	, SpriteName::WoodenBuckler					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenSickle		, SpriteName::WoodenSickle					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenSpear		, SpriteName::WoodenSpear					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenSword		, SpriteName::WoodenSword					});
	itemNameInventorySpriteNames.insert({ItemName::WoodenTowerShield, SpriteName::WoodenTowerShield				});

	itemNameEquipmentTypes.insert({ItemName::Arrows				, EquipmentType::NONE					});
	itemNameEquipmentTypes.insert({ItemName::FireStaff			, EquipmentType::MagicStaff				});
	itemNameEquipmentTypes.insert({ItemName::ShadewoodShortBow	, EquipmentType::Bow					});
	itemNameEquipmentTypes.insert({ItemName::ShadewoodLongBow	, EquipmentType::Bow					});
	itemNameEquipmentTypes.insert({ItemName::SpellBeads			, EquipmentType::NONE					});
	itemNameEquipmentTypes.insert({ItemName::WoodenHammer		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenHatchet		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenBuckler		, EquipmentType::Buckler				});
	itemNameEquipmentTypes.insert({ItemName::WoodenSickle		, EquipmentType::Tool					});
	itemNameEquipmentTypes.insert({ItemName::WoodenSpear		, EquipmentType::LongRangeMeleeWeapon	});
	itemNameEquipmentTypes.insert({ItemName::WoodenSword		, EquipmentType::ShortRangeMeleeWeapon	});
	itemNameEquipmentTypes.insert({ItemName::WoodenTowerShield	, EquipmentType::TowerShield			});

	itemNameResourceTypes.insert({ItemName::Arrows				, ResourceType::Arrows					});
	itemNameResourceTypes.insert({ItemName::SpellBeads			, ResourceType::SpellBeads				});

	itemNameToolTypes.insert({ItemName::WoodenHammer	, ToolType::Hammer});
	itemNameToolTypes.insert({ItemName::WoodenHatchet	, ToolType::Hatchet});
	itemNameToolTypes.insert({ItemName::WoodenSickle	, ToolType::Sickle});

	itemNameStrength.insert({ItemName::FireStaff		, 3});
	itemNameStrength.insert({ItemName::ShadewoodShortBow, 1});
	itemNameStrength.insert({ItemName::ShadewoodLongBow , 2});
	itemNameStrength.insert({ItemName::WoodenBuckler	, 1});
	itemNameStrength.insert({ItemName::WoodenSpear		, 1});
	itemNameStrength.insert({ItemName::WoodenSword		, 1});
	itemNameStrength.insert({ItemName::WoodenTowerShield, 2});
	itemNameBlockAcceleration.insert({ItemName::WoodenBuckler		, 0.0f});
	itemNameBlockAcceleration.insert({ItemName::WoodenTowerShield	, 0.5f});
	itemNameSlowDown.insert({ItemName::WoodenBuckler	, 0.0f});
	itemNameSlowDown.insert({ItemName::WoodenTowerShield, 0.2f});
	itemNameAttackRangeExtra.insert({ItemName::ShadewoodShortBow,  650});
	itemNameAttackRangeExtra.insert({ItemName::ShadewoodLongBow	, 1350});
	itemNameAttackRangeExtra.insert({ItemName::WoodenSpear		,  110});
	itemNameAttackRangeExtra.insert({ItemName::FireStaff		, 1200});
	itemNameSwingSpeedExtra.insert({ItemName::ShadewoodShortBow, -0.25f});
	itemNameSwingSpeedExtra.insert({ItemName::ShadewoodLongBow ,  0.33f});
	itemNameProjectileSpeedExtra.insert({ItemName::ShadewoodShortBow, 0.0f});
	itemNameProjectileSpeedExtra.insert({ItemName::ShadewoodLongBow , 1250.0f});

	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::NONE							}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Rest							}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::ConstructBuilding				}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::CraftItem						}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::CraftSpellBeads					}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Follow							}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Patrol							}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::WaitForWeaponCooldownToWearOff	}, {30, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::SwingWeapon						}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::SwingWeaponFinish				}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Harvest							}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::SwingBuildingHammer				}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::SwingCraftingHammer				}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::SwingSpellBeadCrafter			}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Charge							}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Kite							}, {98, 145}});
	mainHandAttachmentCoordinatesOLD.insert({{SpriteName::Harvester, OrderType::Spawn							}, {98, 145}});

	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::Unarmed}]						= {   0,   0};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::CarryingSpear}]				= {  13, 155};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::CarryingItem}]				= {  25, 155};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::CarryingBow}]					= {  25, 155};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::StrikeWithOneHander}]			= {  85,  28};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::StabWithSpear}]				= {  35, 160};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::ShootWithBow}]				= {-107, 102};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::StrikeWithOneHanderFinish}]	= { -97, 127};
	mainHandAttachmentCoordinates[{SpriteName::Protector, RenderPose::StabWithSpearFinish}]			= { -60, 160};

	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::Unarmed}]						=    0.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::CarryingSpear}]					=    0.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::CarryingItem}]					=    0.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::CarryingBow}]					=  -45.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::StrikeWithOneHander}]			=  130.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::StabWithSpear}]					=  -69.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::ShootWithBow}]					=    0.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::StrikeWithOneHanderFinish}]		=    0.0f;
	mainHandAttachmentRotations[{SpriteName::Protector, RenderPose::StabWithSpearFinish}]			=  -69.0f;

	shieldAttachmentCoordinates.insert({SpriteName::Protector, {-80, 140}});
	shieldAttachmentCoordinates.insert({SpriteName::Harvester, {-80, 140}});

	loadSounds();

	recipes.insert({BuildingType::Workshop, {{ItemName::WoodenHammer		, {{ResourceType::Wood		,   25}}},
											 {ItemName::WoodenHatchet		, {{ResourceType::Wood		,   25}}},
											 {ItemName::WoodenBuckler		, {{ResourceType::Wood		,   25}}},
											 {ItemName::WoodenSickle		, {{ResourceType::Wood		,   25}}},
											 {ItemName::WoodenSword			, {{ResourceType::Wood		,   25}}},
											 {ItemName::WoodenSpear			, {{ResourceType::Wood		,   50}}},
											 {ItemName::WoodenTowerShield	, {{ResourceType::Wood		,  250}}},
											 {ItemName::Arrows				, {{ResourceType::ShadeWood	,  100},
																			   {ResourceType::SpiderSilk,  100}}},
											 {ItemName::ShadewoodShortBow	, {{ResourceType::ShadeWood	,  250},
																			   {ResourceType::SpiderSilk,  250}}},
											 {ItemName::ShadewoodLongBow	, {{ResourceType::ShadeWood	,  2500},
																			   {ResourceType::SpiderSilk, 2500}}},
											 {ItemName::FireStaff			, {{ResourceType::Wood		,  100}}}}});
	recipes.insert({BuildingType::SpellBeadOrb, {{ItemName::SpellBeads	, {{ResourceType::Herbs, 100}}}}});
};

void Atlas::loadRenderPoseIntRects() {
	renderPoseIntRects[SpriteName::Protector][RenderPose::Unarmed]						= {{   0,   0}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::CarryingSpear]				= {{ 520,   0}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::CarryingItem]					= {{1040,   0}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::CarryingBow]					= {{1040,   0}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::StrikeWithOneHander]			= {{   0, 295}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::StabWithSpear]				= {{ 520, 295}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::ShootWithBow]					= {{1040, 295}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::StrikeWithOneHanderFinish]	= {{   0, 590}, {260, 295}};
	renderPoseIntRects[SpriteName::Protector][RenderPose::StabWithSpearFinish]			= {{ 520, 590}, {260, 295}};
	renderPoseIntRects[SpriteName::Webbing][RenderPose::Idle]		= {{   0,   0}, {422, 165}};
	renderPoseIntRects[SpriteName::Webbing][RenderPose::LayDead]	= {{   0, 165}, {422, 165}};
};