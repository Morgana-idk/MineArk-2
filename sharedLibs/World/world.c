#include <math.h>
#include <stdbool.h>
#include "world.h"
#include "../Memoria/memoria.h"
#include "../Network/network.h"
#include <stdlib.h>
#include <raylib.h>
#include "Chunk/chunk.h"
#include <raymath.h>

Block Air = (Block){-1, "", {}, -1, {}, true, {}, {}};


const char *GetBlockNameByID(int ID) {
    static const char names[3][20] = {"Grass", "Dirt"};
    return names[ID];
}

Block GenerateBlock(int ID, Vector3 Position, int ChunkMom) {
    return (Block){
        ID,
        GetBlockNameByID(ID),
        Position,
        ChunkMom,
        (ShadowedFaces){0},
        false,
        (AmbientOcclusion){0},
        (BoundingBox){
            .min = {Position.x - 0.5, Position.y - 0.5, Position.z - 0.5},
            .max = {Position.x + 0.5, Position.y + 0.5, Position.z + 0.5}
        }
    };
}

Chunk GenerateChunk(int ID, Vector3 Position) {
    Chunk chunk = {0};
    chunk.Blocks = calloc(290, sizeof(Block));
    chunk.Size = 0;
    chunk.ChunkID = ID;
    chunk.Position = Position;
    chunk.GameState = 0;
    chunk.ChunkBoundingBox = (BoundingBox){
        .min = {Position.x - 8.5, Position.y - 128, Position.z - 8.5},
        .max = {Position.x + 7.5, Position.y + 128, Position.z + 7.5}
    };

    for (int x = -8; x < 8; x++) {
        for (int z = -8; z < 8; z++) {
            Vector3 finalPosition = Vector3Add((Vector3){x, 0, z}, Position);

            Block block = GenerateBlock(0, finalPosition, ID);
            chunk.Blocks[chunk.Size] = block;
            chunk.Size++;
        }
    }

    return chunk;
}

World GenerateWorld(AtlasInfo *Atlas, Vector3 *lightDir) {
    World world = {0};
    world.Chunks = calloc(50, sizeof(Chunk));
    world.Size = 0;
    world.lightDir = lightDir;
    world.Gravity = 22.81;

    for (int x = -1; x <= 1; x++) {
        for (int z = -1; z <= 1; z++) {

            Vector3 finalPosition = {
                x * 16,
                0,
                z * 16
            };

            world.Chunks[world.Size] = GenerateChunk(world.Size, finalPosition);
            world.Size++;
        }
    }

    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){0, 2, 0}, 4);
    world.Chunks[4].Size++;
    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){0, 4, 0}, 4);
    world.Chunks[4].Size++;

    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){-5, 3, 0}, 4);
    world.Chunks[4].Size++;
    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){-4, 4, 0}, 4);
    world.Chunks[4].Size++;
    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){-5, 4, 1}, 4);
    world.Chunks[4].Size++;

    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){7, 4, 3}, 4);
    world.Chunks[4].Size++;
    world.Chunks[4].Blocks[world.Chunks[4].Size] = GenerateBlock(1, (Vector3){7, 4, 1}, 4);
    world.Chunks[4].Size++;

    for (unsigned int i = 0; i < world.Size; i++) {
        Chunk *chunk = &world.Chunks[i];

        GenerateChunkMesh(chunk, Atlas, &world);
    }

    return world;
}

void DrawWorld(const World *world, Material *Material) {
    for (unsigned int i = 0; i < world->Size; i++) {
        DrawMesh(world->Chunks[i].Mesh, *Material, MatrixIdentity());
        DrawBoundingBox(world->Chunks[i].Blocks[128].BlockBoundingBox, RED);
        DrawBoundingBox(world->Chunks[i].ChunkBoundingBox, ORANGE);
    }
}

void DrawPlayers(const GameServer *gameServer) {
    if (gameServer->Size > 0) {
        for (unsigned int i = 0; i < gameServer->Size; i++) {
            Player target = gameServer->Players[i];

            Material PlayerMaterial = LoadMaterialDefault();
            PlayerMaterial.maps[MATERIAL_MAP_DIFFUSE].color = RED;
            Matrix transform = MatrixTranslate(target.Position.x, target.Position.y, target.Position.z);

            DrawMesh(target.PlayerModel, PlayerMaterial, transform);
            DrawBoundingBox(target.PlayerBoundingBox, BLUE);
        }
    }
}

