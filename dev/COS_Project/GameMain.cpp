#include "IntroductionText.h"
#include "GameText.h"

int main() {
    while (true) {
        IntroductionText introduction;
        const int difficulty = introduction.run();

        if (difficulty == 0) {
            return 0;
        }

        GameText game;
        if (!game.gameRun(difficulty)) {
            return 0;
        }
    }
}