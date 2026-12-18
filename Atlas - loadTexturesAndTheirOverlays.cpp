#include "Atlas.hpp"

void Atlas::loadTexturesAndTheirOverlays() {
	textures.insert({SpriteName::Arrow					, newTexture("spritesheets/arrow.png"						)});
	textures.insert({SpriteName::Arrows					, newTexture("spritesheets/arrows.png"						)});
	textures.insert({SpriteName::ArrowsResourceIcon		, newTexture("spritesheets/arrows resource icon.png"		)});
	textures.insert({SpriteName::ArrowHead				, newTexture("spritesheets/arrow head.png"					)});
	textures.insert({SpriteName::Bush					, newTexture("spritesheets/bush.png"						)});
	textures.insert({SpriteName::CampsiteBackground		, newTexture("spritesheets/campsite.jpg"					)});
	textures.insert({SpriteName::Checkbox				, newTexture("spritesheets/checkbox.png"					)});
	textures.insert({SpriteName::CursingDevil			, newTexture("spritesheets/cursing devil.png"				)});
	textures.insert({SpriteName::Cursor					, newTexture("spritesheets/cursor.png"						)});
	textures.insert({SpriteName::DeadTree				, newTexture("spritesheets/dead tree.png"					)});
	textures.insert({SpriteName::DirtRoadInTheWoods		, newTexture("spritesheets/dirt road in the woods.jpg"		)});
	textures.insert({SpriteName::DirtRoadInTheDarkWoods	, newTexture("spritesheets/dirt road in the dark woods.jpg"	)});
	textures.insert({SpriteName::Goblin					, newTexture("spritesheets/goblin.png"						)});
	textures.insert({SpriteName::GoblinMage				, newTexture("spritesheets/goblin mage.png"					)});
	textures.insert({SpriteName::Harvester				, newTexture("spritesheets/harvester.png"					)});
	textures.insert({SpriteName::HealConfigOrb			, newTexture("spritesheets/heal config orb.png"				)});
	textures.insert({SpriteName::HerbResourceIcon		, newTexture("spritesheets/herb resource icon.png"			)});
	textures.insert({SpriteName::Log					, newTexture("spritesheets/log.png"							)});
	textures.insert({SpriteName::Protector				, newTexture("spritesheets/protector.png"					)});
	textures.insert({SpriteName::ShadeLog				, newTexture("spritesheets/shade log.png"					)});
	textures.insert({SpriteName::ShadeWoodResourceIcon	, newTexture("spritesheets/shade wood resource icon.png"	)});
	textures.insert({SpriteName::SlowingWeb				, newTexture("spritesheets/slowing web.png"					)});
	textures.insert({SpriteName::SpellBeadOrb			, newTexture("spritesheets/spell bead orb.png"				)});
	textures.insert({SpriteName::SpellBeadResourceIcon	, newTexture("spritesheets/spell bead resource icon.png"	)});
	textures.insert({SpriteName::SpiderSilkResourceIcon	, newTexture("spritesheets/spider silk resource icon.png"	)});
	textures.insert({SpriteName::Squire					, newTexture("spritesheets/squire.png"						)});
	textures.insert({SpriteName::Tree					, newTexture("spritesheets/tree.png"						)});
	textures.insert({SpriteName::WebbedTree				, newTexture("spritesheets/webbed tree.png"					)});
	textures.insert({SpriteName::Webbing				, newTexture("spritesheets/webbing.png"						)});
	textures.insert({SpriteName::WebbingDevil			, newTexture("spritesheets/webbing devil.png"				)});
	textures.insert({SpriteName::WoodenBow				, newTexture("spritesheets/wooden bow.png"					)});
	textures.insert({SpriteName::WoodenBowInventoryIcon , newTexture("spritesheets/wooden bow inventory icon.png"	)});
	textures.insert({SpriteName::WoodenHammer			, newTexture("spritesheets/wooden hammer.png"				)});
	textures.insert({SpriteName::WoodenHatchet			, newTexture("spritesheets/wooden hatchet.png"				)});
	textures.insert({SpriteName::WoodenBuckler			, newTexture("spritesheets/wooden buckler.png"				)});
	textures.insert({SpriteName::WoodenSickle			, newTexture("spritesheets/wooden sickle.png"				)});
	textures.insert({SpriteName::WoodenSpear			, newTexture("spritesheets/wooden spear.png"				)});
	textures.insert({SpriteName::WoodenSword			, newTexture("spritesheets/wooden sword.png"				)});
	textures.insert({SpriteName::WoodenTowerShield		, newTexture("spritesheets/wooden tower shield.png"			)});
	textures.insert({SpriteName::WoodResourceIcon		, newTexture("spritesheets/wood resource icon.png"			)});
	textures.insert({SpriteName::Workshop				, newTexture("spritesheets/workshop.png"					)});

	textureOverlays.insert({SpriteName::Protector		, newTexture("spritesheets/protector overlay.png"			)});
	textureOverlays.insert({SpriteName::WebbingDevil	, newTexture("spritesheets/webbing devil overlay.png"		)});
};