#include "TileMap.h"
#include "IsoProjection.h"
#include "ResourceManager.h"
#include <cstdlib>
#include <cmath>

TileMap::TileMap(const std::string& path) : assetsPath(path) {
    tiles.resize(MAP_ROWS * MAP_COLS);
    noiseMap.resize(MAP_ROWS * MAP_COLS);
    generate();
}

float TileMap::smoothNoise(int x, int y) const {
    // Noise simples baseado em seno — sem biblioteca externa
    float nx = (float)x / MAP_COLS;
    float ny = (float)y / MAP_ROWS;
    float v  = std::sin(nx * 6.28f + 1.3f) * std::cos(ny * 9.42f + 0.7f)
             + std::sin(nx * 12.56f - 0.5f) * std::cos(ny * 4.71f + 2.1f) * 0.5f
             + std::sin(nx * 3.14f + 2.7f) * std::cos(ny * 18.84f - 1.4f) * 0.25f;
    return (v + 1.75f) / 3.5f;  // normaliza para 0..1
}

void TileMap::generate() {
    // Gera noise primeiro
    for (int row = 0; row < MAP_ROWS; row++) {
        for (int col = 0; col < MAP_COLS; col++) {
            noiseMap[row * MAP_COLS + col] = smoothNoise(col, row);
        }
    }

    for (int row = 0; row < MAP_ROWS; row++) {
        for (int col = 0; col < MAP_COLS; col++) {
            float noise = noiseMap[row * MAP_COLS + col];
            TileType type;
            float height;

            // Bordas sempre água
            if (col < 2 || col >= MAP_COLS - 2) {
                type   = TileType::Water;
                height = 0.0f;
            }
            // Estrada no centro
            else if (col == 9 || col == 10) {
                type   = TileType::Road;
                height = 5.0f;
            }
            // Resto baseado no noise
            else if (noise < 0.35f) {
                type   = TileType::Water;
                height = 0.0f;
            } else {
                type   = TileType::Land;
                // Altura proporcional ao noise — 0 a 60 pixels
                height = (noise - 0.35f) / 0.65f * 60.0f;
            }

            tiles[row * MAP_COLS + col] = { type, height };
        }
    }
}

TileType TileMap::getTileAt(float worldX, float worldY) const {
    int col = (int)(worldX / TILE_SIZE);
    int row = (int)(worldY / TILE_SIZE);
    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return TileType::Water;
    return tiles[row * MAP_COLS + col].type;
}

float TileMap::getHeightAt(float worldX, float worldY) const {
    int col = (int)(worldX / TILE_SIZE);
    int row = (int)(worldY / TILE_SIZE);
    if (col < 0 || col >= MAP_COLS || row < 0 || row >= MAP_ROWS)
        return 0.0f;
    return tiles[row * MAP_COLS + col].height;
}

float TileMap::getAltitudeAt(float worldX, float worldY) const {
    float h = getHeightAt(worldX, worldY);
    // Altitude base = altura do terreno
    // Água = 0, terra baixa = 10, colinas = até 60
    switch (getTileAt(worldX, worldY)) {
        case TileType::Water: return 0.0f;
        case TileType::Road:  return 5.0f + h;
        case TileType::Land:  return h;
        default:              return 0.0f;
    }
}

void TileMap::render(SDL_Renderer* renderer, float cameraY) {
    int firstRow = (int)(cameraY / TILE_SIZE);
    int lastRow  = firstRow + (480 / TILE_SIZE) + 2;
    if (firstRow < 0)       firstRow = 0;
    if (lastRow > MAP_ROWS) lastRow  = MAP_ROWS;

    for (int row = firstRow; row < lastRow; row++) {
        for (int col = 0; col < MAP_COLS; col++) {
            auto& tile = tiles[row * MAP_COLS + col];
            std::string spritePath;
            switch (tile.type) {
                case TileType::Water: spritePath = assetsPath + "tile_water.png"; break;
                case TileType::Land:  spritePath = assetsPath + "tile_land.png";  break;
                case TileType::Road:  spritePath = assetsPath + "tile_road.png";  break;
            }
            SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);
            SDL_Rect dst = {
                col * TILE_SIZE,
                (int)(row * TILE_SIZE - cameraY),
                TILE_SIZE, TILE_SIZE
            };
            if (tex) SDL_RenderCopy(renderer, tex, nullptr, &dst);
        }
    }
}