#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include "network.h"

#define SERVER_CAPACITY 20

unsigned char GeneratePlayer(const char *Name, Player *player) {

    if (player->ID == 0) {
        Mesh Model = GenMeshCube(0.9, 1.8, 0.9);

        for (unsigned int vertex = 0; vertex < (4 * 6); vertex++) {
            Model.colors[vertex] = 255;
            Model.colors[vertex + 1] = 100;
            Model.colors[vertex + 2] = 100;
            Model.colors[vertex + 3] = 255;
        }

        unsigned int ID = 1111 + rand() % (9999 - 1111 + 1);

        player->Position = (Vector3){0};
        player->Name = strdup(Name);
        player->ID = ID;
        player->PlayerModel = Model;

        return 1;
    }

    return 0;
}

unsigned char GenerateGameServer(unsigned int Port, const char *IP, GameServer *gameServer) {
    if (gameServer->Port == 0) {

        gameServer->Players = calloc(SERVER_CAPACITY + 1, sizeof(Player));
        gameServer->Size = 0;
        gameServer->Port = Port;
        gameServer->IP = strdup(IP);

        return 1;
    }

    return 0;
}

unsigned char AddPlayerOnServer(const Player player, const GameServer *gameServer) {
    if (gameServer->Size < 20) {
        bool Logged = false;

        for (unsigned int i = 0; i < SERVER_CAPACITY; i++) {
            if (gameServer->Players[i].ID == player.ID) {
                Logged = true;
            }
        }

        if (!Logged) {
            gameServer->Players[gameServer->Size] = player;
            return 1;
        }
    }
    
    return 0;
}

unsigned char RemovePlayerOnServer(unsigned int PlayerID, const GameServer *gameServer) {
    for (unsigned int i = 0; i < gameServer->Size; i++) {
        Player target = gameServer->Players[i];

        if (target.ID == PlayerID) {
            gameServer->Players[i] = gameServer->Players[gameServer->Size - 1];
            gameServer->Players[gameServer->Size - 1] = (Player){0};
            return 1;
        }
    }

    return 0;
}