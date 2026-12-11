#ifndef NETWORK_H
#define NETWORK_H

#include <raylib.h>
#include "../World/Chunk/chunk.h"
#include <enet/enet.h>
#include "Player/player.h"


typedef struct GameServer {
    Player *Players;
    unsigned int Size;

    unsigned int Port;
    const char *IP;
} GameServer;

unsigned char GeneratePlayer(const char *Name, Player *player, Vector3 Position);

unsigned char GenerateGameServer(unsigned int Port, const char *IP, GameServer *gameServer);

Player *SearchPlayerOnServer(unsigned int PlayerID, GameServer *gameServer);

unsigned char AddPlayerOnServer(const Player player, GameServer *gameServer);
unsigned char RemovePlayerOnServer(unsigned int PlayerID, GameServer *gameServer);

void UpdatePlayerOnServer(const Player player, GameServer *gameServer);

#endif