#ifndef MATH_H
#define MATH_H

#include <raylib.h>
#include <stdint.h>
#include "../World/world.h"

float min(float a, float b);
float max(float a, float b);

uint32_t CalculateChunkHash(Vector3 Position, unsigned int WorldLimit);
uint32_t CalculateBlockHash(Vector3 Position, unsigned int ChunkLimit);

void Rehash(World *world);
void RehashBlocks(Chunk *chunk);

int RoundToGride(int Value, int Gride);

#endif