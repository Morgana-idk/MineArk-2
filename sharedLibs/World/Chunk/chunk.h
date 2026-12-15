#ifndef CHUNK_H
#define CHUNK_H

#include <raylib.h>
#include "../../Ambientocclusion/ambient.h"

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
    unsigned int Index;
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
    /* -------------------
        0 = On Memory  -- \
        1 = Renderized -- |
        2 = On Disk ---- /
    -------------------*/

    BoundingBox ChunkBoundingBox;
    bool Exists;
    unsigned int *Indexes;
    unsigned int Limit;
} Chunk;

typedef struct ChunkList {
    Chunk *Chunks;
    unsigned int Size;
} ChunkList;
#endif