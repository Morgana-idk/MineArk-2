#include "math.h"
#include <raylib.h>
#include <unistd.h>
#include "../World/world.h"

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

void Rehash(World *world) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk chunkTarget = world->Chunks[world->Indexes[i]];

        world->Chunks[CalculateChunkHash(chunkTarget.Position, world->Limit)] = chunkTarget;
        world->Indexes[i] = CalculateChunkHash(chunkTarget.Position, world->Limit);
        world->Chunks[world->Indexes[i]] = (Chunk){0};
    }
}

int RoundToGride(int Value, int Gride) {
    return ((Value + Gride - 1 / Gride) * Gride);
}