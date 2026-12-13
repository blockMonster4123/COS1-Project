#include "GameText.h"
#include <cstdlib>
#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

static bool isWhitespace(char character) {
    return character == ' ' || character == '\t' || character == '\n' || character == '\r';
}

static std::string normalizeInput(const std::string& input) {
    std::string choice;

    for (char character : input) {
        if (choice.empty() && isWhitespace(character)) {
            continue;
        }

        if (character >= 'A' && character <= 'Z') {
            character += 'a' - 'A';
        }

        choice += character;
    }

    while (!choice.empty() && isWhitespace(choice.back())) {
        choice.pop_back();
    }

    return choice;
}

void GameText::gameRun(int difficulty) {
#ifdef _WIN32
    Sleep(3000);
    std::system("cls");
#else
    sleep(3);
    std::system("clear");
#endif

    std::cout << "==========================================\n";
    std::cout << "\tWelcome to your own world!\n";
    std::cout << "==========================================\n";

    if (difficulty == 1) {
        std::cout << "Difficulty: Easy\n";
    } else if (difficulty == 2) {
        std::cout << "Difficulty: Normal\n";
    } else if (difficulty == 3) {
        std::cout << "Difficulty: Hard\n";
    }

    std::cout << "\nYour adventure begins...\n";

    const std::string numberWords[] = {
        "one", "two", "three", "four", "five"
    };

    std::string input;

    while (true) {
        std::cout << "What would you like to do?\n";
        
        for (const GameAction& action : actions) {
            std::cout << action.number << ". " << action.description << '\n';
        }

        std::cout << "Choice: ";

        if (!std::getline(std::cin, input)) {
            return;
        }

        const std::string choice = normalizeInput(input);

        if (choice.empty()) {
            std::cout << "Please select an action choice.\n\n";
            continue;
        }

        bool validChoice = false;
        int wordIndex = 0;

        for (const GameAction& action : actions) {
            if (choice == std::to_string(action.number) || choice == numberWords[wordIndex]) {
                validChoice = true;
                break;
            }

            ++wordIndex;
        }

        if (validChoice) {
            break;
        }

        std::cout << "Invalid choice. Please choose any of the numbered actions.\n\n";
    }
}