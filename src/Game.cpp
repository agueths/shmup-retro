#include "Game.h"
#include "ResourceManager.h"
#include <iostream>

const int SCREEN_W = 640;
const int SCREEN_H = 480;

Game::Game(const std::string& assetsPath)
    : window(nullptr), renderer(nullptr), running(false),
      assetsPath(assetsPath),
      player(SCREEN_W / 2.0f, SCREEN_H * 0.7f,
             assetsPath + "sprites/helicopter.png"),
      camera(),
      tileMap(assetsPath + "sprites/"),
      entityManager(assetsPath + "sprites/"),
      hud(assetsPath + "sprites/"),
      shootCooldown(0.0f),
      shootCooldownMax(0.2f),
      lives(3),
      score(0),
      state(GameState::Playing)
{}

Game::~Game() { quit(); }

bool Game::init() {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) != 0) {
        std::cerr << "Erro SDL_Init: " << SDL_GetError() << "\n";
        return false;
    }
    if (!ResourceManager::init()) return false;

    window = SDL_CreateWindow("SHMUP - Helicopter Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        SCREEN_W, SCREEN_H,
        SDL_WINDOW_SHOWN | SDL_WINDOW_FULLSCREEN_DESKTOP);  // fullscreen
    if (!window) { std::cerr << SDL_GetError() << "\n"; return false; }

    renderer = SDL_CreateRenderer(window, -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) { std::cerr << SDL_GetError() << "\n"; return false; }

    SDL_RenderSetLogicalSize(renderer, 640, 480);  // mantém proporção 640x480
    SDL_ShowCursor(SDL_DISABLE);                   // esconde o cursor

    running = true;
    return true;
}

void Game::resetGame() {
    lives  = 3;
    score  = 0;
    state  = GameState::Playing;
    camera = Camera();

    player.x         = SCREEN_W / 2.0f;
    player.y         = SCREEN_H * 0.7f;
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

            // Na tela de Game Over, Enter reinicia
            if (state == GameState::GameOver &&
                event.key.keysym.sym == SDLK_RETURN) {
                resetGame();
            }
        }
    }
}

void Game::playerShoot() {
    if (shootCooldown > 0.0f) return;
    shootCooldown = shootCooldownMax;

    float screenY = player.y - camera.y;
    playerBullets.emplace_back(
        player.x + player.width  / 2.0f - 3,
        screenY - 10,
        0.0f, -400.0f,
        ProjectileOwner::Player,
        assetsPath + "sprites/bullet_player.png"
    );
}

void Game::update(float dt) {
    if (state == GameState::GameOver) return;

    float oldCameraY = camera.y;
    camera.update(dt);
    float scrollDelta = camera.y - oldCameraY;

    player.y += scrollDelta;
    for (auto& enemy : entityManager.enemies) {
        enemy.y += scrollDelta;
    }

    const bool* keys = reinterpret_cast<const bool*>(SDL_GetKeyboardState(nullptr));
    player.update(dt, keys, camera.y);

    if (shootCooldown > 0.0f) shootCooldown -= dt;
    if (keys[SDL_SCANCODE_SPACE]) playerShoot();

    entityManager.spawnEnemies(camera.y);
    entityManager.update(dt, camera.y, player, playerBullets);

    // Checa se o player foi atingido
    if (player.hitCooldown > 0.0f &&
        player.hitCooldown >= 0.49f) {  // detecta o momento do hit
        lives--;
        if (lives <= 0) {
            lives = 0;
            state = GameState::GameOver;
        }
    }

    // Pontuação: +10 por inimigo destruído
    // (EntityManager sinaliza kills via flag — implementado abaixo)
    score += entityManager.collectScore();
}

void Game::renderGameOver() {
    // Overlay escuro
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 160);
    SDL_Rect overlay = { 0, 0, 640, 480 };
    SDL_RenderFillRect(renderer, &overlay);

    // "GAME OVER" — 280x48, centralizado horizontalmente
    SDL_Texture* goTex = ResourceManager::getTexture(
        renderer, assetsPath + "sprites/gameover_text.png");
    if (goTex) {
        SDL_Rect dst = { (640 - 280) / 2, 170, 280, 48 };
        SDL_RenderCopy(renderer, goTex, nullptr, &dst);
    }

    // "PRESS ENTER TO RESTART"
    SDL_Texture* enterTex = ResourceManager::getTexture(
        renderer, assetsPath + "sprites/gameover_enter.png");
    if (enterTex) {
        SDL_Rect dst = { (640 - 220) / 2, 240, 220, 20 };
        SDL_RenderCopy(renderer, enterTex, nullptr, &dst);
    }

    // Pontuação final centralizada
    std::string scoreStr = std::to_string(score);
    int totalW = (int)scoreStr.size() * 13;
    int scoreX = (640 - totalW) / 2;
    hud.renderNumber(renderer, score, scoreX, 275);
}

void Game::render() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    tileMap.render(renderer, camera.y);

    for (auto& bullet : playerBullets) {
        bullet.render(renderer);
    }

    entityManager.render(renderer, camera.y);
    player.render(renderer, camera.y);

    // HUD sempre por cima de tudo
    hud.render(renderer, lives, score);

    // Tela de Game Over por cima do HUD
    if (state == GameState::GameOver) {
        renderGameOver();
    }

    SDL_RenderPresent(renderer);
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