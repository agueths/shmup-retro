#include "Enemy.h"
#include "IsoProjection.h"
#include "ResourceManager.h"
#include <cmath>

Enemy::Enemy(float px, float py, EnemyType t,
             const std::string& sPath, const std::string& bPath)
    : x(px), y(py), width(32), height(32),
      health(3), active(true),
      shootInterval(4.0f + (rand() % 3)),  // 4 a 6 segundos entre tiros
      shootTimer(((float)(rand() % 100)) / 100.0f * shootInterval),
      hitCooldown(0.0f),
      patrolDir(1.0f),
      type(t),
      spritePath(sPath), bulletPath(bPath)
{
    switch (type) {
        case EnemyType::Tank:       altitude = 0.0f;  health = 3; break;
        case EnemyType::Helicopter: altitude = 80.0f; health = 5; break;
    }
}

void Enemy::update(float dt, float playerX, float playerY,
                   float cameraY, std::vector<Projectile>& projectiles) {
    if (!active) return;

    if (hitCooldown > 0.0f) {
        hitCooldown -= dt;
        if (hitCooldown < 0.0f) hitCooldown = 0.0f;
    }

    // Patrulha horizontal
    float patrolSpeed = (type == EnemyType::Helicopter) ? 120.0f : 80.0f;
    x += patrolDir * patrolSpeed * dt;
    if (x < 96.0f)  { x = 96.0f;  patrolDir =  1.0f; }
    if (x > 512.0f) { x = 512.0f; patrolDir = -1.0f; }

    // Tiro
    shootTimer += dt;
    if (shootTimer >= shootInterval) {
        shootTimer = 0.0f;

        float ex_screen = x;
        float ey_screen = y - cameraY - altitude * ISO_FACTOR;
        float px_screen = playerX;
        float py_screen = playerY - cameraY - 60.0f * ISO_FACTOR;

        float dx = px_screen - ex_screen;
        float dy = py_screen - ey_screen;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 0.0f) {
            float speed      = 300.0f;
            float travelTime = dist / speed;
            if (travelTime < 0.1f) travelTime = 0.1f;

            projectiles.emplace_back(
                ex_screen + width  / 2.0f - 3,
                ey_screen + height / 2.0f - 6,
                (dx / dist) * speed,
                (dy / dist) * speed,
                altitude,   // altitude de origem
                60.0f,      // altitude alvo (player)
                travelTime,
                ProjectileOwner::Enemy,
                bulletPath
            );
        }
    }
}

void Enemy::render(SDL_Renderer* renderer, float cameraY) {
    if (!active) return;

    float screenX = x;
    float groundY = y - cameraY;
    float spriteY = isoScreenY(groundY, altitude);

    // Sombra (só para entidades com altitude)
    if (altitude > 5.0f) {
        float altRatio    = altitude / 100.0f;
        Uint8 shadowAlpha = (Uint8)(150 - altRatio * 120);
        int shadowW = (int)(width  * (1.0f - altRatio * 0.3f));
        int shadowH = (int)(height * 0.2f);

        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, shadowAlpha);
        SDL_Rect shadowRect = {
            (int)(screenX + (width - shadowW) / 2),
            (int)(groundY + height * 0.7f),
            shadowW, shadowH
        };
        SDL_RenderFillRect(renderer, &shadowRect);
    }

    // Sprite
    SDL_Rect dst = { (int)screenX, (int)spriteY, width, height };
    SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);

    if (tex) {
        if (hitCooldown > 0.0f) {
            Uint32 ticks = SDL_GetTicks();
            SDL_SetTextureAlphaMod(tex, (ticks / 80) % 2 == 0 ? 255 : 0);
        } else {
            SDL_SetTextureAlphaMod(tex, 255);
        }
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    } else {
        SDL_SetRenderDrawColor(renderer,
            type == EnemyType::Helicopter ? 100 : 200, 50, 50, 255);
        SDL_RenderFillRect(renderer, &dst);
    }

    // Barra de vida acima do sprite
    int barY = (int)spriteY - 8;
    int maxHp = (type == EnemyType::Helicopter) ? 5 : 3;
    SDL_SetRenderDrawColor(renderer, 150, 0, 0, 255);
    SDL_Rect bgBar = { (int)screenX, barY, width, 4 };
    SDL_RenderFillRect(renderer, &bgBar);
    SDL_SetRenderDrawColor(renderer, 0, 220, 0, 255);
    SDL_Rect hpBar = { (int)screenX, barY, (width * health) / maxHp, 4 };
    SDL_RenderFillRect(renderer, &hpBar);
}

SDL_Rect Enemy::getScreenRect(float cameraY) const {
    return { (int)x, (int)(y - cameraY - altitude * ISO_FACTOR),
             width, height };
}

SDL_Rect Enemy::getWorldRect() const {
    return { (int)x, (int)y, width, height };
}
