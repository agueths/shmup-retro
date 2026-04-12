#include "RaycastRenderer.h"
#include <cmath>
#include <algorithm>
#include <iostream>

RaycastRenderer::RaycastRenderer()
    : terrainTexture(nullptr), pixels(nullptr), pitch(0.4)
{}

RaycastRenderer::~RaycastRenderer() {
    if (terrainTexture) SDL_DestroyTexture(terrainTexture);
    delete[] pixels;
}

bool RaycastRenderer::init(SDL_Renderer* renderer) {
    // Cria textura streaming 320x240 — vamos escrever pixel a pixel
    terrainTexture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_ARGB8888,
        SDL_TEXTUREACCESS_STREAMING,
        RES_W, RES_H
    );

    if (!terrainTexture) return false;

    pixels = new Uint32[RES_W * RES_H];
    return true;
}

Uint32 RaycastRenderer::getTileColor(TileType type, float fog, float height) {
    float bright = (1.0f - fog * 0.7f) * (0.6f + height / 60.0f * 0.4f);
    if (bright < 0.2f) bright = 0.2f;
    if (bright > 1.0f) bright = 1.0f;

    Uint8 r, g, b;
    switch (type) {
        case TileType::Water:
            r = (Uint8)(15  * bright);
            g = (Uint8)(70  * bright);
            b = (Uint8)(150 * bright);
            break;
        case TileType::Land:
            // Mais verde em baixo, mais marrom em cima
            r = (Uint8)((30  + height * 1.2f) * bright);
            g = (Uint8)((110 - height * 0.5f) * bright);
            b = (Uint8)(30  * bright);
            break;
        case TileType::Road:
            r = g = b = (Uint8)(85 * bright);
            break;
        default:
            r = g = b = (Uint8)(50 * bright);
    }
    return (0xFF000000) | (r << 16) | (g << 8) | b;
}

void RaycastRenderer::renderTerrain(SDL_Renderer* renderer,
                                     const Camera3D& cam,
                                     const TileMap& tileMap) {
    // Céu com gradiente
    for (int screenY = 0; screenY < RES_H; screenY++) {
        float t = (float)screenY / RES_H;
        Uint8 r = (Uint8)(8  + t * 20);
        Uint8 g = (Uint8)(15 + t * 40);
        Uint8 b = (Uint8)(50 + t * 60);
        Uint32 skyPx = (0xFF000000) | (r << 16) | (g << 8) | b;
        for (int screenX = 0; screenX < RES_W; screenX++)
            pixels[screenY * RES_W + screenX] = skyPx;
    }

    // Linha do horizonte
    int horizon = (int)(RES_H * (0.25f + cam.pitch * 0.35f));

    // Para cada linha abaixo do horizonte
    for (int screenY = horizon + 1; screenY < RES_H; screenY++) {
        // p = distância em pixels do horizonte
        float p = (float)(screenY - horizon);

        // Distância no mundo para esta linha
        // Aumentamos o divisor para ver mais longe
        float rowDist = (cam.height * (float)RES_H) / (p * 2.0f);

        // Fog: começa longe e aumenta gradualmente
        float fogStart = TileMap::TILE_SIZE * 20.0f;
        float fogEnd   = TileMap::TILE_SIZE * 60.0f;
        float fog = (rowDist - fogStart) / (fogEnd - fogStart);
        if (fog < 0.0f) fog = 0.0f;
        if (fog > 1.0f) fog = 1.0f;

        // Direção da câmera (ângulo atual)
        float angle = cam.angle;
        float cosA  = std::cos(angle);
        float sinA  = std::sin(angle);

        // Ponto central desta linha no mundo
        float centerX = cam.x + cosA * rowDist;
        float centerY = cam.y + sinA * rowDist;

        // Passo horizontal perpendicular à direção da câmera
        float perpX = -sinA;
        float perpY =  cosA;

        float halfFov   = std::tan(cam.fov * 0.5f);
        float stepX = perpX * (2.0f * halfFov * rowDist) / (float)RES_W;
        float stepY = perpY * (2.0f * halfFov * rowDist) / (float)RES_W;

        // Ponto da borda esquerda desta linha
        float floorX = centerX - perpX * halfFov * rowDist;
        float floorY = centerY - perpY * halfFov * rowDist;

        for (int screenX = 0; screenX < RES_W; screenX++) {
            TileType tile   = tileMap.getTileAt(floorX, floorY);
            float    height = tileMap.getHeightAt(floorX, floorY);
            pixels[screenY * RES_W + screenX] = getTileColor(tile, fog, height);
            floorX += stepX;
            floorY += stepY;
        }
    }

    SDL_UpdateTexture(terrainTexture, nullptr, pixels, RES_W * sizeof(Uint32));
    SDL_RenderCopy(renderer, terrainTexture, nullptr, nullptr);
}

bool RaycastRenderer::worldToScreen(const Camera3D& cam,
                                     float worldX, float worldY, float altitude,
                                     int& screenX, int& screenY, float& scale) {
    float dx = worldX - cam.x;
    float dy = worldY - cam.y;

    // No nosso sistema: ângulo -PI/2 aponta para Y negativo (norte/cima)
    // Precisamos que objetos com dy negativo (acima da câmera) tenham camZ positivo
    float cosA = std::cos(cam.angle);
    float sinA = std::sin(cam.angle);

    // Profundidade = projeção na direção que a câmera aponta
    float camZ =  dx * cosA + dy * sinA;
    // Lateral = projeção perpendicular
    float camX = -dx * sinA + dy * cosA;

    if (camZ < 1.0f) return false;

    float invZ = 1.0f / camZ;
    float halfFovTan = std::tan(cam.fov * 0.5f);

    screenX = (int)(RES_W * 0.5f + (camX * invZ / halfFovTan) * RES_W * 0.5f);

    int horizon = (int)(RES_H * (0.3f + cam.pitch * 0.3f));
    float projY = (cam.height - altitude) * invZ;
    screenY = (int)(horizon + projY * RES_H * 0.35f);

    scale = cam.height * invZ * 0.3f;
    if (scale < 0.05f) scale = 0.05f;
    if (scale > 6.0f)  scale = 6.0f;

    // Debug
    static int dbg = 0;
    if (++dbg > 120) {
        dbg = 0;
        std::cout << "[W2S] camX=" << camX << " camZ=" << camZ
                  << " sx=" << screenX << " sy=" << screenY
                  << " scale=" << scale << "\n";
    }

    return screenX > -64 && screenX < RES_W + 64 &&
           screenY > -64 && screenY < RES_H + 64;
}