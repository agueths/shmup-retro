#pragma once
#include <SDL2/SDL.h>
#include <string>

enum class ProjectileOwner { Player, Enemy };

struct Projectile {
    float x, y;
    float velX, velY;
    float altitude;   // altitude atual do projétil
    float velZ;       // velocidade vertical (sobe/desce)
    int width, height;
    bool active;
    ProjectileOwner owner;
    std::string spritePath;

    Projectile(float x, float y, float velX, float velY,
               float startAlt, float endAlt, float travelTime,
               ProjectileOwner owner, const std::string& spritePath);

    void update(float dt);
    void render(SDL_Renderer* renderer);
};