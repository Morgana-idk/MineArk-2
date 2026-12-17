#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>
#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include "../Memoria/memoria.h"
#include "../Ambientocclusion/ambient.h"
#include "Chunk/chunk.h"
#include "../Network/Player/player.h"
#include "../Network/network.h"
#include <stdint.h>

typedef struct World {
    Chunk *Chunks;
    unsigned int Size;

    Vector3 *lightDir;
    float Gravity;
    unsigned int Limit;
    unsigned int *Indexes;
} World;


World GenerateWorld(AtlasInfo *Atlas, Vector3 *lightDir);

Chunk GenerateChunk(int ID, Vector3 Position);

Block GenerateBlock(int ID, Vector3 Position, Chunk *chunk);

const char *GetBlockNameByID(int ID);

void DrawWorld(const World *world, Material *Material);

void DrawPlayers(const GameServer *gameServer);

void SetBlockIlumination(const World *world);

Block *GetBlockProperties(const World *world, Vector3 Position, Vector3 ChunkPosition);

BlockList GetBlockNeighbors(const World *world, Vector3 Position);

void GenerateChunkMesh(Chunk *Chunk, AtlasInfo *Atlas, const World *world, bool regenerate);

bool IsFaceVisible(const World *world, Block *block, Vector3 normal);

Block *GetFloorBlock(const World *world, const Player *Player);

void UpdatePlayerBoundingBox(Player *player);

void GetPlayerChunk(const World *world, Player *player);

void GenerateNewChunks(World *world, Player *Player, AtlasInfo *Atlas);

void ReallocWorldChunks(World *world);

Chunk *GetChunkByBlockPos(Vector3 BlockPos, const World *world);

void LCTC(uint32_t Index, World *world, Chunk chunk, AtlasInfo *Atlas);

void LCTB(uint32_t Index, Chunk *chunk, Block block);

Chunk *SearchHashChunk(uint32_t Index, const World *world, Vector3 ChunkPos);

Block *SearchHashBlock(uint32_t Index, const Chunk *chunk, Vector3 BlockPos);

void ReallocChunkBlocks(Chunk *chunk);

#endif