#include <complex.h>
#include <cstddef>
#include <stdint.h>
#include <math.h>
#include <stdbool.h>
#include "world.h"
#include "../Memoria/memoria.h"
#include "../Network/network.h"
#include <stdint.h>
#include "../Math/math.h"
#include <stdlib.h>
#include <raylib.h>
#include "Chunk/chunk.h"
#include <raymath.h>
#include <unistd.h>

Block Air = (Block){-1, "", {}, -1, {}, true, {}, {}, 0};


const char *GetBlockNameByID(int ID) {
    static const char names[3][20] = {"Grass", "Dirt"};
    return names[ID];
}

Block GenerateBlock(int ID, Vector3 Position, int ChunkMom, unsigned int Index) {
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
        },
        Index
    };
}

Chunk GenerateChunk(int ID, Vector3 Position, World *world) {
    Chunk chunk = {0};
    chunk.Blocks = calloc(500, sizeof(Block));
    chunk.Size = 0;
    chunk.ChunkID = ID;
    chunk.Position = Position;
    chunk.GameState = 0;
    chunk.Exists = true;
    chunk.Indexes = calloc(500, sizeof(unsigned int));
    chunk.Limit = 500;
    chunk.ChunkBoundingBox = (BoundingBox){
        .min = {Position.x - 8.5, Position.y - 128, Position.z - 8.5},
        .max = {Position.x + 7.5, Position.y + 128, Position.z + 7.5}
    };

    for (int x = -8; x < 8; x++) {
        for (int z = -8; z < 8; z++) {
            Vector3 finalPosition = Vector3Add((Vector3){x, 0, z}, Position);

            uint32_t BlockHash = CalculateBlockHash(finalPosition, chunk.Limit);
            Block block = GenerateBlock(0, finalPosition, ID, BlockHash);

            LCTB(BlockHash, world, block, ID);
        }
    }

    return chunk;
}

void LCTC(uint32_t Index, World *world, Chunk chunk, AtlasInfo *Atlas) {
    if (Index >= world->Limit) return;

    if (world->Chunks[Index].Exists) {
        Index++;
        LCTC(Index, world, chunk, Atlas);
    } else {
        chunk.ChunkID = Index;
        world->Chunks[Index] = chunk;
        world->Indexes[world->Size] = Index;
        world->Size++;

        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){0, 2, 0}, Index, CalculateBlockHash((Vector3){0, 2, 0}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){0, 4, 0}, Index, CalculateBlockHash((Vector3){0, 4, 0}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){-5, 3, 0}, Index, CalculateBlockHash((Vector3){-5, 3, 0}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){-4, 4, 0}, Index, CalculateBlockHash((Vector3){-4, 4, 0}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){-5, 4, 1}, Index, CalculateBlockHash((Vector3){-5, 4, 1}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){7, 4, 3}, Index, CalculateBlockHash((Vector3){7, 4, 3}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){7, 4, 1}, Index, CalculateBlockHash((Vector3){7, 4, 1}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){2, 1, 4}, Index, CalculateBlockHash((Vector3){2, 1, 4}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){3, 2, 4}, Index, CalculateBlockHash((Vector3){3, 2, 4}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){4, 3, 4}, Index, CalculateBlockHash((Vector3){4, 3, 4}, chunk.Limit)); world->Chunks[Index].Size++;
        world->Chunks[Index].Blocks[world->Chunks[Index].Size] = GenerateBlock(1, (Vector3){5, 4, 4}, Index, CalculateBlockHash((Vector3){5, 4, 4}, chunk.Limit)); world->Chunks[Index].Size++;

        GenerateChunkMesh(&world->Chunks[Index], Atlas, world);
    }
}

void LCTB(uint32_t Index, World *world, Block block, unsigned int ChunkIndex) {
    if (ChunkIndex >= world->Limit) return;
    if (Index >= world[block.chunkMom].Limit) return;

    if (!world->Chunks[ChunkIndex].Blocks[Index].IsAir) {
        Index++;
        LCTB(Index, world, block, ChunkIndex);
    } else {
        world->Chunks[ChunkIndex].Blocks[Index].Index = Index;
        world->Chunks[ChunkIndex].Blocks[Index] = block;
        world->Chunks[ChunkIndex].Indexes[world->Chunks->Size] = Index;
        world->Chunks[ChunkIndex].Size++;
    }
}

