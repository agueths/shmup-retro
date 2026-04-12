#pragma once
#include <SDL2/SDL.h>
#include <string>

struct Player {
    float x, y;
    float speed       = 150.0f;
    float turnSpeed   = 2.0f;    // radianos por segundos
    int   width       = 32;
    int   height      = 32;
    float hitCooldown = 0.0f;
    float angle       = -1.5708f; // -PI/2 = aponta para cima (norte)
    
    // Altitude
    float altitude       = 40.0f;  // altitude atual
    float targetAltitude = 40.0f;  // altitude alvo (segue o terreno)
    float altSmoothSpeed = 60.0f;  // velocidade de interpolação
    
    std::string spritePath;
    
    Player(float startX, float startY, const std::string& spritePath);

    // terrainAlt = altitude do terreno na posição atual
    void update(float dt, const bool* keys, float cameraY, float terrainAlt);
    void render(SDL_Renderer* renderer, float cameraY);
    SDL_Rect getGroundRect() const;
};