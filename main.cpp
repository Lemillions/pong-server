#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include "Server.h"

void printGameState(const GameState &state)
{
    std::cout << "=========================" << std::endl;
    std::cout << "Game State:" << std::endl;
    std::cout << "Ball Position: (" << state.ballPosition.x << ", " << state.ballPosition.y << ")" << std::endl;
    std::cout << "Ball Force: (" << state.ballForce.x << ", " << state.ballForce.y << ")" << std::endl;
    std::cout << "Blue Racket Position: (" << state.blueRacketPosition.x << ", " << state.blueRacketPosition.y << ")" << std::endl;
    std::cout << "Red Racket Position: (" << state.redRacketPosition.x << ", " << state.redRacketPosition.y << ")" << std::endl;
    std::cout << "Score - Blue: " << state.score.blueScore << ", Red: " << state.score.redScore << std::endl;
}

void onConnect() {}

void onDisconnect() {}

int main()
{
    Server server(7777);
    Game game = Game::createGame();

    printGameState(game.getGameState());
    game.startBall();

    using clock = std::chrono::steady_clock;
    constexpr auto frameTime = std::chrono::milliseconds(16);

    for (;;)
    {
        auto start = clock::now();
        game.tick();
        printGameState(game.getGameState());
        server.run(onConnect, onDisconnect, [&game](int playerId, int input)
                   { game.setPlayerInput(playerId, input); });
        auto elapsed = clock::now() - start;

        if (elapsed < frameTime)
            std::this_thread::sleep_for(frameTime - elapsed);
    }

    return 0;
}