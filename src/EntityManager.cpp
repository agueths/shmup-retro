#include "EntityManager.h"
#include <cstdlib>
#include <algorithm>
#include "TileMap.h"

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
    if (!enemies.empty()) return;

    struct SpawnZone { float x, y, radius; int count; EnemyType type; };

    std::vector<SpawnZone> zones = {
        { 320,  400, 100, 3, EnemyType::Tank },
        { 160,  600, 80,  2, EnemyType::Tank },
        { 480,  600, 80,  2, EnemyType::Tank },
        { 320,  800, 120, 4, EnemyType::Tank },
        { 200,  900, 60,  2, EnemyType::Helicopter },
        { 440,  900, 60,  2, EnemyType::Helicopter },
        { 320, 1100, 140, 4, EnemyType::Tank },
        { 320, 1300, 100, 3, EnemyType::Helicopter },
        { 160, 1400, 80,  2, EnemyType::Tank },
        { 480, 1400, 80,  2, EnemyType::Tank },
    };

    for (auto& zone : zones) {
        for (int i = 0; i < zone.count; i++) {
            float angle = ((float)(rand() % 628)) / 100.0f;
            float dist  = (float)(rand() % (int)zone.radius);
            float ex    = zone.x + std::cos(angle) * dist;
            float ey    = zone.y + std::sin(angle) * dist;

            // Garante que não cai na água (bordas)
            if (ex < 96)  ex = 96;
            if (ex > 512) ex = 512;

            std::string spritePath = (zone.type == EnemyType::Helicopter)
                ? assetsPath + "enemy_heli.png"
                : assetsPath + "enemy_tank.png";

            enemies.emplace_back(ex, ey, zone.type, spritePath,
                                 assetsPath + "bullet_enemy.png");
        }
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
    for (auto& bullet : playerBullets) {
        if (!bullet.active) continue;

        SDL_Rect bRect = {
    (int)bullet.x - bullet.width/2,
    (int)bullet.y - bullet.height/2,
    bullet.width, bullet.height
};

        for (auto& enemy : enemies) {
            if (!enemy.active || enemy.hitCooldown > 0.0f) continue;

            // Bala do player voa na altitude do player (~60px)
            // Só acerta inimigos na mesma faixa de altitude (±40px)
            float playerAlt  = 60.0f;  // altitude média do player
            float altDiff    = std::abs(playerAlt - enemy.altitude);
            if (altDiff > 40.0f) continue;  // altitudes incompatíveis

            SDL_Rect eRect = enemy.getScreenRect(cameraY);
            if (checkCollision(bRect, eRect)) {
                bullet.active = false;
                enemy.health--;
                enemy.hitCooldown = 0.5f;
                if (enemy.health <= 0) {
                    enemy.active = false;
                    pendingScore += (enemy.type == EnemyType::Helicopter)
                        ? 20 : 10;  // helicóptero vale mais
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

        SDL_Rect bRect = {
    (int)bullet.x - bullet.width/2,
    (int)bullet.y - bullet.height/2,
    bullet.width, bullet.height
};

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