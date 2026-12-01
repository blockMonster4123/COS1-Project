#pragma once
#include <string>
#include <vector>

struct ArmorPiece {
	std::string name;
	int armorRating;
};

class ArmorPieces {
public:
	// Helmet items and stats
	std::vector<ArmorPiece> helmets{
		{ "leatherHelmet", 1 }, { "ironHelmet", 2 }, { "diamondHelmet", 3 }
	};

	// Chestplate items and stats
	std::vector<ArmorPiece> chestplates{
		{ "leatherChestplate", 3 }, { "ironChestplate", 6 }, { "diamondChestplate", 8 }
	};

	// Leggings items and stats
	std::vector<ArmorPiece> leggings{
		{ "leatherLeggings", 2 },{ "ironLeggings", 5 },{ "diamondLeggings", 6 }
	};

	// Boots items and stats
	std::vector<ArmorPiece> boots{
		{ "leatherBoots", 1 }, { "ironBoots", 2 }, { "diamondBoots", 3 }
	};

	// Total armor ratings
	int leatherTotalArmor = 7;
	int ironTotalArmor = 15;
	int diamondTotalArmor = 20;
};