void IsBlocksShadowed(const World *world) {
    Vector3 *lightDir = world->lightDir;

    for (unsigned int k = 0; k < world->Size; k++) {
        for (unsigned int r = 0; r < world->Chunks[k].Size; r++) {
            Block *actualBlock = &world->Chunks[k].Blocks[r];
            Vector3 actualP = actualBlock->Position;

            for (unsigned int i = 0; i < world->Size; i++) {
                for (unsigned int j = 0; j < world->Chunks[i].Size; j++) {
                    Block other = world->Chunks[i].Blocks[j];
                    Vector3 otherP = other.Position;

                    if (other.ID != 0) {
                        if (lightDir->x > 0) {
                            if (otherP.x > actualP.x && otherP.y == actualP.y && otherP.z == actualP.z) {
                                actualBlock->ShadowedFaces.Right = 1;
                            }
                        }
                        if (lightDir->x < 0) {
                            if (otherP.x < actualP.x && otherP.y == actualP.y && otherP.z == actualP.z) {
                                actualBlock->ShadowedFaces.Left = 1;
                            }
                        }
                        if (lightDir->y > 0) {
                            if (otherP.y > actualP.y && otherP.x == actualP.x && otherP.z == actualP.z) {
                                actualBlock->ShadowedFaces.Top = 1;
                            }
                        }
                        if (lightDir->y < 0) {
                            if (otherP.y < actualP.y && otherP.x == actualP.x && otherP.z == actualP.z) {
                                actualBlock->ShadowedFaces.Bottom = 1;
                            }
                        }
                        if (lightDir->z > 0) {
                            if (otherP.z > actualP.z && otherP.y == actualP.y && otherP.x == actualP.x) {
                                actualBlock->ShadowedFaces.Front = 1;
                            }
                        }
                        if (lightDir->z < 0) {
                            if (otherP.z < actualP.z && otherP.y == actualP.y && otherP.x == actualP.x) {
                                actualBlock->ShadowedFaces.Back = 1;
                            }
                        }
                    }
                }

            }
        }
    }
}


Block *GetBlockProperties(const World *world, Vector3 Position) {
    for (unsigned int i = 0; i < world->Size; i++) {
        for (unsigned int j = 0; j < world->Chunks[i].Size; j++) {
            if (Vector3Equals(world->Chunks[i].Blocks[j].Position, Position) == 1) {
                return &world->Chunks[i].Blocks[j];
            }
        }
    }

    return &Air;
}

BlockList GetBlockNeighbors(const World *world, Vector3 Position, bool Corners) {
    int index = 0;

    BlockList neighbors = {0};
    neighbors.Blocks = calloc(30, sizeof(Block));

    for (int x = -1; x <= 1; x++) {
        for (int y = -1; y <= 1; y++) {
            for (int z = -1; z <= 1; z++) {

                if (!Corners && !(
                    (x == -1 && y == 0 && z == 0) ||
                    (x == 1 && y == 0 && z == 0) ||
                    (x == 0 && y == -1 && z == 0) ||
                    (x == 0 && y == 1 && z == 0) ||
                    (x == 0 && y == 0 && z == -1) ||
                    (x == 0 && y == 0 && z == 1)
                )) {continue;}

                if (Vector3Equals(Vector3Add(Position, (Vector3){x, y, z}), Position) == 0) {
                    Block *target = GetBlockProperties(world, Vector3Add(Position, (Vector3){x, y, z}));

                    if (!target->IsAir) neighbors.Blocks[index] = *target;

                    index++;
                    neighbors.Size++;
                }
            }
        }
    }

    return neighbors;
}

