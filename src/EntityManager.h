#pragma once
#include <SDL2/SDL.h>
#include <vector>
#include <string>
#include "Projectile.h"
#include "Enemy.h"
#include "Player.h"

class EntityManager {
public:
    EntityManager(const std::string& assetsPath);

    void spawnEnemies(float cameraY);
    void update(float dt, float cameraY, Player& player,
                std::vector<Projectile>& playerBullets);
    void render(SDL_Renderer* renderer, float cameraY);

    std::vector<Enemy>      enemies;
    std::vector<Projectile> enemyBullets;  // movido para public

    int collectScore();  // retorna pontos acumulados e zera o contador

private:
    std::string assetsPath;
    float lastSpawnY;
    bool checkCollision(const SDL_Rect& a, const SDL_Rect& b);
    int pendingScore = 0;  // pontos a entregar ao Game
};