#ifndef MEMORIA_H
#define MEMORIA_H

#define ACTUAL_TEXTURES 2

#include <raylib.h>
#include "../Network/network.h"

typedef struct World World;

typedef struct {
    Model Models[ACTUAL_TEXTURES];
    Rectangle AtlasUVs[ACTUAL_TEXTURES];
    Texture2D TextureAtlas;
} AtlasInfo;

void limparMemoria(const World *world, GameServer *gameServer);

AtlasInfo LoadResources();

#endif