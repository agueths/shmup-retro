#include "HUD.h"
#include "ResourceManager.h"
#include <string>

HUD::HUD(const std::string& path) : assetsPath(path) {}

void HUD::renderNumber(SDL_Renderer* renderer, int number, int x, int y) {
    std::string digits = std::to_string(number);
    int digitW = 12;
    int digitH = 16;
    int curX   = x;

    for (char c : digits) {
        int d = c - '0';
        std::string path = assetsPath + "digit_" + std::to_string(d) + ".png";
        SDL_Texture* tex = ResourceManager::getTexture(renderer, path);
        SDL_Rect dst = { curX, y, digitW, digitH };
        if (tex) {
            SDL_RenderCopy(renderer, tex, nullptr, &dst);
        } else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillRect(renderer, &dst);
        }
        curX += digitW + 1;
    }
}

void HUD::render(SDL_Renderer* renderer, int lives, int score) {
    int heartW   = 16;
    int heartH   = 16;
    int heartPad = 4;
    int maxLives = 3;

    for (int i = 0; i < maxLives; i++) {
        std::string path = (i < lives)
            ? assetsPath + "heart_full.png"
            : assetsPath + "heart_empty.png";

        SDL_Texture* tex = ResourceManager::getTexture(renderer, path);
        SDL_Rect dst = { 8 + i * (heartW + heartPad), 8, heartW, heartH };

        if (tex) {
            SDL_RenderCopy(renderer, tex, nullptr, &dst);
        } else {
            if (i < lives)
                SDL_SetRenderDrawColor(renderer, 255, 50, 50, 255);
            else
                SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
            SDL_RenderFillRect(renderer, &dst);
        }
    }

    SDL_Texture* label = ResourceManager::getTexture(
        renderer, assetsPath + "score_label.png");
    if (label) {
        SDL_Rect dst = { 640 - 60 - 8 - (6 * 13), 8, 60, 16 };
        SDL_RenderCopy(renderer, label, nullptr, &dst);
    }

    int scoreX = 640 - 8 - ((int)std::to_string(score).size() * 13);
    renderNumber(renderer, score, scoreX, 8);
}
