#include "ambient.h"
#include "../World/world.h"
#include <raylib.h>
#include <raymath.h>
#include <unistd.h>

int CalcAO(Block *block, unsigned int face, unsigned int vertex, const World *world) {
    bool side1 = false;
    bool side2 = false;
    bool corner = false;

    Vector3 Vertex0 = Vector3Add(block->Position, (Vector3){0.5, 0.5, 0.5}); // X + Y + Z +
    Vector3 Vertex1 = Vector3Add(block->Position, (Vector3){-0.5, 0.5, 0.5}); // X - Y + Z +
    Vector3 Vertex2 = Vector3Add(block->Position, (Vector3){-0.5, 0.5, -0.5}); // X - Y + Z -
    Vector3 Vertex3 = Vector3Add(block->Position, (Vector3){0.5, 0.5, -0.5}); // X + Y + Z -
    Vector3 Vertex4 = Vector3Add(block->Position, (Vector3){0.5, -0.5, 0.5}); // X + Y - Z +
    Vector3 Vertex5 = Vector3Add(block->Position, (Vector3){-0.5, -0.5, 0.5}); // X - Y - Z +
    Vector3 Vertex6 = Vector3Add(block->Position, (Vector3){-0.5, -0.5, -0.5}); // X - Y - Z -
    Vector3 Vertex7 = Vector3Add(block->Position, (Vector3){0.5, -0.5, -0.5}); // X + Y - Z -

    Vector3 faceVertices[6][4] = {
        // UP
        {Vertex0, Vertex3, Vertex2, Vertex1},

        // DOWN
        {Vertex4, Vertex5, Vertex6, Vertex7},

        // FRONT
        {Vertex0, Vertex1, Vertex5, Vertex4},

        // BACK
        {Vertex2, Vertex3, Vertex7, Vertex6},

        // RIGHT
        {Vertex0, Vertex4, Vertex7, Vertex3},

        // LEFT
        {Vertex1, Vertex2, Vertex6, Vertex5}
    };

    Vector3 faceNormals[6] = {
        {0, 1, 0},   // UP
        {0, -1, 0},  // DOWN
        {0, 0, 1},   // FRONT
        {0, 0, -1},  // BACK
        {1, 0, 0},   // RIGHT
        {-1, 0, 0}   // LEFT
    };

    Vector3 vertexChoosed = faceVertices[face][vertex];

    Vector3 direction = Vector3Subtract(vertexChoosed, block->Position);

    if (faceNormals[face].x != 0) direction.x = 0;
    if (faceNormals[face].y != 0) direction.y = 0;
    if (faceNormals[face].z != 0) direction.z = 0;

    Vector3 tangent1 = {0};
    Vector3 tangent2 = {0};

    if (faceNormals[face].x != 0) {
        tangent1.y = direction.y;
        tangent2.z = direction.z;
    } else if (faceNormals[face].y != 0) {
        tangent1.x = direction.x;
        tangent2.z = direction.z;
    } else {
        tangent1.x = direction.x;
        tangent2.y = direction.y;
    }
    
    Vector3 side1Offset = Vector3Add(faceNormals[face], Vector3Scale(tangent1, 2));
    Vector3 side2Offset = Vector3Add(faceNormals[face], Vector3Scale(tangent2, 2));
    Vector3 cornerOffset = Vector3Add(side1Offset, tangent2);

    Vector3 side1Pos = Vector3Add(block->Position, side1Offset);
    Vector3 side2Pos = Vector3Add(block->Position, side2Offset);
    Vector3 cornerPos = Vector3Add(block->Position, cornerOffset);

    Chunk *side1C = GetChunkByBlockPos(side1Pos, world);
    Chunk *side2C = GetChunkByBlockPos(side2Pos, world);
    Chunk *cornerC = GetChunkByBlockPos(cornerPos, world);

    side1 = side1C != NULL && (!GetBlockProperties(world, side1Pos, side1C->Position)->IsAir);
    side2 = side2C != NULL && (!GetBlockProperties(world, side2Pos, side2C->Position)->IsAir);
    corner = cornerC != NULL && (!GetBlockProperties(world, cornerPos, cornerC->Position)->IsAir);

    if (side1 && side2) {
        return 0;
    }

    return 3 - (side1 + corner + side2);
}