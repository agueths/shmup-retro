#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "Projectile.h"

enum class EnemyType {
    Tank,       // terrestre, altitude 0
    Helicopter  // aéreo, altitude fixa
};

struct Enemy {
    float x, y;
    int width, height;
    int health;
    bool active;
    float shootTimer;
    float shootInterval;
    float hitCooldown;
    float patrolDir;
    float altitude;      // altitude acima do chão
    EnemyType type;
    std::string spritePath;
    std::string bulletPath;

    Enemy(float x, float y, EnemyType type,
          const std::string& spritePath,
          const std::string& bulletPath);

    void update(float dt, float playerX, float playerY,
                float cameraY, std::vector<Projectile>& projectiles);
    void render(SDL_Renderer* renderer, float cameraY);
    SDL_Rect getScreenRect(float cameraY) const;
    SDL_Rect getWorldRect() const;
};