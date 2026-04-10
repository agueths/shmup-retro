#pragma once
#include <SDL2/SDL.h>
#include <string>

struct Player {
    float x      = 0.0f;
    float y      = 0.0f;
    float speed  = 200.0f;
    int width    = 32;
    int height   = 32;
    float hitCooldown = 0.0f;  // piscar ao tomar dano
    std::string spritePath;

    Player(float startX, float startY, const std::string& spritePath);
    void update(float dt, const bool* keys, float cameraY);
    void render(SDL_Renderer* renderer, float cameraY);
};