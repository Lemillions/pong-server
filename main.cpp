#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>

void printGameState(const GameState& state) {
    std::cout << "=========================" << std::endl;
    std::cout << "Game State:" << std::endl;
    std::cout << "Ball Position: (" << state.ballPosition.x << ", " << state.ballPosition.y << ")" << std::endl;
    std::cout << "Ball Force: (" << state.ballForce.x << ", " << state.ballForce.y << ")" << std::endl;
    std::cout << "Blue Racket Position: (" << state.blueRacketPosition.x << ", " << state.blueRacketPosition.y << ")" << std::endl;
    std::cout << "Red Racket Position: (" << state.redRacketPosition.x << ", " << state.redRacketPosition.y << ")" << std::endl;
    std::cout << "Score - Blue: " << state.score.blueScore << ", Red: " << state.score.redScore << std::endl;
}

int main() {
    Game game = Game::createGame();

    printGameState(game.getGameState());
    game.startBall();

    for (;;) {
        game.tick();
        printGameState(game.getGameState());
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    return 0;
}
