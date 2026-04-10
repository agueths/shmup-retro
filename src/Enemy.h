#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "Projectile.h"

struct Enemy {
    float x, y;
    int renderWidth, renderHeight;
    int width, height;
    int health;
    bool active;
    float shootTimer;
    float shootInterval;
    float hitCooldown;
    float patrolDir;       // +1 = direita, -1 = esquerda
    std::string spritePath;
    std::string bulletPath;

    Enemy(float x, float y,
          const std::string& spritePath,
          const std::string& bulletPath);

    void update(float dt, float playerX, float playerY,
            float cameraY, std::vector<Projectile>& projectiles);
    void render(SDL_Renderer* renderer, float cameraY);
    SDL_Rect getScreenRect(float cameraY) const;
    SDL_Rect getWorldRect() const;
};