#pragma once
#include <SDL2/SDL.h>
#include <string>

enum class ProjectileOwner { Player, Enemy };

struct Projectile {
    float x, y;        // sempre em coordenadas de TELA
    float velX, velY;
    int width, height;
    bool active;
    ProjectileOwner owner;
    std::string spritePath;

    Projectile(float x, float y, float velX, float velY,
               ProjectileOwner owner, const std::string& spritePath);

    void update(float dt);   // sem cameraY — já é coordenada de tela
    void render(SDL_Renderer* renderer);  // sem cameraY
};