#include "Game.h"

int main(int argc, char* argv[]) {
    // Passa o caminho da pasta assets
    Game game("../assets/");

    if (!game.init()) return 1;

    game.run();

    return 0;
}