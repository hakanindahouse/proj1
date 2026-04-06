#include "Game.h"

int main(int argc, char* argv[]) {
    Game game;
    if (!game.init("Flappy Bird C++", 480, 640)) {
        return 1;
    }

    game.run();
    return 0;
}
