#pragma once
#include <map>
#include "SFML/Audio.hpp"
#include "SFML/Graphics.hpp"
#include "RandomIntFromZeroTo.cpp"
#include "SoundOrigin.hpp"
#include "SoundReason.hpp"
#include "SpriteName.hpp"

using sf::IntRect;

struct Atlas {
	static sf::Color buttonRectangleColor;
	static sf::Color highlightedButtonRectangleColor;
	static sf::Color buttonTextColor;
	static sf::Color highlightedButtonTextColor;
	static bool loaded;
	static std::map<SpriteName, sf::Texture> textures;
	static std::map<SpriteName, sf::Vector2i> shieldAttachmentCoordinates;
	static std::map<SpriteName, IntRect> spriteBounds;
	static std::map<std::pair<SoundOrigin, SoundReason>, std::vector<sf::SoundBuffer>> bufferedSounds;

	static void load();
	static bool rollChanceToSucceed(const int&);
	static bool rollChanceToImprove(const int&);
	static int calculateChanceToImprove(const int&);
	static sf::Texture newTexture(const std::string&);
};