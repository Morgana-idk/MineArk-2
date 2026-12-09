#ifndef NETWORK_H
#define NETWORK_H

#include <raylib.h>
#include <enet/enet.h>

typedef struct Player {
    Vector3 Position;
    const char *Name;
    Mesh PlayerModel;
    unsigned int ID;
} Player;

typedef struct GameServer {
    Player *Players;
    unsigned int Size;

    unsigned int Port;
    const char *IP;
} GameServer;

unsigned char GeneratePlayer(const char *Name, Player *player);

unsigned char GenerateGameServer(unsigned int Port, const char *IP, GameServer *gameServer);

unsigned char AddPlayerOnServer(const Player player, const GameServer *gameServer);
unsigned char RemovePlayerOnServer(unsigned int PlayerID, const GameServer *gameServer);

#endif