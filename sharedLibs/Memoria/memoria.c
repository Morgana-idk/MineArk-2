#include "memoria.h"
#include <raylib.h>
#include <stdlib.h>
#include "../World/world.h"
#include "../Network/network.h"


#define ACTUAL_TEXTURES 2

bool AtlasCarregado = false;

void limparMemoria(const World *world, GameServer *gameServer) {
    for (unsigned int i = 0; i < world->Size; i++) {
        Chunk *chunk = &world->Chunks[world->Indexes[i]];
        
        free(chunk->Blocks);
        free(chunk->Mesh.vertices);
        free(chunk->Mesh.texcoords);
        free(chunk->Mesh.normals);
        free(chunk->Mesh.colors);
        free(chunk->Mesh.indices);
        free(chunk->Indexes);
    }

    free(world->Chunks);
    free(world->Indexes);

    for (unsigned int i = 0; i < gameServer->Size; i++) {
        Player *player = &gameServer->Players[i];

        free(player->PlayerChunks.Chunks);
    }

    free(gameServer->Players);
}
AtlasInfo LoadResources() {
    if (AtlasCarregado) return (AtlasInfo){0};

    AtlasInfo Atlas = (AtlasInfo){0};

    Image atlasImagem = GenImageColor(256, 256, BLACK);

    int posX = 0, posY = 0, tile = 16;

    char *texturesLoc[ACTUAL_TEXTURES] = {
        "../Assets/Textures/Blocks/Grass/grass.png",
        "../Assets/Textures/Blocks/Dirt/dirt.png"
    };

    for (int i = 0; i < ACTUAL_TEXTURES; i++) {
        Image img = LoadImage(texturesLoc[i]);

        if (img.data == NULL) {
            img = GenImageColor(1, 1, WHITE);
        }

        if (img.width > 16 || img.height > 16) {
            ImageResize(&img, 16, 16);
        }

        posX = (i % (256 / tile)) * tile;
        posY = (i / (256 / tile)) * tile;

        ImageDrawImage(&atlasImagem, img, posX, posY, WHITE);

        Atlas.AtlasUVs[i] = (Rectangle){posX, posY, 16, 16};

        Model textureModel = LoadModelFromMesh(GenMeshCube(1, 1, 1));
        textureModel.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = LoadTextureFromImage(img);

        Atlas.Models[i] = textureModel;

        UnloadImage(img);
    }

    Atlas.TextureAtlas = LoadTextureFromImage(atlasImagem);

    UnloadImage(atlasImagem);

    AtlasCarregado = true;

    return Atlas;
}
