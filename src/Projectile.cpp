#include "Projectile.h"
#include "ResourceManager.h"

Projectile::Projectile(float px, float py, float vx, float vy,
                       ProjectileOwner own, const std::string& path)
    : x(px), y(py), velX(vx), velY(vy),
      width(6), height(12),
      active(true), owner(own), spritePath(path)
{}

void Projectile::update(float dt) {
    x += velX * dt;
    y += velY * dt;

    if (y < -20 || y > 500 || x < -20 || x > 660) {
        active = false;
    }
}

void Projectile::render(SDL_Renderer* renderer) {
    if (!active) return;

    SDL_Rect dst = { (int)x, (int)y, width, height };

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