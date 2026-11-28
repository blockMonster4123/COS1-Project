#pragma once
#include <string>

class ArmorPieces {
public:
	// Helmet items and stats
	std::string leatherHelmet = "Leather Helmet";
	int leatherHelmetArmorRating = 1;

	std::string ironHelmet = "Iron Helmet";
	int ironHelmetArmorRating = 2;

	std::string diamondHelmet = "Diamond Helmet";
	int diamondHelmetArmorRating = 3;

	// Chestplate items and stats
	std::string leatherChestplate = "Leather Chestplate";
	int leatherChestplateArmorRating = 3;

	std::string ironChestplate = "Iron Chestplate";
	int ironChestplateArmorRating = 6;

	std::string diamondChestplate = "Diamond Chestplate";
	int diamondChestplateArmorRating = 8;

	// Leggings items and stats
	std::string leatherLeggings = "Leather Leggings";
	int leatherLeggingsArmorRating = 2;

	std::string ironLeggings = "Iron Leggings";
	int ironLeggingsArmorRating = 5;

	std::string diamondLeggings = "Diamond Leggings";
	int diamondLeggingsArmorRating = 6;

	// Boots items and stats
	std::string leatherBoots = "Leather Boots";
	int leatherBootsArmorRating = 1;

	std::string ironBoots = "Iron Boots";
	int ironBootsArmorRating = 2;

	std::string diamondBoots = "Diamond Boots";
	int diamondBootsArmorRating = 3;

	// Total armor ratings
	int leatherTotalArmor = 7;
	int ironTotalArmor = 15;
	int diamondTotalArmor = 20;
};