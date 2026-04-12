#include "Projectile.h"
#include "IsoProjection.h"
#include "ResourceManager.h"
#include "TileMap.h"

Projectile::Projectile(float px, float py, float vx, float vy,
                       float startAlt, float endAlt, float travelTime,
                       ProjectileOwner own, const std::string& path)
    : x(px), y(py), velX(vx), velY(vy),
      altitude(startAlt),
      velZ((endAlt - startAlt) / travelTime),  // interpola altitude
      width(6), height(6),
      active(true), owner(own), spritePath(path)
{}

void Projectile::update(float dt) {
    x += velX * dt;
    y += velY * dt;
    altitude += velZ * dt;
    if (altitude < 0.0f) altitude = 0.0f;

    // Desativa quando sai dos limites do mapa
    float mapW = TileMap::MAP_COLS * TileMap::TILE_SIZE;
    float mapH = TileMap::MAP_ROWS * TileMap::TILE_SIZE;
    if (x < 0 || x > mapW || y < 0 || y > mapH)
        active = false;
}

void Projectile::render(SDL_Renderer* renderer) {
    if (!active) return;

    // Aplica projeção isométrica na posição Y
    float renderY = isoScreenY(y, altitude);

    // Tamanho varia com altitude (perspectiva)
    float scale = 0.7f + (altitude / 80.0f) * 0.6f;
    int w = (int)(width  * scale);
    int h = (int)(height * scale);

    SDL_Rect dst = { (int)x - w/2, (int)renderY - h/2, w, h };

    SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);
    if (tex) {
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    } else {
        if (owner == ProjectileOwner::Player)
            SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        else
            SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
        SDL_RenderFillRect(renderer, &dst);
    }
}