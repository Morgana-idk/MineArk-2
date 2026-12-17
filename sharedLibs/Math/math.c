#include "math.h"
#include <raylib.h>
#include <unistd.h>
#include "../World/world.h"

Block Air2 = (Block){-1, "", {}, -1, {}, true, {}, {}, 0, (LightSource){{}, 0}};

float min(float a, float b) {
    return (a < b) ? a : b;
}

float max(float a, float b) {
    return (a > b) ? a : b;
}

#include <stdint.h>

uint32_t CalculateChunkHash(Vector3 Position, unsigned int WorldLimit) {
    uint32_t hash = (uint32_t)Position.x * 73856093u;
    hash ^= (uint32_t)Position.z * 83492791u;
    return hash % WorldLimit;
}

uint32_t CalculateBlockHash(Vector3 Position, unsigned int ChunkLimit) {
    uint32_t hash = (uint32_t)Position.x * 73154263u;
    hash ^= (uint32_t)Position.y * 56836928u;
    hash ^= (uint32_t)Position.z * 83492791u;
    return hash % ChunkLimit;
}

void Rehash(World *world) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk chunkTarget = world->Chunks[world->Indexes[i]];

        world->Chunks[CalculateChunkHash(chunkTarget.Position, world->Limit)] = chunkTarget;
        world->Chunks[world->Indexes[i]] = (Chunk){0};
        world->Indexes[i] = CalculateChunkHash(chunkTarget.Position, world->Limit);
    }
}

void RehashBlocks(Chunk *chunk) {
    for (unsigned int i = 0; i < chunk->Size; i++) {
        Block BlockTarget = chunk->Blocks[chunk->Indexes[i]];

        chunk->Blocks[CalculateBlockHash(BlockTarget.Position, chunk->Limit)] = BlockTarget;
        chunk->Blocks[chunk->Indexes[i]] = Air2;
        chunk->Indexes[i] = CalculateBlockHash(BlockTarget.Position, chunk->Limit);
    }
}

int RoundToGride(int Value, int Gride) {
    return ((Value + Gride - 1 / Gride) * Gride);
}