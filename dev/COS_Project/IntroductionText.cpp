#include "IntroductionText.h"
#include <iostream>
#include <string>

static bool isWhitespace(char character) {
    return character == ' ' || character == '\t' || character == '\n' || character == '\r';
}

static std::string normalizeInput(const std::string& input) {
    std::string normalized;
    int start = 0;
    int end = static_cast<int>(input.length());

    while (start < end && isWhitespace(input[start])) {
        ++start;
    }

    while (end > start && isWhitespace(input[end - 1])) {
        --end;
    }

    for (int i = start; i < end; ++i) {
        char character = input[i];

        if (character >= 'A' && character <= 'Z') {
            character += 'a' - 'A';
        }

        normalized += character;
    }

    return normalized;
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

            for (const DifficultyOption& difficulty : difficulties) {
                std::cout << difficulty.number << ". " << difficulty.name << '\n';
            }

            std::cout << "Choice: ";

            if (!std::getline(std::cin, input)) {
                return 0;
            }

            const std::string choice = normalizeInput(input);

            if (choice.empty()) {
                std::cout << "No answer was received. Please select a difficulty.\n\n";
                continue;
            }

            for (const DifficultyOption& difficulty : difficulties) {
                for (const std::string& accepted : difficulty.acceptedNames) {
                    if (choice == normalizeInput(accepted)) {
                        difficultyChoice = difficulty.number;
                        break;
                    }
                }

                if (difficultyChoice != 0) {
                    break;
                }
            }

            if (difficultyChoice == 0) {
                std::cout << "Invalid choice. Please enter 1, 2, or 3 "
                    "(one, two, or three).\n\n";
            }
        }

        std::string difficultyName;

        for (const DifficultyOption& difficulty : difficulties) {
            if (difficulty.number == difficultyChoice) {
                difficultyName = difficulty.name;
                break;
            }
        }

        while (true) {
            std::cout << "You chose " << difficultyName << " mode. Is this right (Y/N): ";

            if (!std::getline(std::cin, input)) {
                return 0;
            }

            const std::string answer = normalizeInput(input);

            if (answer.empty()) {
                std::cout << "No answer was received. Please enter yes or no.\n\n";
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
                std::cout << "Invalid answer. Please enter yes or no.\n\n";
            }
        }
    }
}