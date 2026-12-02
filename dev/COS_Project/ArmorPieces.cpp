#include "ArmorPieces.h"

int ArmorPieces::getSetTotalArmor(const std::vector<ArmorPiece>& pieces) const {
    int total = 0;

    for (const ArmorPiece& piece : pieces) {
        total += piece.armorRating;
    }

    return total;
}