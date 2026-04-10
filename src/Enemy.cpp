#include "Enemy.h"
#include "ResourceManager.h"
#include <cmath>

Enemy::Enemy(float px, float py,
             const std::string& sPath, const std::string& bPath)
    : x(px), y(py),
    renderWidth(32), renderHeight(45), width(32), height(32),
      health(3), active(true),
      shootTimer(0.0f), shootInterval(2.0f),
      hitCooldown(0.0f),
      patrolDir(1.0f),      // começa indo para a direita
      spritePath(sPath), bulletPath(bPath)
{}

// No update, adicione cameraY como parâmetro
void Enemy::update(float dt, float playerX, float playerY,
                   float cameraY, std::vector<Projectile>& projectiles) {
    if (!active) return;

    if (hitCooldown > 0.0f) {
        hitCooldown -= dt;
        if (hitCooldown < 0.0f) hitCooldown = 0.0f;
    }

    // Patrulha horizontal
    float patrolSpeed = 80.0f;
    x += patrolDir * patrolSpeed * dt;
    if (x < 96.0f)  { x = 96.0f;  patrolDir =  1.0f; }
    if (x > 512.0f) { x = 512.0f; patrolDir = -1.0f; }

    shootTimer += dt;
    if (shootTimer >= shootInterval) {
        shootTimer = 0.0f;

        // Posição do inimigo em tela
        float ex_screen = x;
        float ey_screen = y - cameraY;

        // Posição do player em tela
        float px_screen = playerX;
        float py_screen = playerY - cameraY;

        float dx = px_screen - ex_screen;
        float dy = py_screen - ey_screen;
        float dist = std::sqrt(dx * dx + dy * dy);

        if (dist > 0.0f) {
            float speed = 300.0f;
            projectiles.emplace_back(
                ex_screen + renderWidth  / 2.0f - 3,
                ey_screen + renderHeight / 2.0f - 6,
                (dx / dist) * speed,
                (dy / dist) * speed,
                ProjectileOwner::Enemy,
                bulletPath
            );
        }
    }
}

void Enemy::render(SDL_Renderer* renderer, float cameraY) {
    if (!active) return;

    SDL_Rect dst = getScreenRect(cameraY);
    SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);

    if (tex) {
        // Pisca usando o tempo do SDL — mais confiável que hitCooldown
        if (hitCooldown > 0.0f) {
            Uint32 ticks = SDL_GetTicks();
            bool visible = (ticks / 80) % 2 == 0;  // alterna a cada 80ms
            SDL_SetTextureAlphaMod(tex, visible ? 255 : 0);
        } else {
            SDL_SetTextureAlphaMod(tex, 255);
        }
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    } else {
        SDL_SetRenderDrawColor(renderer, 200, 50, 50, 255);
        SDL_RenderFillRect(renderer, &dst);
    }

    // Barra de vida
    int barY = (int)(y - cameraY) - 8;
    SDL_SetRenderDrawColor(renderer, 150, 0, 0, 255);
    SDL_Rect bgBar = { (int)x, barY, renderWidth, 4 };
    SDL_RenderFillRect(renderer, &bgBar);
    SDL_SetRenderDrawColor(renderer, 0, 220, 0, 255);
    SDL_Rect hpBar = { (int)x, barY, (renderWidth * health) / 3, 4 };
    SDL_RenderFillRect(renderer, &hpBar);
}

SDL_Rect Enemy::getScreenRect(float cameraY) const {
    return { (int)x, (int)(y - cameraY), width, height };
}

SDL_Rect Enemy::getWorldRect() const {
    return { (int)x, (int)y, width, height };
}