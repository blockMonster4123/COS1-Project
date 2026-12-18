#define _CRT_RAND_S
#include <stdlib.h>
#include "PlayerSteve.h"
#include <cstdlib>
#include <cmath>

bool PlayerSteve::restoreState(double health, const Inventory::ItemCounts& itemCounts, const Inventory::EquippedItems& equippedItems) {
    if (!std::isfinite(health) || health < 0.0 || health > 20.0) {
        return false;
    }

    if (!inventory.restoreState(itemCounts, equippedItems)) {
        return false;
    }

    playerHealth = health;
    return true;
}

static double randomDamage(double minimum, double maximum) {
    unsigned int randomValue = 0;

    if (rand_s(&randomValue) != 0) {
        std::abort();
    }

    int minimumHundredths = static_cast<int>(minimum * 100 + 0.5);
    int maximumHundredths = static_cast<int>(maximum * 100 + 0.5);
    int damageRange = maximumHundredths - minimumHundredths + 1;

    int damageHundredths = minimumHundredths + randomValue % damageRange;

    return damageHundredths / 100.0;
}

PlayerSteve::PlayerSteve() = default;

int PlayerSteve::getPlayerHealth() const {
    return static_cast<int>(playerHealth);
}

double PlayerSteve::getCurrentHealth() const {
    return playerHealth;
}

void PlayerSteve::takeDamage(double damage) {
    playerHealth -= damage;

    if (playerHealth < 0.0) {
        playerHealth = 0.0;
    }
}

void PlayerSteve::heal(double amount) {
    playerHealth += amount;

    if (playerHealth > 20.0) {
        playerHealth = 20.0;
    }
}

void PlayerSteve::respawn() {
    playerHealth = 20.0;
    inventory.clear();
}

int PlayerSteve::getBaseDamage() const {
    return baseDamage;
}

double PlayerSteve::getCritDamage() const {
    return critDamage;
}

double PlayerSteve::getCritChance() const {
    return critChance;
}

double PlayerSteve::getDamageTaken(HostileMobType mob, DifficultyLevel difficulty, ArmorSet armor) const {
    // Order: armor, mob, difficulty, then minimum/maximum damage.
    static const double damageRanges[4][3][3][2] = {
        { // No armor
            { { 2.50, 2.50 },{ 3.00, 3.00 },{ 4.50, 4.50 } }, // Zombie
            { { 2.00, 4.00 },{ 3.00, 4.00 },{ 4.00, 5.00 } }, // Skeleton
            { { 2.00, 2.00 },{ 2.00, 2.00 },{ 3.00, 3.00 } }  // Spider
        },
        { // Leather armor
            { { 1.93, 1.93 },{ 2.34, 2.34 },{ 3.65, 3.65 } }, // Zombie
            { { 1.52, 3.20 },{ 2.34, 3.20 },{ 3.20, 4.10 } }, // Skeleton
            { { 1.52, 1.52 },{ 1.52, 1.52 },{ 2.34, 2.34 } }  // Spider
        },
        { // Iron armor
            { { 1.13, 1.13 },{ 1.38, 1.38 },{ 2.21, 2.21 } }, // Zombie
            { { 0.88, 1.92 },{ 1.38, 1.92 },{ 1.92, 2.50 } }, // Skeleton
            { { 0.88, 0.88 },{ 0.88, 0.88 },{ 1.38, 1.38 } }  // Spider
        },
        { // Diamond armor
            { { 0.56, 0.56 },{ 0.69, 0.69 },{ 1.10, 1.10 } }, // Zombie
            { { 0.44, 0.96 },{ 0.69, 0.96 },{ 0.96, 1.25 } }, // Skeleton
            { { 0.44, 0.44 },{ 0.44, 0.44 },{ 0.69, 0.69 } }  // Spider
        }
    };

    if (mob < MOB_ZOMBIE || mob > MOB_SPIDER || difficulty < DIFFICULTY_EASY || difficulty > DIFFICULTY_HARD || armor < ARMOR_NONE || armor > ARMOR_DIAMOND) {
        return 0.0;
    }

    double minimum = damageRanges[armor][mob][difficulty][0];
    double maximum = damageRanges[armor][mob][difficulty][1];

    if (minimum == maximum) {
        return minimum;
    }

    return randomDamage(minimum, maximum);
}

Inventory& PlayerSteve::getInventory() {
    return inventory;
}

const Inventory& PlayerSteve::getInventory() const {
    return inventory;
}