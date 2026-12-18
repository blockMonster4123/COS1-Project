#pragma once
#include "Inventory.h"
#include <cmath>
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <string>
#include <utility>
#include <vector>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

struct WorldSave {
    std::string name;
    int difficulty = 1;
    double health = 20.0;
    Inventory::ItemCounts itemCounts{};
    Inventory::EquippedItems equippedItems{};
};

class WorldSaveManager {
public:
    static std::size_t noWorldIndex() {
        return static_cast<std::size_t>(-1);
    }

    const std::vector<WorldSave>& worlds() const {
        return savedWorlds;
    }

    bool load(std::string& error) {
        error.clear();

        const std::filesystem::path path = getSavePath(error);
        if (!error.empty()) {
            return false;
        }

        bool fileExists = false;
        try {
            fileExists = std::filesystem::exists(path);
        } catch (const std::filesystem::filesystem_error& exception) {
            error = exception.what();
            return false;
        }

        if (!fileExists) {
            savedWorlds.clear();
            return true;
        }

        std::ifstream file;
        file.open(path, std::ios::in);

        if (!file.is_open()) {
            error = "Could not open the world save file.";
            return false;
        }

        std::string header;
        int version = 0;

        if (!(file >> header >> version) || header != "TEXTCRAFT_WORLDS" || version != 2) {
            error = "The world save file has an invalid format.";
            return false;
        }

        std::vector<WorldSave> loadedWorlds;

        while (true) {
            file >> std::ws;
            if (file.peek() == std::char_traits<char>::eof()) {
                break;
            }

            WorldSave world;
            int healthHundredths = 0;

            if (!(file >> std::quoted(world.name) >> world.difficulty >> healthHundredths)) {
                error = "Could not read a saved world.";
                return false;
            }

            world.health = healthHundredths / 100.0;

            for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
                int equipped = 0;

                if (!(file >> world.itemCounts[i] >> equipped) || (equipped != 0 && equipped != 1)) {
                    error = "A saved world has invalid inventory data.";
                    return false;
                }

                world.equippedItems[i] = equipped == 1;
            }

            if (!isValid(world)) {
                error = "A saved world contains invalid data.";
                return false;
            }

            loadedWorlds.push_back(world);
        }

        if (!file.eof() && file.fail()) {
            error = "An error occurred while reading the world save file.";
            return false;
        }

        savedWorlds = std::move(loadedWorlds);
        return true;
    }

    bool save(std::string& error) const {
        error.clear();

        const std::filesystem::path path = getSavePath(error);
        if (!error.empty()) {
            return false;
        }

        for (const WorldSave& world : savedWorlds) {
            if (!isValid(world)) {
                error = "A world contains invalid save data.";
                return false;
            }
        }

        std::ofstream file;
        file.open(path, std::ios::out | std::ios::trunc);

        if (!file.is_open()) {
            error = "Could not open the world save file for writing.";
            return false;
        }

        file << "TEXTCRAFT_WORLDS 2\n";

        for (const WorldSave& world : savedWorlds) {
            const int healthHundredths = static_cast<int>(std::lround(world.health * 100.0));

            file << std::quoted(world.name) << ' ' << world.difficulty << ' ' << healthHundredths;

            for (int i = 0; i < INVENTORY_ITEM_COUNT; ++i) {
                file << ' ' << world.itemCounts[i] << ' ' << (world.equippedItems[i] ? 1 : 0);
            }

            file << '\n';
        }

        if (!file) {
            error = "Could not write all world saves.";
            return false;
        }

        return true;
    }

    void addWorld(const WorldSave& world) {
        savedWorlds.push_back(world);
    }

    bool updateWorld(std::size_t index, const WorldSave& world) {
        if (index >= savedWorlds.size()) {
            return false;
        }

        savedWorlds[index] = world;
        return true;
    }

    bool eraseWorld(std::size_t index) {
        if (index >= savedWorlds.size()) {
            return false;
        }

        savedWorlds.erase(savedWorlds.begin() + index);
        return true;
    }

private:
    std::vector<WorldSave> savedWorlds;

    static bool isValid(const WorldSave& world) {
        if (world.name.empty() || world.difficulty < 1 || world.difficulty > 3 || !std::isfinite(world.health) || world.health < 0.0 || world.health > 20.0) {
            return false;
        }

        Inventory inventory;
        return inventory.restoreState(world.itemCounts, world.equippedItems);
    }

    static std::filesystem::path getSavePath(std::string& error) {
#ifdef _WIN32
        std::wstring executablePath(32768, L'\0');

        const unsigned long length = GetModuleFileNameW(nullptr, executablePath.data(), static_cast<unsigned long>(executablePath.size()));

        if (length == 0 || length >= executablePath.size()) {
            error = "Could not locate the game executable.";
            return {};
        }

        executablePath.resize(length);

        return std::filesystem::path(executablePath).parent_path() / L"world_saves.txt";
#else
        try {
            return std::filesystem::read_symlink("/proc/self/exe")
                .parent_path() / "world_saves.txt";
        } catch (const std::filesystem::filesystem_error& exception) {
            error = exception.what();
            return {};
        }
#endif
    }
};