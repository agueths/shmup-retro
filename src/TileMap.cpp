#include "TileMap.h"
#include "ResourceManager.h"
#include <cstdlib>

TileMap::TileMap(const std::string& path) : assetsPath(path) {
    tiles.resize(MAP_ROWS * MAP_COLS);
    generate();
}

void TileMap::generate() {
    for (int row = 0; row < MAP_ROWS; row++) {
        for (int col = 0; col < MAP_COLS; col++) {
            TileType type;
            if (col < 3 || col >= MAP_COLS - 3)
                type = TileType::Water;
            else if (col == 9 || col == 10)
                type = TileType::Road;
            else
                type = (rand() % 10 < 2) ? TileType::Water : TileType::Land;

            tiles[row * MAP_COLS + col] = { type };
        }
    }
}

void TileMap::render(SDL_Renderer* renderer, float cameraY) {
    int firstRow = (int)(cameraY / TILE_SIZE);
    int lastRow  = firstRow + (480 / TILE_SIZE) + 2;
    if (firstRow < 0)       firstRow = 0;
    if (lastRow > MAP_ROWS) lastRow  = MAP_ROWS;

    for (int row = firstRow; row < lastRow; row++) {
        for (int col = 0; col < MAP_COLS; col++) {

            // Escolhe o sprite de acordo com o tipo
            std::string spritePath;
            switch (tiles[row * MAP_COLS + col].type) {
                case TileType::Water: spritePath = assetsPath + "tile_water.png"; break;
                case TileType::Land:  spritePath = assetsPath + "tile_land.png";  break;
                case TileType::Road:  spritePath = assetsPath + "tile_road.png";  break;
            }

            SDL_Texture* tex = ResourceManager::getTexture(renderer, spritePath);

            SDL_Rect dst = {
                col * TILE_SIZE,
                (int)(row * TILE_SIZE - cameraY),
                TILE_SIZE,
                TILE_SIZE
            };

            if (tex) {
                SDL_RenderCopy(renderer, tex, nullptr, &dst);
            } else {
                // Fallback para cor sólida se o sprite falhar
                SDL_SetRenderDrawColor(renderer, 255, 0, 255, 255);
                SDL_RenderFillRect(renderer, &dst);
            }
        }
    }
}