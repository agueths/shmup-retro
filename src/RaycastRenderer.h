#pragma once
#include <SDL2/SDL.h>
#include "TileMap.h"

// Parâmetros da câmera
struct Camera3D {
    float x, y;          // posição no mundo (centro da câmera)
    float pitch;         // inclinação vertical (0.0 = top-down, 1.0 = horizonte)
    float height;        // altura da câmera acima do chão
    float fov;           // campo de visão horizontal em radianos
    float angle;         // direção que a câmera aponta (radianos) — 0 = norte
};

class RaycastRenderer {
public:
    static const int RES_W = 320;
    static const int RES_H = 240;

    RaycastRenderer();
    ~RaycastRenderer();

    // Inicializa texturas e buffer
    bool init(SDL_Renderer* renderer);

    // Renderiza o terreno via raycasting
    void renderTerrain(SDL_Renderer* renderer,
                    const Camera3D& cam,
                    const TileMap& tileMap);

    // Converte posição de mundo para tela (para sprites)
    bool worldToScreen(const Camera3D& cam,
                       float worldX, float worldY, float altitude,
                       int& screenX, int& screenY, float& scale);

private:
    SDL_Texture* terrainTexture;  // buffer de pixels 320x240
    Uint32* pixels;               // buffer de pixels na RAM
    int pitch;                    // stride da textura em bytes

    // Cores dos tiles (pré-computadas)
    Uint32 colorWater;
    Uint32 colorLand;
    Uint32 colorRoad;

    // Converte RGB para formato SDL
    Uint32 makeColor(SDL_Texture* tex, Uint8 r, Uint8 g, Uint8 b);

    // Retorna cor do tile com variação de brilho por distância
    Uint32 getTileColor(TileType type, float fog, float height = 0.0f);
};