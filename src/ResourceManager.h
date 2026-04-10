#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <string>
#include <unordered_map>

class ResourceManager {
public:
    // Inicializa o SDL_image
    static bool init();

    // Descarrega todas as texturas da memória
    static void quit();

    // Retorna a textura — carrega do disco se for a primeira vez
    static SDL_Texture* getTexture(SDL_Renderer* renderer,
                                   const std::string& path);

private:
    // Cache: path → textura já carregada
    static std::unordered_map<std::string, SDL_Texture*> cache;
};