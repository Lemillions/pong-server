#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>

enum class PacketType : uint8_t {
    PlayerInput = 1,
    GameState = 2,
    Pause = 3,
    Welcome = 4
};

#pragma pack(push, 1)
struct PlayerInputPacket {
    PacketType type = PacketType::PlayerInput;
    int32_t inputDirection;
};

struct PausePacket {
    PacketType type = PacketType::Pause;
};

struct GameStatePacket {
    PacketType type = PacketType::GameState;
    uint32_t tick;
    int32_t ballX;
    int32_t ballY;
    int32_t ballForceX;
    int32_t ballForceY;
    int32_t blueRacketX;
    int32_t blueRacketY;
    int32_t redRacketX;
    int32_t redRacketY;
    int32_t blueScore;
    int32_t redScore;
    uint8_t gameStatus;
};

struct WelcomePacket {
    PacketType type = PacketType::Welcome;
    int8_t playerSlot;
    uint32_t tickRate;
    uint32_t currentTick;
};

#pragma pack(pop)

#endif