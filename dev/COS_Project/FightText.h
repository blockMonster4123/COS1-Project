#pragma once
#include "HostileMobs.h"
#include "PlayerSteve.h"
#include "Weapons.h"

class FightText {
public:
    explicit FightText(PlayerSteve& player);

    bool findMobs(int difficulty);
    bool trySurpriseFight(int difficulty);

private:
    bool fightMobs(int difficulty, int mobCount);
    void clearConsole();

    PlayerSteve& player;
    HostileMobs hostileMobs;
    Weapons weapons;
};