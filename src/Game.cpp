#include "Game.h"
#include "ResourceManager.h"
#include <iostream>
#include <cmath>

const int SCREEN_W = 640;
const int SCREEN_H = 480;

Game::Game(const std::string& assetsPath)
    : window(nullptr), renderer(nullptr), running(false),
      assetsPath(assetsPath),
      player(10.0f * TileMap::TILE_SIZE,   // coluna 10 (centro)
             20.0f * TileMap::TILE_SIZE,   // linha 20
             assetsPath + "sprites/helicopter.png"),
      camera(),
      tileMap(assetsPath + "sprites/"),
      entityManager(assetsPath + "sprites/"),
      hud(assetsPath + "sprites/"),
      shootCooldown(0.0f),
      shootCooldownMax(0.2f),
      hp(100), maxHp(100),
      score(0),
      state(GameState::Playing)
{
    cam3d.angle  = -M_PI / 2.0f;  // aponta para cima (norte) inicialmente 
    cam3d.pitch  = 0.4f;   // menos inclinado = horizonte mais alto = player mais centrado
    cam3d.height = 140.0f;
    cam3d.fov    = 1.1f;
}

Game::~Game() { quit(); }

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        std::cerr << "Erro SDL_Init: " << SDL_GetError() << "\n";
        return false;
    }
    if (!ResourceManager::init()) return false;

    window = SDL_CreateWindow("SWIV 3D Remake",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_W, SCREEN_H,
        SDL_WINDOW_SHOWN);
    if (!window) return false;

    renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) return false;

    // Escala lógica 320x240 → 640x480
    SDL_RenderSetLogicalSize(renderer, 320, 240);

    if (!raycast.init(renderer)) {
        std::cerr << "Erro ao iniciar RaycastRenderer\n";
        return false;
    }

    running = true;
    entityManager.spawnEnemies(0);  // spawn inicial'
    return true;
}

void Game::resetGame() {
    hp = maxHp;
    score = 0;
    state = GameState::Playing;
    camera = Camera();
    player.x = 160.0f;
    player.y = 30.0f * TileMap::TILE_SIZE;
    player.hitCooldown = 0.0f;
    playerBullets.clear();
    entityManager.enemies.clear();
    entityManager.enemyBullets.clear();
}

void Game::handleEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) running = false;
        if (event.type == SDL_KEYDOWN) {
            if (event.key.keysym.sym == SDLK_ESCAPE) running = false;
            if (state == GameState::GameOver &&
                event.key.keysym.sym == SDLK_RETURN) resetGame();
        }
    }
}

void Game::playerShoot() {
    if (shootCooldown > 0.0f) return;
    shootCooldown = shootCooldownMax;

    float vx = std::cos(player.angle) * 500.0f;
    float vy = std::sin(player.angle) * 500.0f;

    float bx = player.x + std::cos(player.angle) * 20.0f;
    float by = player.y + std::sin(player.angle) * 20.0f;

    std::cout << "[SHOOT] player=(" << player.x << "," << player.y << ")"
              << " angle=" << player.angle
              << " bullet=(" << bx << "," << by << ")"
              << " vel=(" << vx << "," << vy << ")\n";

    playerBullets.emplace_back(
        bx, by, vx, vy,
        player.altitude, player.altitude, 1.0f,
        ProjectileOwner::Player,
        assetsPath + "sprites/bullet_player.png"
    );
}

void Game::update(float dt) {
    if (state == GameState::GameOver) return;

    const bool* keys = reinterpret_cast<const bool*>(SDL_GetKeyboardState(nullptr));
    float terrainAlt = tileMap.getAltitudeAt(player.x, player.y);
    player.update(dt, keys, camera.y, terrainAlt);

    // Câmera segue o player
    camera.y = player.y - 240.0f;  // mantém player no terço inferior

    // Game::update — câmera atrás do player (oposto da direção)
    float camDist = 60.0f;  // era 120, agora mais próximo
    cam3d.x = player.x - std::cos(player.angle) * camDist;
    cam3d.y = player.y - std::sin(player.angle) * camDist;
    cam3d.angle = player.angle;

    if (shootCooldown > 0.0f) shootCooldown -= dt;
    if (keys[SDL_SCANCODE_SPACE]) playerShoot();

    entityManager.update(dt, camera.y, player, playerBullets);

    // Checa se player foi atingido
    if (player.hitCooldown >= 0.49f) {
        hp -= 10;  // perde 10 HP por hit
        if (hp <= 0) {
            hp = 0;
            state = GameState::GameOver;
        }
    }
    score += entityManager.collectScore();
}

