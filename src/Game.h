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

    SDL_Window*   window;
    SDL_Renderer* renderer;
    bool          running;
    std::string   assetsPath;

    Player        player;
    Camera        camera;
    TileMap       tileMap;
    EntityManager entityManager;
    HUD           hud;

    std::vector<Projectile> playerBullets;
    float    shootCooldown;
    float    shootCooldownMax;

    int       lives;
    int       score;
    GameState state;
};
