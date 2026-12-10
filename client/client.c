#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <raylib.h>
#include <raymath.h>
#include "../sharedLibs/World/world.h"
#include "../sharedLibs/Memoria/memoria.h"
#include "../sharedLibs/Network/network.h"
#include <enet/enet.h>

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
    Vector3 lightDir = (Vector3){0, 1, 0};

    AtlasMaterial.shader = lighthing;

    int lightDirLoc = GetShaderLocation(lighthing, "lightDir");
    SetShaderValue(lighthing, lightDirLoc, &lightDir, SHADER_UNIFORM_VEC3);



    const World world = GenerateWorld(&TextureAtlas, &lightDir);

    int blocos = 0;

    for (unsigned int i = 0; i < world.Size; i++) blocos += world.Chunks[i].Size;
    char worldInfo[50];
    char playerInfo[150];

    snprintf(worldInfo, sizeof(worldInfo), "Worlds: 1\nChunks: %d\nBlocks: %d", world.Size, blocos);

    DisableCursor();

    if (gameServer.Port == 0) {
        if (GenerateGameServer(3008, "127.0.0.1", &gameServer) != 1) {
            return 1;
        }
    }

    if (player.ID == 0) {
        if (GeneratePlayer(name, &player) != 1) {
            return 1;
        }
    }

    if (AddPlayerOnServer(player, &gameServer) != 1) {
        return 1;
    }

    float yaw = 180.0f * DEG2RAD;
    float pitch = 0.0f * DEG2RAD;

    float sensitivity = 0.003f;

    Vector3 movement = {0};

    float friction = 0.7;

    bool ThirdPerson = false;

    while (!WindowShouldClose()) {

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

        if (IsKeyPressed(KEY_F5)) {
            ThirdPerson = !ThirdPerson;
        }

        movement = Vector3Scale(movement, friction);

        player.Position = Vector3Add(player.Position, Vector3Scale(movement, player.WalkSpeed * FrameTime));

        Vector3 EyesPos;

        if (!ThirdPerson) {
            EyesPos = Vector3Add(player.Position, (Vector3){0, 0.65, 0});
        } else {
            EyesPos = Vector3Add(player.Position, (Vector3){0, 2, 0});
        }
    
        camera.position = EyesPos;
        camera.target = Vector3Add(camera.position, direction);

        UpdatePlayerOnServer(player, &gameServer);
        
        BeginDrawing();
        ClearBackground((Color){120, 167, 255, 255});

        BeginMode3D(camera);
           
            DrawWorld(&world,&AtlasMaterial);
            DrawPlayers(&gameServer);

            DrawGrid(30, 1);

        EndMode3D();

        snprintf(playerInfo, sizeof(playerInfo), "Loaded Player with SUCESS!\nPlayer name: %s\nPlayer ID: %d\nPlayer position:\nX = %.1f\nY = %.1f\nZ = %.1f\n", player.Name, player.ID, player.Position.x, player.Position.y, player.Position.z);

        DrawText(worldInfo, 25, 25, 24, WHITE);
        DrawText(playerInfo, 25, 120, 24, WHITE);

        Block *floorBlock = GetFloorBlock(&world, &player);

        if (!floorBlock->IsAir) {
            DrawText(floorBlock->Name, 25, 320, 25, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();

    UnloadShader(lighthing);
    limparMemoria(&world);

    return 0;
}