void Game::renderSprite(const std::string& spritePath,
                        float worldX, float worldY, float altitude) {
    int sx, sy; float scale;
    if (!raycast.worldToScreen(cam3d, worldX, worldY, altitude, sx, sy, scale))
        return;

    SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);
    if (!tex) return;

    int w = (int)(32 * scale);
    int h = (int)(32 * scale);
    if (w < 2) w = 2;
    if (h < 2) h = 2;

    SDL_Rect dst = { sx - w/2, sy - h/2, w, h };
    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Terreno via raycasting
    raycast.renderTerrain(renderer, cam3d, tileMap);

    // Debug: loga posição do player na tela
    int sx, sy; float sc;
    bool visible = raycast.worldToScreen(cam3d, player.x, player.y,
                                          player.altitude, sx, sy, sc);
    static int logTimer = 0;
    if (++logTimer > 60) {
        logTimer = 0;
        std::cout << "[PLAYER] world=(" << player.x << "," << player.y << ")"
                  << " angle=" << player.angle
                  << " cam=(" << cam3d.x << "," << cam3d.y << ")"
                  << " cam.angle=" << cam3d.angle
                  << " screen=(" << sx << "," << sy << ")"
                  << " scale=" << sc
                  << " visible=" << visible << "\n";
    }
    // Sprites dos inimigos
    for (auto& enemy : entityManager.enemies) {
        if (!enemy.active) continue;
        renderSprite(enemy.spritePath, enemy.x, enemy.y, enemy.altitude);

        // Sombra no chão
        if (enemy.altitude > 5.0f) {
            int sx, sy; float sc;
            if (raycast.worldToScreen(cam3d, enemy.x, enemy.y, 0, sx, sy, sc)) {
                int sw = (int)(28 * sc);
                int sh = (int)(8  * sc);
                SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 120);
                SDL_Rect shadow = { sx - sw/2, sy - sh/2, sw, sh };
                SDL_RenderFillRect(renderer, &shadow);
            }
        }
    }

    // Balas do player — converte mundo → tela
for (auto& bullet : playerBullets) {
    if (!bullet.active) continue;
    int sx, sy; float sc;
    if (raycast.worldToScreen(cam3d, bullet.x, bullet.y,
                              bullet.altitude, sx, sy, sc)) {
        int bw = std::max(2, (int)(4 * sc));
        int bh = std::max(2, (int)(4 * sc));
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_Rect br = { sx - bw/2, sy - bh/2, bw, bh };
        SDL_RenderFillRect(renderer, &br);
    }
}

// Balas inimigas — converte mundo → tela
for (auto& bullet : entityManager.enemyBullets) {
    if (!bullet.active) continue;
    int sx, sy; float sc;
    if (raycast.worldToScreen(cam3d, bullet.x, bullet.y,
                              bullet.altitude, sx, sy, sc)) {
        int bw = std::max(2, (int)(4 * sc));
        SDL_SetRenderDrawColor(renderer, 255, 80, 80, 255);
        SDL_Rect br = { sx - bw/2, sy - bw/2, bw, bw };
        SDL_RenderFillRect(renderer, &br);
    }
}

    // Sprite do player (sempre no terço inferior)
    renderSprite(assetsPath + "sprites/helicopter.png",
                 player.x, player.y, player.altitude);

    // HUD por cima de tudo
    hud.render(renderer, hp, maxHp, score);
    
    // Minimapa
    hud.renderMinimap(renderer, player.x, player.y,
        player.angle, camera.y,
        entityManager.enemies);
        
    if (state == GameState::GameOver) renderGameOver();
    

    SDL_RenderPresent(renderer);
}

void Game::renderGameOver() {
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 160);
    SDL_Rect overlay = { 0, 0, 320, 240 };
    SDL_RenderFillRect(renderer, &overlay);

    SDL_Texture* goTex = ResourceManager::getTexture(
        renderer, assetsPath + "sprites/gameover_text.png");
    if (goTex) {
        SDL_Rect dst = { 60, 80, 200, 40 };
        SDL_RenderCopy(renderer, goTex, nullptr, &dst);
    }

    SDL_Texture* enterTex = ResourceManager::getTexture(
        renderer, assetsPath + "sprites/gameover_enter.png");
    if (enterTex) {
        SDL_Rect dst = { 50, 130, 220, 20 };
        SDL_RenderCopy(renderer, enterTex, nullptr, &dst);
    }
}

void Game::run() {
    Uint64 freq = SDL_GetPerformanceFrequency();
    Uint64 last = SDL_GetPerformanceCounter();
    float dt    = 0.016f;

    while (running) {
        Uint64 now = SDL_GetPerformanceCounter();
        
        dt   = (float)((double)(now - last) / (double)freq);
        last = now;
        if (dt < 0.001f) dt = 0.001f;
        if (dt > 0.05f)  dt = 0.05f;

        handleEvents();
        update(dt);
        render();
    }
}

void Game::quit() {
    ResourceManager::quit();
    if (renderer) { SDL_DestroyRenderer(renderer); renderer = nullptr; }
    if (window)   { SDL_DestroyWindow(window);     window   = nullptr; }
    SDL_Quit();
}