#ifndef SERVER_H
#define SERVER_H

#include "Protocol.h"

#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <cstring>
#include <enet/enet.h>
#include <functional>

inline void handlePacket(
    ENetPeer *peer,
    ENetPacket *packet,
    const std::function<void(int, int)> &onMoveReceive,
    const std::function<void(int)> &onPause);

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

    void broadcast(const void *data, size_t length)
    {
        ENetPacket *packet = enet_packet_create(data, length, 0);
        enet_host_broadcast(host, 0, packet);
        enet_host_flush(host);
    }

    void sendToPeer(ENetPeer *peer, const void *data, size_t length)
    {
        ENetPacket *packet = enet_packet_create(data, length, 0);
        enet_peer_send(peer, 0, packet);
        enet_host_flush(host);
    }

    void run(
        const std::function<void(ENetPeer *)> &onConnect,
        const std::function<void(ENetPeer *)> &onDisconnect,
        const std::function<void(int, int)> &onMoveReceive,
        const std::function<void(int)> &onPause)
    {
        while (enet_host_service(host, &event, 0) > 0)
        {
            switch (event.type)
            {
            case ENET_EVENT_TYPE_CONNECT:
                onConnect(event.peer);
                break;

            case ENET_EVENT_TYPE_RECEIVE:
                handlePacket(event.peer, event.packet, onMoveReceive, onPause);

                enet_packet_destroy(event.packet);
                break;

            case ENET_EVENT_TYPE_DISCONNECT:
                onDisconnect(event.peer);
                break;

            default:
                break;
            }
        }
    }
};

inline void handlePacket(ENetPeer *peer, ENetPacket *packet, const std::function<void(int, int)> &onMoveReceive, const std::function<void(int)> &onPause)
{
    if (packet->dataLength < sizeof(PacketType))
    {
        printf("[Security Warning] Pacote muito pequeno descartado (%zu bytes)\n",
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

        if (peer->data == nullptr)
            return;

        auto *inputData = reinterpret_cast<PlayerInputPacket *>(packet->data);

        if (inputData->inputDirection < -1 || inputData->inputDirection > 1)
        {
            printf("[Warning] Input fora do range: %d.\n", inputData->inputDirection);
            return;
        }

        int playerId = *static_cast<int *>(peer->data);

        onMoveReceive(playerId, inputData->inputDirection);
        break;
    }
    case PacketType::Pause:
    {
        if (peer->data == nullptr)
            return;

        int playerId = *static_cast<int *>(peer->data);

        onPause(playerId);
        break;
    }
    default:
        printf("[Warning] Tipo de pacote desconhecido: %d.\n", type);
        break;
    }
}

#endif