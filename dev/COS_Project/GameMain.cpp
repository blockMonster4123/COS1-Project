#include "IntroductionText.h"
#include "GameText.h"

int main() {
    IntroductionText introduction;
    const int difficulty = introduction.run();

    if (difficulty == 0) {
        return 0;
    }

    GameText game;
    game.gameRun(difficulty);

    return 0;
}