void GenerateChunkMesh(Chunk *Chunk, AtlasInfo *Atlas, const World *world) {
    IsBlocksShadowed(world);

    unsigned int vertexCount = 0;
    unsigned int indexCount = 0;

    unsigned int maxVertexCount = Chunk->Size * 24;
    unsigned int maxIndexCount = Chunk->Size * 36;

    Chunk->Mesh.vertexCount = vertexCount;
    Chunk->Mesh.triangleCount = indexCount / 3;

    Chunk->Mesh.vertices = calloc(maxVertexCount * 3, sizeof(float));
    Chunk->Mesh.texcoords = calloc(maxVertexCount * 2, sizeof(float));
    Chunk->Mesh.normals = calloc(maxVertexCount * 3, sizeof(float));
    Chunk->Mesh.colors = calloc(maxVertexCount * 4, sizeof(unsigned char));
    Chunk->Mesh.indices = calloc(maxIndexCount, sizeof(unsigned short));


    for (unsigned int i = 0; i < Chunk->Size; i++) {
        Block *block = &Chunk->Blocks[i];

        // VERTEX ------------------------------

        // UP ^^^^^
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
            {0, 1, 0},   // Up
            {0, -1, 0},  // DOWN 
            {0, 0, 1},   // FRONT
            {0, 0, -1},  // BACK
            {1, 0, 0},   // RIGHT
            {-1, 0, 0}   // LEFT
        };

        Rectangle uv = Atlas->AtlasUVs[block->ID];

        float uMin = uv.x / 256.0f;
        float vMin = uv.y / 256.0f;

        float uMax = (uv.x + uv.width) / 256.0f;
        float vMax = (uv.y + uv.height) / 256.0f;

        Vector2 faceUVs[4] = {
        {uMin, vMin},
        {uMax, vMin},
        {uMax, vMax},
        {uMin, vMax}
        };

        unsigned char faceIndices[6] = {
            0, 1, 2,
            0, 2, 3,
        };


        for (int face = 0; face < 6; face++) {
            if (IsFaceVisible(world, block, faceNormals[face])) {
                unsigned int firstVertex = vertexCount;
                for (int vertex = 0; vertex < 4; vertex++) {

                    unsigned int index = vertexCount * 3;
                    unsigned int uvIndex = vertexCount * 2;
                    unsigned int colorsIndex = vertexCount * 4;

                    Chunk->Mesh.vertices[index] = faceVertices[face][vertex].x;
                    Chunk->Mesh.vertices[index + 1] = faceVertices[face][vertex].y;
                    Chunk->Mesh.vertices[index + 2] = faceVertices[face][vertex].z;


                    Chunk->Mesh.texcoords[uvIndex] = faceUVs[vertex].x;
                    Chunk->Mesh.texcoords[uvIndex + 1] = faceUVs[vertex].y;


                    Chunk->Mesh.normals[index] = faceNormals[face].x;
                    Chunk->Mesh.normals[index + 1] = faceNormals[face].y;
                    Chunk->Mesh.normals[index + 2] = faceNormals[face].z;


                    Chunk->Mesh.colors[colorsIndex] = 255;
                    Chunk->Mesh.colors[colorsIndex + 1] = 255;
                    Chunk->Mesh.colors[colorsIndex + 2] = 255;
                    Chunk->Mesh.colors[colorsIndex + 3] = 255;

                    if (block->ShadowedFaces.Top && face == 0) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }
                    if (block->ShadowedFaces.Bottom && face == 1) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }
                    if (block->ShadowedFaces.Front && face == 2) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }
                    if (block->ShadowedFaces.Back && face == 3) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }
                    if (block->ShadowedFaces.Right && face == 4) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }
                    if (block->ShadowedFaces.Left && face == 5) {
                        Chunk->Mesh.colors[colorsIndex] = 120;
                        Chunk->Mesh.colors[colorsIndex + 1] = 120;
                        Chunk->Mesh.colors[colorsIndex + 2] = 120;
                    }


                    unsigned int AO = CalcAO(block, face, vertex, world);

                    if (AO == 0) {
                        Chunk->Mesh.colors[colorsIndex] = 90;
                        Chunk->Mesh.colors[colorsIndex + 1] = 90;
                        Chunk->Mesh.colors[colorsIndex + 2] = 90;
                    }
                    if (AO == 1) {
                        Chunk->Mesh.colors[colorsIndex] = 100;
                        Chunk->Mesh.colors[colorsIndex + 1] = 100;
                        Chunk->Mesh.colors[colorsIndex + 2] = 100;
                    }
                    if (AO == 2) {
                        Chunk->Mesh.colors[colorsIndex] = 110;
                        Chunk->Mesh.colors[colorsIndex + 1] = 110;
                        Chunk->Mesh.colors[colorsIndex + 2] = 110;
                    }

                    vertexCount++;
                }

                // INDEX --------------------------------

                for (unsigned int j = 0; j < 6; j++) {
                    Chunk->Mesh.indices[indexCount++] = firstVertex + faceIndices[j];
                }
            }
        }
    }

    Chunk->Mesh.vertexCount = vertexCount;
    Chunk->Mesh.triangleCount = indexCount / 3;

    UploadMesh(&Chunk->Mesh, false);
}


