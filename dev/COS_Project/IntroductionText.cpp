#include "IntroductionText.h"
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {
    bool isWhitespace(char character) {
        return character == ' ' || character == '\t' || character == '\n' || character == '\r';
    }

    std::string normalizeInput(const std::string& input) {
        std::size_t start = 0;
        std::size_t end = input.size();

        while (start < end && isWhitespace(input[start])) {
            ++start;
        }

        while (end > start && isWhitespace(input[end - 1])) {
            --end;
        }

        std::string normalized;
        for (std::size_t i = start; i < end; ++i) {
            char character = input[i];

            if (character >= 'A' && character <= 'Z') {
                character += 'a' - 'A';
            }

            normalized += character;
        }

        return normalized;
    }

    std::string trimName(const std::string& input) {
        std::size_t start = 0;
        std::size_t end = input.size();

        while (start < end && isWhitespace(input[start])) {
            ++start;
        }

        while (end > start && isWhitespace(input[end - 1])) {
            --end;
        }

        return input.substr(start, end - start);
    }

    bool parseChoice(const std::string& input, std::size_t maximum, std::size_t& choice) {
        if (input.empty()) {
            return false;
        }

        bool isNumber = true;
        std::size_t value = 0;

        for (char character : input) {
            if (character < '0' || character > '9') {
                isNumber = false;
                break;
            }

            const std::size_t digit = static_cast<std::size_t>(character - '0');

            if (value > maximum / 10 || (value == maximum / 10 && digit > maximum % 10)) {
                return false;
            }

            value = value * 10 + digit;
        }

        if (isNumber) {
            choice = value;
            return true;
        }

        static const std::vector<std::pair<std::size_t, std::vector<std::string>>> numberWords{
            { 0,{ "zero", "oh" } }, { 1,{ "one", "won", "wun" } }, { 2,{ "two", "to", "too", "tu" } }, { 3,{ "three", "tree", "thre" } }, { 4,{ "four", "for", "fore" } }, { 5,{ "five" } },
            { 6,{ "six" } }, { 7,{ "seven" } }, { 8,{ "eight", "ate" } }, { 9,{ "nine" } }, { 10,{ "ten" } }
        };

        for (const auto& entry : numberWords) {
            if (entry.first > maximum) {
                continue;
            }

            for (const std::string& word : entry.second) {
                if (input == word) {
                    choice = entry.first;
                    return true;
                }
            }
        }

        return false;
    }

    std::string difficultyName(int difficulty) {
        switch (difficulty) {
        case 1: return "Easy";
        case 2: return "Normal";
        case 3: return "Hard";
        default: return "Unknown";
        }
    }

    void printInvalidAnswer() {
        std::cout << "Invalid answer. Please try again.\n\n";
    }

    void printMissingAnswer() {
        std::cout << "No answer was provided. Please try again.\n\n";
    }
}

bool IntroductionText::run(const WorldSaveManager& saveManager, WorldSave& selectedWorld, std::size_t& selectedWorldIndex) {
    selectedWorldIndex = WorldSaveManager::noWorldIndex();

    while (true) {
        std::cout << "==================================================================\n";
        std::cout << "\tWelcome to Textcraft: A Console Survival Adventure\n";
        std::cout << "==================================================================\n\n";
        std::cout << "1. Create a new world\n";
        std::cout << "2. Load an existing world\n";
        std::cout << "Choice: ";

        std::string input;
        if (!std::getline(std::cin, input)) {
            return false;
        }

        const std::string normalized = normalizeInput(input);
        if (normalized.empty()) {
            printMissingAnswer();
            continue;
        }

        std::size_t menuChoice = 0;
        if (!parseChoice(normalized, 2, menuChoice) || (menuChoice != 1 && menuChoice != 2)) {
            printInvalidAnswer();
            continue;
        }

        if (menuChoice == 1) {
            WorldSave newWorld;

            while (true) {
                std::cout << "Enter a name for your world: ";
                if (!std::getline(std::cin, input)) {
                    return false;
                }

                newWorld.name = trimName(input);
                if (!newWorld.name.empty()) {
                    break;
                }

                printMissingAnswer();
            }

            int difficultyChoice = 0;
            while (difficultyChoice == 0) {
                std::cout << "\nWhat difficulty would you like to play?\n";

                for (const DifficultyOption& difficulty : difficulties) {
                    std::cout << difficulty.number << ". " << difficulty.name << '\n';
                }

                std::cout << "Choice: ";
                if (!std::getline(std::cin, input)) {
                    return false;
                }

                const std::string difficultyInput = normalizeInput(input);
                if (difficultyInput.empty()) {
                    printMissingAnswer();
                    continue;
                }

                for (const DifficultyOption& difficulty : difficulties) {
                    for (const std::string& accepted : difficulty.acceptedNames) {
                        if (difficultyInput == accepted) {
                            difficultyChoice = difficulty.number;
                            break;
                        }
                    }

                    if (difficultyChoice != 0) {
                        break;
                    }
                }

                if (difficultyChoice == 0) {
                    printInvalidAnswer();
                }
            }

            while (true) {
                std::cout << "You chose " << difficultyName(difficultyChoice) << " mode. Is this right (Y/N): ";

                if (!std::getline(std::cin, input)) {
                    return false;
                }

                const std::string answer = normalizeInput(input);
                if (answer.empty()) {
                    printMissingAnswer();
                }
                else if (answer == "y" || answer == "yes") {
                    newWorld.difficulty = difficultyChoice;
                    selectedWorld = std::move(newWorld);
                    selectedWorldIndex = WorldSaveManager::noWorldIndex();

                    std::cout << "\n================================\n";
                    std::cout << "\tLoading world...\n";
                    std::cout << "================================\n";
                    return true;
                } else if (answer == "n" || answer == "no") {
                    break;
                } else {
                    printInvalidAnswer();
                }
            }
        } else {
            const std::vector<WorldSave>& worlds = saveManager.worlds();

            if (worlds.empty()) {
                std::cout << "No world is saved. Create a new world to get started.\n\n";
                continue;
            }

            std::cout << "\n0. Go back to the start\n";
            for (std::size_t i = 0; i < worlds.size(); ++i) {
                std::cout << i + 1 << ". " << worlds[i].name << " (" << difficultyName(worlds[i].difficulty) << ")\n";
            }

            std::cout << "Choice: ";
            if (!std::getline(std::cin, input)) {
                return false;
            }

            const std::string saveInput = normalizeInput(input);
            if (saveInput.empty()) {
                printMissingAnswer();
                continue;
            }

            std::size_t saveChoice = 0;
            if (!parseChoice(saveInput, worlds.size(), saveChoice)) {
                printInvalidAnswer();
                continue;
            }

            if (saveChoice == 0) {
                std::cout << '\n';
                continue;
            }

            selectedWorldIndex = saveChoice - 1;
            selectedWorld = worlds[selectedWorldIndex];
            std::cout << "\nLoading " << selectedWorld.name << "...\n";
            return true;
        }
    }
}