#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <raylib.h>
#include <raymath.h>
#include "../sharedLibs/World/world.h"
#include "../sharedLibs/World/Chunk/chunk.h"
#include "../sharedLibs/Memoria/memoria.h"
#include "../sharedLibs/Network/network.h"
#include <enet/enet.h>
#include "../sharedLibs/Math/math.h"

#define screenH 450
#define screenW 800

int main() {
    GameServer gameServer = {0};
    Player player = {0};

    const char *name = "Modulescript";

    Camera3D camera = {0};
    camera.position = (Vector3){0, 5, 0};
    camera.target = (Vector3){0, 1.62, 4};
    camera.up = (Vector3){0, 1, 0};

    camera.fovy = 90.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    InitWindow(screenW, screenH, "MineArk 2");
    SetTargetFPS(60);


    AtlasInfo TextureAtlas = LoadResources();
    Material AtlasMaterial = LoadMaterialDefault();

    AtlasMaterial.maps[MATERIAL_MAP_DIFFUSE].texture = TextureAtlas.TextureAtlas;

    Shader lighthing = LoadShader("shaders/glsl330/lighting.vs", "shaders/glsl330/lighting.fs");
    Vector3 lightDir = (Vector3){0, 0, 0};

    AtlasMaterial.shader = lighthing;

    int lightDirLoc = GetShaderLocation(lighthing, "lightDir");
    SetShaderValue(lighthing, lightDirLoc, &lightDir, SHADER_UNIFORM_VEC3);



    World world = GenerateWorld(&TextureAtlas, &lightDir);

    int blocos = 0;

    for (unsigned int i = 0; i < world.Size; i++) blocos += world.Chunks[i].Size;
    char worldInfo[50];
    char playerInfo[200];

    DisableCursor();

    if (gameServer.Port == 0) {
        if (GenerateGameServer(3008, "127.0.0.1", &gameServer) != 1) {
            return 1;
        }
    }

    if (player.ID == 0) {
        if (GeneratePlayer(name, &player, (Vector3){0, 20, 3}) != 1) {
            return 1;
        }
    }

    if (AddPlayerOnServer(player, &gameServer) != 1) {
        return 1;
    }

    float yaw = 180.0f * DEG2RAD;
    float pitch = 0.0f * DEG2RAD;

    float sensitivity = 0.003f;

    float friction = 0.7;

    bool ThirdPerson = false;

    float SpeedY = 0.0f;

    while (!WindowShouldClose()) {
        Vector3 movement = {0};

        Vector2 MouseDelta = GetMouseDelta();
        float FrameTime = GetFrameTime();

        yaw -= MouseDelta.x * sensitivity;
        pitch -= MouseDelta.y * sensitivity;

        if (pitch > 89.0f * DEG2RAD) pitch = 89.0f * DEG2RAD;
        if (pitch < -89.0f * DEG2RAD) pitch = -89.0f * DEG2RAD;
        
        Vector3 direction = (Vector3){
            sinf(yaw) * cosf(pitch),
            sinf(pitch),
            cosf(yaw) * cosf(pitch)
        };

        Vector3 forward = (Vector3){
            sinf(yaw),
            0,
            cosf(yaw)
        };

        Vector3 right = (Vector3){
            cosf(yaw),
            0,
            -sinf(yaw)
        };

        direction = Vector3Normalize(direction);

        GetPlayerChunk(&world, &player);
        bool CollidedHorizontally = false;

        UpdatePlayerBoundingBox(&player);


        if (IsKeyDown(KEY_W)) {
            movement = Vector3Add(movement, forward);
        }

        if (IsKeyDown(KEY_S)) {
            movement = Vector3Subtract(movement, forward);
        }

        if (IsKeyDown(KEY_D)) {
            movement = Vector3Subtract(movement, right);
        }

        if (IsKeyDown(KEY_A)) {
            movement = Vector3Add(movement, right);
        }

        if (!IsKeyDown(KEY_W) && !IsKeyDown(KEY_A) && !IsKeyDown(KEY_S) && !IsKeyDown(KEY_D)) {
            player.WalkSpeed -= 2.0f;
        } else {
            player.WalkSpeed += 2.89f;
        }

        if (player.WalkSpeed < 0.0f) player.WalkSpeed = 0.0f;

        if (IsKeyPressed(KEY_F5)) {
            ThirdPerson = !ThirdPerson;
        }

        if (IsKeyDown(KEY_SPACE) && player.IsGrounded) {
            SpeedY += 7.8f;
            player.IsGrounded = false;
        }

        if (IsKeyPressed(KEY_B)) {
            Block LightStone = GenerateBlock(2, (Vector3){0, 1, 0}, &world.Chunks[0]);
            LCTB(CalculateBlockHash((Vector3){0, 1, 0}, world.Chunks[0].Limit), &world.Chunks[0], LightStone);
            UnloadMesh(world.Chunks[0].Mesh);
            world.Chunks[0].Mesh = (Mesh){0};
            GenerateChunkMesh(&world.Chunks[0], &TextureAtlas, &world);
        }

        Block *floorBlock = GetFloorBlock(&world, &player);

        if (floorBlock->IsAir) {
            player.IsGrounded = false;
        }

        if (player.IsGrounded) {
            friction = 0.9f;
        } else {
            friction = 0.96f;
        }

        if (player.WalkSpeed > 5.15f) player.WalkSpeed = 5.15f;

        movement = Vector3Scale(movement, friction);
        player.WalkSpeed = player.WalkSpeed * friction;

        if (!player.IsGrounded) {
            SpeedY -= world.Gravity * FrameTime;
        }

        if (SpeedY < -68.4) {
            SpeedY = -68.4;
        }

        player.Position.x += (movement.x * player.WalkSpeed * FrameTime);
        player.Position.y += SpeedY * FrameTime;
        player.Position.z += (movement.z * player.WalkSpeed) * FrameTime;
        Vector3 EyesPos;

        UpdatePlayerBoundingBox(&player);

        if (player.PlayerChunks.Size > 0) {
            for (unsigned int i = 0; i < player.PlayerChunks.Size; i++) {
                for (unsigned int j = 0; j < player.PlayerChunks.Chunks[i].Size; j++) {
                    Block BlockTarget = player.PlayerChunks.Chunks[i].Blocks[player.PlayerChunks.Chunks[i].Indexes[j]];

                    if (CheckCollisionBoxes(player.PlayerBoundingBox, BlockTarget.BlockBoundingBox)) {
                        BoundingBox Pbox = player.PlayerBoundingBox;
                        BoundingBox Bbox = BlockTarget.BlockBoundingBox;

                        float overlapX = min(Pbox.max.x, Bbox.max.x) - max(Pbox.min.x, Bbox.min.x);
                        float overlapY = min(Pbox.max.y, Bbox.max.y) - max(Pbox.min.y, Bbox.min.y);
                        float overlapZ = min(Pbox.max.z, Bbox.max.z) - max(Pbox.min.z, Bbox.min.z);

                        Vector3 playerCenter = Vector3Scale(Vector3Add(Pbox.min, Pbox.max), 0.5);
                        Vector3 blockCenter = Vector3Scale(Vector3Add(Bbox.min, Bbox.max), 0.5);

                        if (overlapX < overlapY && overlapX < overlapZ) {
                            if (playerCenter.x > blockCenter.x) {
                                player.Position.x += overlapX;
                            } else {
                                player.Position.x -= overlapX;
                            }

                            // player.WalkSpeed = 0.0f;
                        }
                        else if (overlapY < overlapZ) {
                            if (playerCenter.y > blockCenter.y) {
                                player.Position.y += overlapY;
                                SpeedY = 0.0f;
                                player.IsGrounded = true;
                            } else {
                                player.Position.y -= overlapY;
                            }
                        }
                        else {
                            if (playerCenter.z > blockCenter.z) {
                                player.Position.z += overlapZ;
                            } else {
                                player.Position.z -= overlapZ;
                            }
                            
                            // player.WalkSpeed = 0.0f;
                        }

                        UpdatePlayerBoundingBox(&player);
                    }
                }
            }
        }

        UpdatePlayerBoundingBox(&player);


        snprintf(playerInfo, sizeof(playerInfo), "Player name: %s\nPlayer ID: %d\nPlayer position:\nX = %.1f\nY = %.1f\nZ = %.1f\nSpeed Y: %0.2f\nCollided: %d\nPlayer WalkSpeed: %0.2f\nPlayer Chunks: %d, %d, %d\n", player.Name, player.ID, player.Position.x, player.Position.y, player.Position.z, SpeedY, CollidedHorizontally, player.WalkSpeed, player.PlayerChunks.Chunks[0].ChunkID, player.PlayerChunks.Chunks[1].ChunkID, player.PlayerChunks.Chunks[2].ChunkID);
        snprintf(worldInfo, sizeof(worldInfo), "Worlds: 1\nChunks: %d\nBlocks: %d", world.Size, blocos);

        if (!ThirdPerson) {
            EyesPos = Vector3Add(player.Position, (Vector3){0, 0.65, 0});
        } else {
            EyesPos = Vector3Add(player.Position, (Vector3){0, 2, 0});
        }

        if (player.Position.y < -3) {
            player.Position.y = 5;
        }
    
        camera.position = EyesPos;
        camera.target = Vector3Add(camera.position, direction);

        ReallocWorldChunks(&world);

        GenerateNewChunks(&world, &player, &TextureAtlas);

        UpdatePlayerBoundingBox(&player);

        UpdatePlayerOnServer(player, &gameServer);
        
        BeginDrawing();
        ClearBackground((Color){120, 167, 255, 255});

        BeginMode3D(camera);
           
            DrawWorld(&world,&AtlasMaterial);
            DrawPlayers(&gameServer);

            DrawGrid(30, 1);

        EndMode3D();

        DrawText(worldInfo, 25, 25, 24, WHITE);
        DrawText(playerInfo, 25, 120, 24, WHITE);

        if (!floorBlock->IsAir) {
            DrawText(floorBlock->Name, 25, 402, 25, WHITE);
        }

        EndDrawing();
    }


    CloseWindow();

    UnloadShader(lighthing);
    limparMemoria(&world, &gameServer);

    return 0;
}