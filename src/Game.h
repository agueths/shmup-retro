#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>
#include "Player.h"
#include "Camera.h"
#include "TileMap.h"
#include "EntityManager.h"
#include "Projectile.h"
#include "HUD.h"
#include "GameState.h"
#include "RaycastRenderer.h"

class Game {
public:
    Game(const std::string& assetsPath);
    ~Game();

    bool init();
    void run();
    void quit();

private:
    void handleEvents();
    void update(float dt);
    void render();
    void playerShoot();
    void renderGameOver();
    void resetGame();
    void renderSprite(const std::string& spritePath,
                      float worldX, float worldY, float altitude);

    SDL_Window*      window;
    SDL_Renderer*    renderer;
    bool             running;
    std::string      assetsPath;

    Player           player;
    Camera           camera;
    TileMap          tileMap;
    EntityManager    entityManager;
    HUD              hud;
    RaycastRenderer  raycast;
    Camera3D         cam3d;

    std::vector<Projectile> playerBullets;
    float    shootCooldown;
    float    shootCooldownMax;
    float camTargetHeight;  // altura alvo da câmera
    int      hp;      // vida atual
    int      maxHp;   // vida máxima
    int      score;
    GameState state;
};