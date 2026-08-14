#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <string_view>
#include <stdexcept>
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

static void printResult(const GameState &state)
{
    const char *winner = state.score.blueScore > state.score.redScore ? "BLUE" : "RED";

    std::cout << "Fim de jogo: " << winner << " venceu ("
              << "BLUE " << state.score.blueScore
              << " x " << state.score.redScore << " RED)" << std::endl;
}

static uint16_t resolvePort(int argc, char **argv)
{
    if (argc < 2)
        throw std::runtime_error("Uso: server PORT=<porta>");

    std::string_view prefix = "PORT=";
    std::string_view arg = argv[1];

    if (arg.substr(0, prefix.size()) != prefix)
        throw std::runtime_error("Parametro invalido");

    arg.remove_prefix(prefix.size());

    if (arg.empty())
        throw std::runtime_error("Porta ausente");

    char *end = nullptr;
    long port = std::strtol(arg.data(), &end, 10);

    if (*end != '\0' || port < 1 || port > 65535)
        throw std::runtime_error("Porta invalida");

    return static_cast<uint16_t>(port);
}

static int runServer(uint16_t port)
{
    Server server(port);

    Game game = Game::createGame();

    using clock = std::chrono::steady_clock;

    constexpr auto frameTime = std::chrono::microseconds(16667);

    auto nextTick = clock::now();

    for (;;)
    {
        server.run([&game, &server](ENetPeer *peer)
                   { onConnect(peer, &game, &server); },
                   [&game](ENetPeer *peer)
                   { onDisconnect(peer, &game); },
                   [&game](int playerId, int input)
                   { game.setPlayerInput(playerId, input); },
                   [&game](int playerId)
                   { game.pausePressed(playerId); });

        game.tick();

        const GameState state = game.getGameState();

        GameStatePacket statePacket = buildGameStatePacket(state);

        server.broadcast(&statePacket, sizeof(statePacket));

        if (game.isFinished())
        {
            printResult(state);
            return 0;
        }

        nextTick += frameTime;

        auto now = clock::now();

        if (now > nextTick + std::chrono::milliseconds(100))
            nextTick = now;
        else
            std::this_thread::sleep_until(nextTick);
    }

    return 0;
}

int main(int argc, char **argv)
{
    try
    {
        return runServer(resolvePort(argc, argv));
    }
    catch (const std::exception &e)
    {
        std::cerr << "Erro fatal: " << e.what() << std::endl;
        return 1;
    }
}