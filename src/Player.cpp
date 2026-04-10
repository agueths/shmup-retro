#include "Player.h"
#include "ResourceManager.h"

Player::Player(float startX, float startY, const std::string& path)
    : x(startX), y(startY),
      speed(200.0f), width(32), height(32),
      spritePath(path)
{}

void Player::update(float dt, const bool* keys, float cameraY) {
    if (hitCooldown > 0.0f) {
        hitCooldown -= dt;
        if (hitCooldown < 0.0f) hitCooldown = 0.0f;
    }

    if (keys[SDL_SCANCODE_UP]    || keys[SDL_SCANCODE_W]) y -= speed * dt;
    if (keys[SDL_SCANCODE_DOWN]  || keys[SDL_SCANCODE_S]) y += speed * dt;
    if (keys[SDL_SCANCODE_LEFT]  || keys[SDL_SCANCODE_A]) x -= speed * dt;
    if (keys[SDL_SCANCODE_RIGHT] || keys[SDL_SCANCODE_D]) x += speed * dt;

    if (x < 0)           x = 0;
    if (x > 640 - width) x = 640 - width;

    // Mantém o player dentro da tela visível sem arrastá-lo
    if (y < cameraY)               y = cameraY;
    if (y > cameraY + 480 - height) y = cameraY + 480 - height;
}

void Player::render(SDL_Renderer* renderer, float cameraY) {
    // Decrementa hitCooldown
    // (feito aqui por simplicidade — idealmente seria no update)

    SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);

    SDL_Rect dst = {
        (int)x,
        (int)(y - cameraY),
        width,
        height
    };

    if (tex) {
        if (hitCooldown > 0.0f) {
            Uint32 ticks = SDL_GetTicks();
            bool visible = (ticks / 80) % 2 == 0;
            SDL_SetTextureAlphaMod(tex, visible ? 255 : 0);
        } else {
            SDL_SetTextureAlphaMod(tex, 255);
        }
        SDL_RenderCopy(renderer, tex, nullptr, &dst);
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 255, 100, 255);
        SDL_RenderFillRect(renderer, &dst);
    }
}