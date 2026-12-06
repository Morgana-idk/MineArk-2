#include "ambient.h"
#include "../World/world.h"
#include <raylib.h>
#include <raymath.h>

int CalcAO(Block *block, char face, char vertex, const World *world) {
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

    Vector3 vertexChoosed = faceVertices[face][vertex];

    Vector3 direction = Vector3Subtract(vertexChoosed, block->Position);
    
    Vector3 side1Offset = {direction.x * 2, 1, 0};
    Vector3 side2Offset = {0, 1, direction.z * 2};
    Vector3 cornerOffset = {direction.x * 2, 1, direction.z * 2};

    Vector3 side1Pos = Vector3Add(block->Position, side1Offset);
    Vector3 side2Pos = Vector3Add(block->Position, side2Offset);
    Vector3 cornerPos = Vector3Add(block->Position, cornerOffset);

    side1 = (!GetBlockProperties(world, side1Pos)->IsAir);
    side2 = (!GetBlockProperties(world, side2Pos)->IsAir);
    corner = (!GetBlockProperties(world, cornerPos)->IsAir);

    if (side1 && side2) {
        return 0;
    } else {
        return 3 - (side1 + corner + side2);
    }
}