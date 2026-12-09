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
    camera.target = (Vector3){0, 0, 1};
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

    for (int i = 0; i < world.Size; i++) blocos += world.Chunks[i].Size;
    char worldInfo[50];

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

    while (!WindowShouldClose()) {
        

        BeginDrawing();
        ClearBackground((Color){120, 167, 255, 255});

        BeginMode3D(camera);
            UpdateCamera(&camera, CAMERA_FREE);
    
            DrawWorld(&world,&AtlasMaterial);

            DrawGrid(30, 1);

        EndMode3D();

        DrawText(worldInfo, 50 / 2, 50 / 2, 24, WHITE);

        EndDrawing();
    }

    CloseWindow();

    UnloadShader(lighthing);
    limparMemoria(&world);

    return 0;
}