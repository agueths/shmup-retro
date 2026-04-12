#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "Enemy.h"
#include "TileMap.h"

class HUD {
public:
    HUD(const std::string& assetsPath);

    // hp = vida atual, maxHp = vida máxima
    void render(SDL_Renderer* renderer, int hp, int maxHp, int score);
    void renderMinimap(SDL_Renderer* renderer,
                       float playerX, float playerY,
                       float playerAngle,
                       float cameraY,
                       const std::vector<Enemy>& enemies);
    void renderNumber(SDL_Renderer* renderer, int number, int x, int y);

private:
    std::string assetsPath;
};