#ifndef SERVER_H
#define SERVER_H

#include "Protocol.h"

#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <cstring>
#include <enet/enet.h>

class Server
{
private:
    static constexpr size_t MAX_CONNECTIONS = 32;
    static constexpr size_t MAX_CHANNELS = 1;
    static constexpr uint32_t MAX_INCOMING_BANDWIDTH = 0;
    static constexpr uint32_t MAX_OUTGOING_BANDWIDTH = 0;

    ENetAddress address{};
    ENetHost *host = nullptr;
    ENetEvent event{};

public:
    explicit Server(uint16_t port)
    {
        if (enet_initialize() != 0)
            throw std::runtime_error("Failed to initialize ENet");

        address.host = ENET_HOST_ANY;
        address.port = port;

        host = enet_host_create(
            &address,
            MAX_CONNECTIONS,
            MAX_CHANNELS,
            MAX_INCOMING_BANDWIDTH,
            MAX_OUTGOING_BANDWIDTH);

        if (!host)
        {
            enet_deinitialize();
            throw std::runtime_error("Failed to create ENet server");
        }
    }

    ~Server()
    {
        if (host)
            enet_host_destroy(host);

        enet_deinitialize();
    }

    void run(
        const std::function<void()> &onConnect,
        const std::function<void()> &onDisconnect,
        const std::function<void(int, int)> &onMoveReceive
    )
    {
        while (enet_host_service(host, &event, 0) > 0)
        {
            switch (event.type)
            {
            case ENET_EVENT_TYPE_CONNECT:
                onConnect();
                break;

            case ENET_EVENT_TYPE_RECEIVE:
                handlePacket(event.packet, onMoveReceive);

                enet_packet_destroy(event.packet);
                break;

            case ENET_EVENT_TYPE_DISCONNECT:
                onDisconnect();
                break;

            default:
                break;
            }
        }
    }
};

void handlePacket(ENetPacket *packet, const std::function<void(int, int)> &onMoveReceive)
{
    if (packet->dataLength < sizeof(PacketType))
    {
        printf("[Security Warning] Pacote muito pequeno descartado (%s bytes)\n",
               packet->dataLength);
        return;
    }

    PacketType type = *reinterpret_cast<PacketType *>(packet->data);

    switch (type)
    {
    case PacketType::PlayerInput:
    {
        if (packet->dataLength != sizeof(PlayerInputPacket))
        {
            printf("[Security Warning] Tamanho de PlayerInput inválido!\n");
            return;
        }

        auto *inputData = reinterpret_cast<PlayerInputPacket *>(packet->data);

        if (inputData->inputDirection < -1 || inputData->inputDirection > 1)
        {
            printf("[Warning] Input fora do range: %d.\n", inputData->inputDirection);
            return;
        }

        onMoveReceive(inputData->playerId, inputData->inputDirection);
        break;
    }
    default:
        printf("[Warning] Tipo de pacote desconhecido: %d.\n", type);
        break;
    }
}

#endif