#ifndef WORLD_H
#define WORLD_H

#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include "../Memoria/memoria.h"
#include "../Ambientocclusion/ambient.h"
#include "../Network/network.h"

typedef struct ShadowedFaces{
    int Top;
    int Bottom;
    int Right;
    int Left;
    int Front;
    int Back;
} ShadowedFaces;

typedef struct Block {
    int ID;
    const char *Name;
    Vector3 Position;
    int chunkMom;
    ShadowedFaces ShadowedFaces;
    bool IsAir;
    AmbientOcclusion AO;

    BoundingBox BlockBoundingBox;
} Block;

typedef struct BlockList {
    Block *Blocks;
    unsigned int Size;
} BlockList;

typedef struct Chunk {
    Block *Blocks;
    unsigned int Size;
    unsigned int ChunkID;
    Vector3 Position;

    Mesh Mesh;
    unsigned int GameState;
    /* -----------------OPI
        0 = On Memory  -- \
        1 = Renderized -- |
        2 = On Disk ---- /
    -------------------*/

    BoundingBox ChunkBoundingBox;
} Chunk;

typedef struct World {
    Chunk *Chunks;
    unsigned int Size;

    Vector3 *lightDir;
    float Gravity;
} World;

World GenerateWorld(AtlasInfo *Atlas, Vector3 *lightDir);

Chunk GenerateChunk(int ID, Vector3 Position);

Block GenerateBlock(int ID, Vector3 Position, int ChunkMom);

const char *GetBlockNameByID(int ID);

void DrawWorld(const World *world, Material *Material);

void DrawPlayers(const GameServer *gameServer);

void IsBlocksShadowed(const World *world);

Block *GetBlockProperties(const World *world, Vector3 Position);

BlockList GetBlockNeighbors(const World *world, Vector3 Position, bool Corners);

void GenerateChunkMesh(Chunk *Chunk, AtlasInfo *Atlas, World *world);

bool IsFaceVisible(const World *world, Block *block, Vector3 normal);

void GenerateNewChunks(const World *world);

Block *GetFloorBlock(const World *world, const Player *Player);

void UpdatePlayerBoundingBox(Player *player);

void GetPlayerChunk(const World *world, Player *player);

#endif