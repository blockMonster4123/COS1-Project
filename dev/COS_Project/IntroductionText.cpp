#include <iostream>
#include <limits>
#include <string>
#include "IntroductionText.h"

static std::string normalizeInput(const std::string& input) {
    std::string normalized;

    for (unsigned char character : input) {
        const bool isLetter = (character >= 'A' && character <= 'Z') || (character >= 'a' && character <= 'z');
        const bool isDigit = character >= '0' && character <= '9';

        if (isLetter || isDigit) {
            normalized += static_cast<char>(std::tolower(character));
        }
    }

    return normalized;
}

static int parseDifficulty(const std::string& input) {
    const std::string choice = normalizeInput(input);

    if (choice == "1" || choice == "one" || choice == "won" || choice == "wun") {
        return 1;
    }

    if (choice == "2" || choice == "two" || choice == "to" || choice == "too" || choice == "tu") {
        return 2;
    }

    if (choice == "3" || choice == "three" || choice == "tree" || choice == "thre") {
        return 3;
    }

    return 0;
}

int IntroductionText::run() {
    int difficultyChoice = 0;
    std::string input;

    std::cout << "==================================================================\n";
    std::cout << "\tWelcome to Textcraft: A Console Survival Adventure\n";
    std::cout << "==================================================================\n\n";

    while (true) {
        while (difficultyChoice == 0) {
            std::cout << "What difficulty would you like to play?\n";
            std::cout << "1. Easy\n";
            std::cout << "2. Normal\n";
            std::cout << "3. Hard\n";
            std::cout << "Choice: ";

            if (!std::getline(std::cin, input)) {
                return 0;
            }

            difficultyChoice = parseDifficulty(input);

            if (difficultyChoice == 0) {
                std::cout << "Invalid choice. Please enter 1, 2, or 3 "
                    "(one, two, or three).\n\n";
            }
        }

        if (difficultyChoice == 1) {
            std::cout << "You chose Easy mode.";
        } else if (difficultyChoice == 2) {
            std::cout << "You chose Normal mode.";
        } else {
            std::cout << "You chose Hard mode.";
        }

        std::string confirmation;

        while (true) {
            std::cout << "Is this right (Y/N): ";

            if (!std::getline(std::cin, confirmation)) {
                return 0;
            }

            const std::string answer = normalizeInput(confirmation);

            if (answer.empty()) {
                std::cout << "No answer was received.\n";
            } else if (answer == "y" || answer == "yes") {
                std::cout << "\n================================\n";
                std::cout << "\tLoading world...\n";
                std::cout << "================================\n";
                return difficultyChoice;
            } else if (answer == "n" || answer == "no") {
                difficultyChoice = 0;
                std::cout << '\n';
                break;
            } else {
                std::cout << "Yes or no answer wasn't provided.\n";
            }
        }
    }
}