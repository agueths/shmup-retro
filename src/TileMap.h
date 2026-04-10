#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>

enum class TileType { Water = 0, Land = 1, Road = 2 };

struct Tile { TileType type; };

class TileMap {
public:
    static const int TILE_SIZE = 32;
    static const int MAP_COLS  = 20;
    static const int MAP_ROWS  = 60;

    TileMap(const std::string& assetsPath);
    void render(SDL_Renderer* renderer, float cameraY);

private:
    std::vector<Tile> tiles;
    std::string assetsPath;
    void generate();
};