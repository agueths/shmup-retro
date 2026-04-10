#pragma once
#include <SDL2/SDL.h>
#include <string>

class HUD {
public:public:
    HUD(const std::string& assetsPath);
    void render(SDL_Renderer* renderer, int lives, int score);
    void renderNumber(SDL_Renderer* renderer, int number, int x, int y);  // movido para public

private:
    std::string assetsPath;
};