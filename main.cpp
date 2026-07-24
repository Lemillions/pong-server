#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include "Server.h"
#include "Protocol.h"

GameStatePacket buildGameStatePacket(const GameState &state)
{
    GameStatePacket packet{};
    packet.tick = state.tick;
    packet.ballX = state.ballPosition.x;
    packet.ballY = state.ballPosition.y;
    packet.ballForceX = state.ballForce.x;
    packet.ballForceY = state.ballForce.y;
    packet.blueRacketX = state.blueRacketPosition.x;
    packet.blueRacketY = state.blueRacketPosition.y;
    packet.redRacketX = state.redRacketPosition.x;
    packet.redRacketY = state.redRacketPosition.y;
    packet.blueScore = state.score.blueScore;
    packet.redScore = state.score.redScore;
    packet.gameStatus = state.gameStatus;
    return packet;
}

WelcomePacket buildWelcomePacket(int8_t playerSlot, uint32_t currentTick)
{
    WelcomePacket packet{};
    packet.type = PacketType::Welcome;
    packet.playerSlot = playerSlot;
    packet.tickRate = config::TICKS_PER_SECOND;
    packet.currentTick = currentTick;
    return packet;
}

void onConnect(ENetPeer *peer, Game *game, Server *server)
{
    int playerSlot = game->getPlayerSlot();
    peer->data = new int(playerSlot);
    WelcomePacket welcomePacket = buildWelcomePacket(playerSlot, game->getTickCount());
    server->sendToPeer(peer, &welcomePacket, sizeof(welcomePacket));
}

void onDisconnect(ENetPeer *peer, Game *game)
{
    game->setPlayerDisconnected(*static_cast<int *>(peer->data));
    delete static_cast<int *>(peer->data);
    peer->data = nullptr;
}

int main()
{
    Server server(7777);
    Game game = Game::createGame();

    using clock = std::chrono::steady_clock;
    constexpr auto frameTime = std::chrono::microseconds(16667);

    for (;;)
    {
        auto start = clock::now();

        server.run([&game, &server](ENetPeer *peer)
                   { onConnect(peer, &game, &server); },
                   [&game](ENetPeer *peer)
                   { onDisconnect(peer, &game); },
                   [&game](int playerId, int input)
                   { game.setPlayerInput(playerId, input); },
                   [&game](int playerId)
                   { game.pausePressed(playerId); });

        game.tick();

        GameState state = game.getGameState();

        GameStatePacket statePacket = buildGameStatePacket(state);
        server.broadcast(&statePacket, sizeof(statePacket));

        auto elapsed = clock::now() - start;

        if (elapsed < frameTime)
            std::this_thread::sleep_for(frameTime - elapsed);
    }

    return 0;
}