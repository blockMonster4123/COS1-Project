#pragma once
#include "Inventory.h"

enum DifficultyLevel {
	DIFFICULTY_EASY,
	DIFFICULTY_NORMAL,
	DIFFICULTY_HARD
};

enum HostileMobType {
	MOB_ZOMBIE,
	MOB_SKELETON,
	MOB_SPIDER
};

enum ArmorSet {
	ARMOR_NONE,
	ARMOR_LEATHER,
	ARMOR_IRON,
	ARMOR_DIAMOND
};

class PlayerSteve {
public:
    PlayerSteve();

    int getPlayerHealth() const;
    int getBaseDamage() const;
    double getCritDamage() const;
    double getCritChance() const;

    double getDamageTaken(HostileMobType mob, DifficultyLevel difficulty, ArmorSet armor) const;

	Inventory& getInventory();
	const Inventory& getInventory() const;

private:
    int playerHealth = 20;
    int baseDamage = 1;
    double critDamage = 0.5;
    double critChance = 0.7;
	Inventory inventory;
};