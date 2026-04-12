#pragma once
#include <SDL2/SDL.h>
#include <string>
#include <vector>

enum class TileType { Water = 0, Land = 1, Road = 2 };
struct Tile { TileType type; float height; };  // altura do tile

class TileMap {
public:
    static const int TILE_SIZE = 32;
    static const int MAP_COLS  = 20;
    static const int MAP_ROWS  = 60;

    TileMap(const std::string& assetsPath);
    void render(SDL_Renderer* renderer, float cameraY);
    float getAltitudeAt(float worldX, float worldY) const;
    TileType getTileAt(float worldX, float worldY) const;
    float getHeightAt(float worldX, float worldY) const;  // altura do terreno

private:
    std::vector<Tile> tiles;
    std::string assetsPath;
    void generate();
    float smoothNoise(int x, int y) const;  // noise suave para altura
    std::vector<float> noiseMap;
};