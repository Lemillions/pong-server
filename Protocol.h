#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <cstdint>

enum class PacketType : uint8_t {
    PlayerInput = 1,
};

#pragma pack(push, 1)
struct PlayerInputPacket {
    PacketType type = PacketType::PlayerInput;
    int32_t playerId;
    int32_t inputDirection;
};

#pragma pack(pop)

#endif