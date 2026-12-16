#pragma once

enum class MobType {
    Zombie,
    ZombieLeader,
    Skeleton,
    Spider
};

enum class ArmorMaterial {
    None,
    Leather,
    Iron,
    Diamond
};

struct MobArmor {
    ArmorMaterial material = ArmorMaterial::None;
    bool boots = false;
    bool leggings = false;
    bool chestplate = false;
    bool helmet = false;
};

struct MobArmorChances {
    double leatherPercent = 0.0;
    double ironPercent = 0.0;
    double diamondPercent = 0.0;
};

class HostileMobs {
public:
    HostileMobs();

    // Zombie variables for damage and health
    double getEasyZombieDamage() const;
    double getNormalZombieDamage() const;
    double getHardZombieDamage() const;
    int getZombieHealth() const;
    int getLeaderZombieHealth() const;
    int getBaseZombieArmorRating() const;

    // Skeleton variables for damage and health
    int getSkeletonEasyDamage() const;
    int getSkeletonNormalDamage() const;
    int getSkeletonHardDamage() const;
    int getEasyFireRate() const;
    int getNormalFireRate() const;
    int getHardFireRate() const;
    int getSkeletonHealth() const;

    // Spider variables for damage and health
    int getSpiderEasyDamage() const;
    int getSpiderNormalDamage() const;
    int getSpiderHardDamage() const;
    int getSpiderHealth() const;

    double getAttackDamage(MobType mob, int difficulty) const;
    int getHealth(MobType mob) const;

    MobArmorChances getArmorChances(MobType mob) const;

    // Difficulty values: 1 = Easy, 2 = Normal, 3 = Hard.
    MobArmor generateArmor(MobType mob, int difficulty) const;

private:
    // Zombie stats
    double easyZombieDamage = 2.5;
    double normalZombieDamage = 3.0;
    double hardZombieDamage = 4.5;
    int zombieHealth = 20;
    int leaderZombieHealth;
    int baseZombieArmorRating = 2;

    // Skeleton stats
    int skeletonEasyDamage;
    int skeletonNormalDamage;
    int skeletonHardDamage;
    int easyFireRate = 3;
    int normalFireRate = 3;
    int hardFireRate = 2;
    int skeletonHealth = 20;

    // Spider stats
    int easySpiderDamage = 2;
    int normalSpiderDamage = 2;
    int hardSpiderDamage = 3;
    int spiderHealth = 16;

    MobArmorChances zombieArmorChances{ 37.06, 1.27, 0.04 };
    MobArmorChances leaderArmorChances{ 37.06, 1.27, 0.04 };
    MobArmorChances skeletonArmorChances{ 37.06, 1.20, 0.04 };
};