#pragma once
#include <string>
#include <vector>

struct ArmorPiece {
    std::string name;
    int armorRating;
};

class ArmorPieces {
public:
    std::vector<ArmorPiece> helmets{
        { "leatherHelmet", 1 },
        { "ironHelmet", 2 },
        { "diamondHelmet", 3 }
    };

    std::vector<ArmorPiece> chestplates{
        { "leatherChestplate", 3 },
        { "ironChestplate", 6 },
        { "diamondChestplate", 8 }
    };

    std::vector<ArmorPiece> leggings{
        { "leatherLeggings", 2 },
        { "ironLeggings", 5 },
        { "diamondLeggings", 6 }
    };

    std::vector<ArmorPiece> boots{
        { "leatherBoots", 1 },
        { "ironBoots", 2 },
        { "diamondBoots", 3 }
    };

    int getSetTotalArmor(const std::vector<ArmorPiece>& pieces) const;
};