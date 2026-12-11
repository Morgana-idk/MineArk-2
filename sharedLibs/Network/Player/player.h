#ifndef PLAYER_H
#define PLAYER_H

#include <raylib.h>
#include "../../World/Chunk/chunk.h"

typedef struct Player {
    Vector3 Position;
    const char *Name;
    Mesh PlayerModel;
    unsigned int ID;

    float WalkSpeed;
    BoundingBox PlayerBoundingBox;
    ChunkList PlayerChunks;
    bool IsGrounded;
} Player;

#endif