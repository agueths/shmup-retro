#include "Player.h"
#include "IsoProjection.h"
#include "ResourceManager.h"
#include "TileMap.h"
#include <cmath>

Player::Player(float startX, float startY, const std::string& path)
    : x(startX), y(startY), spritePath(path)
{}

void Player::update(float dt, const bool* keys, float cameraY, float terrainAlt) {
    if (hitCooldown > 0.0f) {
        hitCooldown -= dt;
        if (hitCooldown < 0.0f) hitCooldown = 0.0f;
    }

    // A/D — gira o helicóptero
    if (keys[SDL_SCANCODE_A]) angle -= turnSpeed * dt;
    if (keys[SDL_SCANCODE_D]) angle += turnSpeed * dt;

    // W/S — avança/recua na direção olhando
    float dx = std::cos(angle);
    float dy = std::sin(angle);

    if (keys[SDL_SCANCODE_W]) { x += dx * speed * dt; y += dy * speed * dt; }
    if (keys[SDL_SCANCODE_S]) { x -= dx * speed * dt; y -= dy * speed * dt; }

    // Q/E — strafe perpendicular
    float perpX = -std::sin(angle);
    float perpY =  std::cos(angle);

    if (keys[SDL_SCANCODE_E]) { x += perpX * speed * dt; y += perpY * speed * dt; }
    if (keys[SDL_SCANCODE_Q]) { x -= perpX * speed * dt; y -= perpY * speed * dt; }

    // Limites do mapa
    float mapW = TileMap::MAP_COLS * TileMap::TILE_SIZE;
    float mapH = TileMap::MAP_ROWS * TileMap::TILE_SIZE;
    if (x < 0)    x = 0;
    if (x > mapW) x = mapW;
    if (y < 0)    y = 0;
    if (y > mapH) y = mapH;

    // Altitude segue o terreno
    targetAltitude = terrainAlt + 25.0f;
    float diff = targetAltitude - altitude;
    altitude += diff * altSmoothSpeed * dt;
}

void Player::render(SDL_Renderer* renderer, float cameraY) {
    // O render do player agora é feito pelo Game::renderSprite
    // com worldToScreen — não precisa de lógica aqui
}

SDL_Rect Player::getGroundRect() const {
    return { (int)x - width/2, (int)y - height/2, width, height };
}