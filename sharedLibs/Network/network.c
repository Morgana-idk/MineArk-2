#include "raylib.h"
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "network.h"
#include "Player/player.h"

#define SERVER_CAPACITY 20

Player NULLPlayer = (Player){0};

unsigned char GeneratePlayer(const char *Name, Player *player, Vector3 Position) {

    if (player->ID == 0) {
        Mesh Model = GenMeshCube(0.9, 1.8, 0.9);

        Model.colors = calloc(Model.vertexCount * 4, sizeof(unsigned char));

        for (unsigned int vertex = 0; vertex < (unsigned int)Model.vertexCount; vertex++) {
            unsigned int index = vertex * 4;

            Model.colors[index] = 255;
            Model.colors[index + 1] = 255;
            Model.colors[index + 2] = 255;
            Model.colors[index + 3] = 255;
        }
        srand(time(NULL));

        unsigned int ID = 1111 + rand() % (9999 - 1111 + 1);

        player->Position = Position;
        player->Name = strdup(Name);
        player->ID = ID;
        player->PlayerModel = Model;
        player->WalkSpeed = 2.65f;
        player->PlayerChunks = (ChunkList){calloc(5, sizeof(Chunk)), 0};

        if (player->PlayerChunks.Chunks == NULL) {
            return 0;
        }

        player->PlayerBoundingBox = (BoundingBox){
            .min = {player->Position.x - 0.45, player->Position.y - 0.9, player->Position.z - 0.45},
            .max = {player->Position.x + 0.45, player->Position.y + 0.9, player->Position.z + 0.45}
        };
        player->IsGrounded = false;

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

Player *SearchPlayerOnServer(unsigned int PlayerID, GameServer *gameServer) {
    if (gameServer->Port != 0 && PlayerID != 0) {
        for (unsigned int i = 0; i < gameServer->Size; i++) {
            Player *target = &gameServer->Players[i];

            if (target->ID == PlayerID) {
                return target;
            }
        }
    }

    return &NULLPlayer;
}

unsigned char AddPlayerOnServer(const Player player, GameServer *gameServer) {
    if (gameServer->Size < 20) {
        bool Logged = false;

        for (unsigned int i = 0; i < SERVER_CAPACITY; i++) {
            if (gameServer->Players[i].ID == player.ID) {
                Logged = true;
            }
        }

        if (!Logged) {
            gameServer->Players[gameServer->Size] = player;
            gameServer->Size++;
            return 1;
        }
    }
    
    return 0;
}

unsigned char RemovePlayerOnServer(unsigned int PlayerID, GameServer *gameServer) {
    for (unsigned int i = 0; i < gameServer->Size; i++) {
        Player target = gameServer->Players[i];

        if (target.ID == PlayerID) {
            gameServer->Players[i] = gameServer->Players[gameServer->Size - 1];
            gameServer->Players[gameServer->Size - 1] = (Player){0};
            gameServer->Size--;
            return 1;
        }
    }

    return 0;
}

void UpdatePlayerOnServer(const Player player, GameServer *gameServer) {
    Player *target = SearchPlayerOnServer(player.ID, gameServer);

    if (target->ID != 0 && target->ID == player.ID) {
        
        target->ID = player.ID;
        target->PlayerModel = player.PlayerModel;
        target->Name = player.Name;
        target->Position = player.Position;
        target->WalkSpeed = player.WalkSpeed;
        target->PlayerBoundingBox = (BoundingBox){
            .min = {player.Position.x - 0.45, player.Position.y - 0.9, player.Position.z - 0.45},
            .max = {player.Position.x + 0.45, player.Position.y + 0.9, player.Position.z + 0.45}
        };
    }
}