World GenerateWorld(AtlasInfo *Atlas, Vector3 *lightDir) {
    World world = {0};
    world.Chunks = calloc(1000, sizeof(Chunk));
    world.Size = 0;
    world.lightDir = lightDir;
    world.Gravity = 22.81;
    world.Limit = 1000;
    world.Indexes = calloc(world.Limit, sizeof(unsigned int));

    for (int x = -1; x <= 1; x++) {
        for (int z = -1; z <= 1; z++) {

            Vector3 finalPosition = {
                x * 16,
                0,
                z * 16
            };

            uint32_t GeneratedHash = CalculateChunkHash(finalPosition, world.Limit);
            LCTC(GeneratedHash, &world, GenerateChunk(GeneratedHash, finalPosition, &world), Atlas);
        }
    }

    return world;
}

void DrawWorld(const World *world, Material *Material) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk *chunkTarget = &world->Chunks[world->Indexes[i]];

        if (chunkTarget->Exists) {
            DrawMesh(chunkTarget->Mesh, *Material, MatrixIdentity());
            DrawBoundingBox(chunkTarget->Blocks[128].BlockBoundingBox, RED);
            DrawBoundingBox(chunkTarget->ChunkBoundingBox, ORANGE);
        } else {
            return;
        }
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
        Chunk *chunkTarget = &world->Chunks[world->Indexes[k]];

        if (!chunkTarget->Exists) return;

        for (unsigned int r = 0; r < chunkTarget->Size; r++) {
            Block *actualBlock = &chunkTarget->Blocks[r];
            Vector3 actualP = actualBlock->Position;

            for (unsigned int i = 0; i < world->Size; i++) {
                Chunk *chunkTarget2 = &world->Chunks[world->Indexes[i]];

                if (!chunkTarget2->Exists) return;

                for (unsigned int j = 0; j < chunkTarget2->Size; j++) {
                    Block other = chunkTarget2->Blocks[j];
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

double GetBlockPropertiesTotalTime = 0.0;
unsigned long GetBlockPropertiesCalls = 0;

Block *GetBlockProperties(const World *world, Vector3 Position, Vector3 ChunkPosition) {
    double start = GetTime();
    Chunk *chunkTarget = SearchHashChunk(CalculateChunkHash(ChunkPosition, world->Limit), world, ChunkPosition);

    if (chunkTarget != NULL && chunkTarget->Exists) {
        for (unsigned int j = 0; j < chunkTarget->Size; j++) {
            if (Vector3Equals(chunkTarget->Blocks[j].Position, Position) == 1) {
                return &chunkTarget->Blocks[j];
            }
        }
    }

    GetBlockPropertiesTotalTime += (GetTime() - start) * 1000.0;
    GetBlockPropertiesCalls++;
    return &Air;
}

void GenerateChunkMesh(Chunk *Chunk, AtlasInfo *Atlas, const World *world) {
    // double start = GetTime();
    IsBlocksShadowed(world);
    // double end = GetTime();

    //printf("Shadow calculation: %.2f ms\n", (end - start) * 1000);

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


    // start = GetTime();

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

    /* end = GetTime();

    printf("Calls: %lu\n", GetBlockPropertiesCalls);
    printf("Total: %.3f ms\n", GetBlockPropertiesTotalTime);

    if (GetBlockPropertiesCalls > 0) {
        //printf("Average: %.6f ms\n", GetBlockPropertiesTotalTime / GetBlockPropertiesCalls);
    }

    printf("Mesh calculation: %.2f ms\n", (end - start) * 1000);

    start = GetTime(); */

    Chunk->Mesh.vertexCount = vertexCount;
    Chunk->Mesh.triangleCount = indexCount / 3;

    UploadMesh(&Chunk->Mesh, false);

    // end = GetTime();

    // printf("Upload calculation: %.2f ms\n", (end - start) * 1000);
}


bool IsFaceVisible(const World *world, Block *block, Vector3 normal) {
    Vector3 neighborsPos = Vector3Add(block->Position, normal);
    Chunk *neighborChunk = GetChunkByBlockPos(neighborsPos, world);

    if (neighborChunk != NULL && neighborChunk->Exists) {
        return GetBlockProperties(world, neighborsPos, neighborChunk->Position)->IsAir;
    }

    return true;
}

Block *GetFloorBlock(const World *world, const Player *Player) {
    Vector3 RoundedPosition = {roundf(Player->Position.x), roundf(Player->Position.y - 1), roundf(Player->Position.z)};
    Chunk *RoundedPositionChunk = GetChunkByBlockPos(RoundedPosition, world);

    if (RoundedPositionChunk != NULL && RoundedPositionChunk->Exists) {
        return GetBlockProperties(world, RoundedPosition, RoundedPositionChunk->Position);
    }

    return &Air;
}

void UpdatePlayerBoundingBox(Player *player) {
    player->PlayerBoundingBox = (BoundingBox){
            .min = {player->Position.x - 0.45, player->Position.y - 0.9, player->Position.z - 0.45},
            .max = {player->Position.x + 0.45, player->Position.y + 0.9, player->Position.z + 0.45}
    };
}

void GetPlayerChunk(const World *world, Player *player) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk ChunkTarget = world->Chunks[world->Indexes[i]];
        if (CheckCollisionBoxes(player->PlayerBoundingBox, ChunkTarget.ChunkBoundingBox)) {
            bool CanGenerate = true;
            if (player->PlayerChunks.Size > 0) {
                for (unsigned int j = 0; j < player->PlayerChunks.Size; j++) {
                    if (ChunkTarget.ChunkID == player->PlayerChunks.Chunks[j].ChunkID) {
                        CanGenerate = false;
                    }
                }
            }

            if (player->PlayerChunks.Size < 5 && CanGenerate) {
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
    if (world->Size > (world->Limit - 50)) return;
    for (unsigned int i = 0; i < player->PlayerChunks.Size; i++) {
        Chunk targetChunk = player->PlayerChunks.Chunks[i];

        for (int x = -1; x <= 1; x++) {
            for (int z = -1; z <= 1; z++) {
                Vector3 finalPosition = Vector3Add(targetChunk.Position, (Vector3){x * 16, 0, z * 16});
                bool CanGenerate = true;

                for (unsigned int j = 0; j < world->Size; j++) {
                    Chunk *chunkTarget = &world->Chunks[world->Indexes[j]];
                    if (Vector3Equals(finalPosition, chunkTarget->Position) == 1) {
                        CanGenerate = false;
                        break;
                    }
                }

                if (CanGenerate) {
                    Chunk NewChunk = GenerateChunk(world->Size, finalPosition, world);
                    uint32_t GeneratedHash = CalculateChunkHash(NewChunk.Position, world->Limit);

                    LCTC(GeneratedHash, world, NewChunk, Atlas);
                }
            }
        }
    }
}

void ReallocWorldChunks(World *world) {
    if (world->Size > (world->Limit - 100)) {
        unsigned int newLimit = world->Limit * 2;

        if (newLimit > 32000) {
            newLimit = world->Limit + 32000;
        }

        world->Chunks = realloc(world->Chunks, newLimit * sizeof(Chunk));
        world->Indexes = realloc(world->Indexes, newLimit * sizeof(unsigned int));
        world->Limit = newLimit;

        Rehash(world);
    }
}

Chunk NULLChunk = (Chunk){.Exists = 0};

Chunk *GetChunkByBlockPos(Vector3 BlockPos, const World *world) {
    Vector3 ChunkPos = (Vector3){RoundToGride(BlockPos.x, 16), 0, RoundToGride(BlockPos.z, 16)};
    uint32_t ChunkHash = CalculateChunkHash(ChunkPos, world->Limit);

    Chunk *chunk = SearchHashChunk(ChunkHash, world, ChunkPos);

    if (chunk != NULL && chunk->Exists) {
        return chunk;
    }

    return &NULLChunk;
}

Chunk *SearchHashChunk(uint32_t Index, const World *world, Vector3 ChunkPos) {
    Chunk *chunk = {0};

    if (world->Chunks[Index].Exists) {
        if (Vector3Equals(ChunkPos, world->Chunks[Index].Position) == 1) {
            chunk = &world->Chunks[Index];
        } else {
            Index++;
            chunk = SearchHashChunk(Index, world, ChunkPos);
        }
    }

    return chunk;
}
