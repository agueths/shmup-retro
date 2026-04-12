#include "HUD.h"
#include "ResourceManager.h"
#include <string>
#include <cmath>

HUD::HUD(const std::string& path) : assetsPath(path) {}

void HUD::renderNumber(SDL_Renderer* renderer, int number, int x, int y) {
    std::string digits = std::to_string(number);
    int curX = x;
    for (char c : digits) {
        int d = c - '0';
        std::string path = assetsPath + "digit_" + std::to_string(d) + ".png";
        SDL_Texture* tex = ResourceManager::getTexture(renderer, path);
        SDL_Rect dst = { curX, y, 12, 16 };
        if (tex) SDL_RenderCopy(renderer, tex, nullptr, &dst);
        else {
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_RenderFillRect(renderer, &dst);
        }
        curX += 13;
    }
}

void HUD::render(SDL_Renderer* renderer, int hp, int maxHp, int score) {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    // --- Barra de vida vertical — canto superior direito ---
    int barX = 320 - 14;
    int barY = 4;
    int barW = 10;
    int barH = 60;

    // Fundo
    SDL_SetRenderDrawColor(renderer, 30, 30, 30, 200);
    SDL_Rect bgBar = { barX, barY, barW, barH };
    SDL_RenderFillRect(renderer, &bgBar);

    // Vida atual — cresce de baixo para cima
    float ratio = (float)hp / (float)maxHp;
    if (ratio < 0) ratio = 0;
    if (ratio > 1) ratio = 1;
    int filledH = (int)(barH * ratio);

    Uint8 r = (Uint8)(255 * (1.0f - ratio));
    Uint8 g = (Uint8)(200 * ratio);
    SDL_SetRenderDrawColor(renderer, r, g, 0, 220);
    SDL_Rect hpFill = { barX, barY + barH - filledH, barW, filledH };
    SDL_RenderFillRect(renderer, &hpFill);

    // Borda
    SDL_SetRenderDrawColor(renderer, 160, 160, 160, 255);
    SDL_RenderDrawRect(renderer, &bgBar);

    // Marcações a cada 25%
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
    for (int i = 1; i < 4; i++) {
        int markY = barY + (barH * i / 4);
        SDL_RenderDrawLine(renderer, barX, markY, barX + barW, markY);
    }

    // Score — canto inferior direito
    std::string scoreStr = std::to_string(score);
    int scoreX = 320 - 4 - (int)scoreStr.size() * 13;
    renderNumber(renderer, score, scoreX, 240 - 20);
}

void HUD::renderMinimap(SDL_Renderer* renderer,
                        float playerX, float playerY,
                        float playerAngle,
                        float cameraY,
                        const std::vector<Enemy>& enemies) {
    // Minimapa — canto superior esquerdo
    const int mmX = 4;
    const int mmY = 4;
    const int mmW = 56;
    const int mmH = 56;

    float mapW = TileMap::MAP_COLS * TileMap::TILE_SIZE;
    float mapH = TileMap::MAP_ROWS * TileMap::TILE_SIZE;

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 180);
    SDL_Rect bg = { mmX, mmY, mmW, mmH };
    SDL_RenderFillRect(renderer, &bg);
    SDL_SetRenderDrawColor(renderer, 80, 80, 80, 255);
    SDL_RenderDrawRect(renderer, &bg);

    auto toMM = [&](float wx, float wy, int& mx, int& my) {
        mx = mmX + (int)(wx / mapW * mmW);
        my = mmY + (int)(wy / mapH * mmH);
    };

    // Inimigos
    for (auto& enemy : enemies) {
        if (!enemy.active) continue;
        int ex, ey;
        toMM(enemy.x, enemy.y, ex, ey);
        SDL_SetRenderDrawColor(renderer, 255, 60, 60, 255);
        SDL_Rect dot = { ex - 1, ey - 1, 3, 3 };
        SDL_RenderFillRect(renderer, &dot);
    }

    // Player — triângulo
    int px, py;
    toMM(playerX, playerY, px, py);

    float tipX = px + std::cos(playerAngle) * 5;
    float tipY = py + std::sin(playerAngle) * 5;
    float lx   = px + std::cos(playerAngle + 2.4f) * 3;
    float ly   = py + std::sin(playerAngle + 2.4f) * 3;
    float rx   = px + std::cos(playerAngle - 2.4f) * 3;
    float ry   = py + std::sin(playerAngle - 2.4f) * 3;

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderDrawLine(renderer, (int)tipX, (int)tipY, (int)lx,   (int)ly);
    SDL_RenderDrawLine(renderer, (int)tipX, (int)tipY, (int)rx,   (int)ry);
    SDL_RenderDrawLine(renderer, (int)lx,   (int)ly,   (int)rx,   (int)ry);
}