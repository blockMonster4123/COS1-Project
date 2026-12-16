#include "HostileMobs.h"
#include <random>

static std::mt19937& getRandomGenerator() {
	static std::random_device device;
	static std::mt19937 generator(device());
	return generator;
}

static int randomNumber(int minimum, int maximum) {
	std::uniform_int_distribution<int> distribution(minimum, maximum);
	return distribution(getRandomGenerator());
}

// Randomized damage values for both zombie and skeleton
HostileMobs::HostileMobs() {
	// Zombie leader health randomizer
	leaderZombieHealth = randomNumber(40, 100);

	// Skeleton damage randomizer based on difficulty
	skeletonEasyDamage = randomNumber(2, 4);
	skeletonNormalDamage = randomNumber(3, 4);
	skeletonHardDamage = randomNumber(4, 5);
}

// Returning the zombie damage and health for the different difficulties
double HostileMobs::getEasyZombieDamage() const {
	return easyZombieDamage;
}

double HostileMobs::getNormalZombieDamage() const {
	return normalZombieDamage;
}

double HostileMobs::getHardZombieDamage() const {
	return hardZombieDamage;
}

int HostileMobs::getZombieHealth() const {
	return zombieHealth;
}

int HostileMobs::getLeaderZombieHealth() const {
	return leaderZombieHealth;
}

int HostileMobs::getBaseZombieArmorRating() const {
	return baseZombieArmorRating;
}

// Returning the skeleton damage and health for the different difficulties
int HostileMobs::getSkeletonEasyDamage() const {
	return skeletonEasyDamage;
}

int HostileMobs::getSkeletonNormalDamage() const {
	return skeletonNormalDamage;
}

int HostileMobs::getSkeletonHardDamage() const {
	return skeletonHardDamage;
}

int HostileMobs::getEasyFireRate() const {
	return easyFireRate;
}

int HostileMobs::getNormalFireRate() const {
	return normalFireRate;
}

int HostileMobs::getHardFireRate() const {
	return hardFireRate;
}

int HostileMobs::getSkeletonHealth() const {
	return skeletonHealth;
}

// Returning the spider damage and health for the different difficulties
int HostileMobs::getSpiderEasyDamage() const {
	return easySpiderDamage;
}

int HostileMobs::getSpiderNormalDamage() const {
	return normalSpiderDamage;
}

int HostileMobs::getSpiderHardDamage() const {
	return hardSpiderDamage;
}

int HostileMobs::getSpiderHealth() const {
	return spiderHealth;
}

MobArmorChances HostileMobs::getArmorChances(MobType mob) const {
	switch (mob) {
	case MobType::Zombie:
		return zombieArmorChances;
	case MobType::ZombieLeader:
		return leaderArmorChances;
	case MobType::Skeleton:
		return skeletonArmorChances;
	case MobType::Spider:
		return {};
	}

	return {};
}

double HostileMobs::getAttackDamage(MobType mob, int difficulty) const {
	if (difficulty < 1 || difficulty > 3) {
		return 0.0;
	}

	switch (mob) {
	case MobType::Zombie:
	case MobType::ZombieLeader:
		if (difficulty == 1) return easyZombieDamage;
		if (difficulty == 2) return normalZombieDamage;
		return hardZombieDamage;

	case MobType::Skeleton:
		if (difficulty == 1) return skeletonEasyDamage;
		if (difficulty == 2) return skeletonNormalDamage;
		return skeletonHardDamage;

	case MobType::Spider:
		if (difficulty == 1) return easySpiderDamage;
		if (difficulty == 2) return normalSpiderDamage;
		return hardSpiderDamage;
	}

	return 0.0;
}

int HostileMobs::getHealth(MobType mob) const {
	switch (mob) {
	case MobType::Zombie:
		return zombieHealth;
	case MobType::ZombieLeader:
		return leaderZombieHealth;
	case MobType::Skeleton:
		return skeletonHealth;
	case MobType::Spider:
		return spiderHealth;
	}

	return 0;
}

// Armor equipped on mobs probabilty
MobArmor HostileMobs::generateArmor(MobType mob, int difficulty) const {
	MobArmor armor;

	if (difficulty < 1 || difficulty > 3) {
		return armor;
	}

	const MobArmorChances chances = getArmorChances(mob);
	const int materialRoll = randomNumber(1, 10000);

	if (materialRoll <= chances.leatherPercent * 100.0) {
		armor.material = ArmorMaterial::Leather;
	} else if (materialRoll <= (chances.leatherPercent + chances.ironPercent) * 100.0) {
		armor.material = ArmorMaterial::Iron;
	} else if (materialRoll <= (chances.leatherPercent + chances.ironPercent + chances.diamondPercent) * 100.0) {
		armor.material = ArmorMaterial::Diamond;
	} else {
		return armor;
	}

	armor.boots = true;

	const int pieceChance = difficulty == 3 ? 90 : 75;

	if (randomNumber(1, 100) > pieceChance) {
		return armor;
	}
	armor.leggings = true;

	if (randomNumber(1, 100) > pieceChance) {
		return armor;
	}
	armor.chestplate = true;

	if (randomNumber(1, 100) > pieceChance) {
		return armor;
	}
	armor.helmet = true;

	return armor;
}