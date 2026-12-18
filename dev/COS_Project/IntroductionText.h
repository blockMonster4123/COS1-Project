#pragma once
#include "WorldSave.h"
#include <cstddef>
#include <string>
#include <vector>

struct DifficultyOption {
    int number;
    std::string name;
    std::vector<std::string> acceptedNames;
};

class IntroductionText {
public:
    int run(const WorldSaveManager& saveManager, WorldSave& selectedWorld, std::size_t& selectedWorldIndex);

private:
    std::vector<DifficultyOption> difficulties{
        { 1, "Easy",{ "1", "one", "won", "wun" } },
        { 2, "Normal",{ "2", "two", "to", "too", "tu" } },
        { 3, "Hard",{ "3", "three", "tree", "thre" } }
    };
};