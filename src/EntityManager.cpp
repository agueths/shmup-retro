#include "EntityManager.h"
#include <cstdlib>
#include <algorithm>

EntityManager::EntityManager(const std::string& path)
    : assetsPath(path), lastSpawnY(-300.0f)
{}

bool EntityManager::checkCollision(const SDL_Rect& a, const SDL_Rect& b) {
    return a.x < b.x + b.w &&
           a.x + a.w > b.x &&
           a.y < b.y + b.h &&
           a.y + a.h > b.y;
}

void EntityManager::spawnEnemies(float cameraY) {
    if (cameraY - lastSpawnY < 300.0f) return;
    lastSpawnY = cameraY;

    int count = 2 + rand() % 3;

    for (int i = 0; i < count; i++) {
        float ex = 96.0f + (rand() % 448);
        // Spawna na metade superior da tela visível
        float ey = cameraY + 20.0f + (rand() % 100);

        enemies.emplace_back(
            ex, ey,
            assetsPath + "enemy_tank.png",
            assetsPath + "bullet_enemy.png"
        );
    }
}

void EntityManager::update(float dt, float cameraY, Player& player,
                            std::vector<Projectile>& playerBullets) {

    // --- 1) Inimigos atiram em coordenadas de tela ---
    for (auto& enemy : enemies) {
        if (!enemy.active) continue;
        enemy.update(dt, player.x, player.y, cameraY, enemyBullets);
    }

    // --- 2) Atualiza balas (coordenadas de tela, sem cameraY) ---
    for (auto& bullet : playerBullets) {
        if (bullet.active) bullet.update(dt);
    }

    for (auto& bullet : enemyBullets) {
        if (bullet.active) bullet.update(dt);
    }

    // --- 3) Colisão: bala do player × inimigo ---
    // Bala está em tela, inimigo está em mundo — converte inimigo para tela
    for (auto& bullet : playerBullets) {
        if (!bullet.active) continue;

        SDL_Rect bRect = { (int)bullet.x, (int)bullet.y,
                           bullet.width, bullet.height };

        for (auto& enemy : enemies) {
            if (!enemy.active || enemy.hitCooldown > 0.0f) continue;

            SDL_Rect eRect = enemy.getScreenRect(cameraY);

            if (checkCollision(bRect, eRect)) {
                bullet.active = false;
                enemy.health--;
                enemy.hitCooldown = 0.5f;
                if (enemy.health <= 0) {
                    enemy.active = false;
                    pendingScore += 10;  // +10 por kill
                }
                break;
            }
        }
    }

    // --- 4) Colisão: bala inimiga × player ---
    // Ambos em coordenadas de tela agora
    float playerScreenY = player.y - cameraY;
    SDL_Rect playerRect = {
        (int)player.x, (int)playerScreenY,
        player.width, player.height
    };

    for (auto& bullet : enemyBullets) {
        if (!bullet.active) continue;

        SDL_Rect bRect = { (int)bullet.x, (int)bullet.y,
                           bullet.width, bullet.height };

        float dx = bullet.x - player.x;
        float dy = bullet.y - playerScreenY;

        if (checkCollision(bRect, playerRect)) {
            bullet.active = false;
            player.hitCooldown = 0.5f;
        }
    }   

    // --- 5) Remove inativos ---
    enemies.erase(
        std::remove_if(enemies.begin(), enemies.end(),
            [](const Enemy& e){ return !e.active; }),
        enemies.end()
    );
    playerBullets.erase(
        std::remove_if(playerBullets.begin(), playerBullets.end(),
            [](const Projectile& p){ return !p.active; }),
        playerBullets.end()
    );
    enemyBullets.erase(
        std::remove_if(enemyBullets.begin(), enemyBullets.end(),
            [](const Projectile& p){ return !p.active; }),
        enemyBullets.end()
    );
}

void EntityManager::render(SDL_Renderer* renderer, float cameraY) {
    // Desenha balas inimigas
    for (auto& bullet : enemyBullets) {
        bullet.render(renderer);
    }
    // Desenha inimigos
    for (auto& enemy : enemies) {
        enemy.render(renderer, cameraY);
    }
}

int EntityManager::collectScore() {
    int s = pendingScore;
    pendingScore = 0;
    return s;
}