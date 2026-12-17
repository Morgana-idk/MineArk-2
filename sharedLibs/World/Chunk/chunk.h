#ifndef CHUNK_H
#define CHUNK_H

#include <raylib.h>
#include "../../Ambientocclusion/ambient.h"

typedef struct ShadowedFaces{
    unsigned int Top;
    unsigned int Bottom;
    unsigned int Right;
    unsigned int Left;
    unsigned int Front;
    unsigned int Back;
} ShadowedFaces;

typedef struct LightSource {
    Vector3 Position;
    unsigned int LightLevel;
} LightSource;

typedef struct Block {
    int ID;
    const char *Name;
    Vector3 Position;
    int chunkMom;
    ShadowedFaces ShadowedFaces;
    bool IsAir;
    AmbientOcclusion AO;

    BoundingBox BlockBoundingBox;
    unsigned int Index;
    LightSource BlockLightSource;
} Block;

typedef struct BlockList {
    Block **Blocks;
    unsigned int Size;
} BlockList;

typedef struct Chunk {
    Block *Blocks;
    unsigned int Size;
    unsigned int ChunkID;
    Vector3 Position;

    Mesh Mesh;
    unsigned int GameState;
    /* -------------------
        0 = On Memory  -- \
        1 = Renderized -- |
        2 = On Disk ---- /
    -------------------*/

    BoundingBox ChunkBoundingBox;
    bool Exists;
    unsigned int *Indexes;
    unsigned int Limit;
    unsigned int *LightBlocksIndexes;
    unsigned int LightBlocksSize;
} Chunk;

typedef struct ChunkList {
    Chunk *Chunks;
    unsigned int Size;
} ChunkList;


#endif