bool IsFaceVisible(const World *world, Block *block, Vector3 normal) {
    Vector3 neighborsPos = Vector3Add(block->Position, normal);

    return GetBlockProperties(world, neighborsPos)->IsAir;
}

Block *GetFloorBlock(const World *world, const Player *Player) {
    Vector3 RoundedPosition = {roundf(Player->Position.x), roundf(Player->Position.y - 1), roundf(Player->Position.z)};
    return GetBlockProperties(world, RoundedPosition);
}

void UpdatePlayerBoundingBox(Player *player) {
    player->PlayerBoundingBox = (BoundingBox){
            .min = {player->Position.x - 0.45, player->Position.y - 0.9, player->Position.z - 0.45},
            .max = {player->Position.x + 0.45, player->Position.y + 0.9, player->Position.z + 0.45}
    };
}

void GetPlayerChunk(const World *world, Player *player) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk ChunkTarget = world->Chunks[i];
        if (CheckCollisionBoxes(player->PlayerBoundingBox, ChunkTarget.ChunkBoundingBox)) {
            if (player->PlayerChunks.Size > 0) {
                for (unsigned int j = 0; j < player->PlayerChunks.Size; j++) {
                    if (ChunkTarget.ChunkID == player->PlayerChunks.Chunks[j].ChunkID) {
                        continue;
                    }
                }
            }

            if (player->PlayerChunks.Size < 5) {
                player->PlayerChunks.Chunks[player->PlayerChunks.Size] = ChunkTarget;
                player->PlayerChunks.Size++;
            }
        } else {
            if (player->PlayerChunks.Size > 0) {
                for (unsigned int j = 0; j < player->PlayerChunks.Size; j++) {
                    if (ChunkTarget.ChunkID == player->PlayerChunks.Chunks[j].ChunkID) {
                        player->PlayerChunks.Chunks[j] = player->PlayerChunks.Chunks[player->PlayerChunks.Size - 1];
                        player->PlayerChunks.Chunks[player->PlayerChunks.Size - 1] = (Chunk){0};
                        player->PlayerChunks.Size--;
                    }
                }
            }
        }
        continue;
    }
}


void GenerateNewChunks(World *world, Player *player, AtlasInfo *Atlas) {
    if (player->PlayerChunks.Size <= 0) return;
    for (unsigned int i = 0; i < player->PlayerChunks.Size; i++) {
        Chunk targetChunk = player->PlayerChunks.Chunks[i];

        for (int x = -1; x <= 1; x++) {
            for (int z = -1; z <= 1; z++) {
                Vector3 finalPosition = Vector3Add(targetChunk.Position, (Vector3){x * 16, 0, z * 16});
                bool CanGenerate = true;

                for (unsigned int j = 0; j < world->Size; j++) {
                    if (Vector3Equals(finalPosition, world->Chunks[j].Position) == 1) {
                        CanGenerate = false;
                        break;
                    }
                }

                if (CanGenerate) {
                    Chunk NewChunk = GenerateChunk(world->Size, finalPosition);

                    world->Chunks[world->Size] = NewChunk;
                    world->Size++;

                    GenerateChunkMesh(&world->Chunks[world->Size - 1], Atlas, world);
                }
            }
        }
    }
}
