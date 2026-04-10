#include "ResourceManager.h"
#include <iostream>

// Define o cache estático (existe uma única instância para o programa todo)
std::unordered_map<std::string, SDL_Texture*> ResourceManager::cache;

bool ResourceManager::init() {
    // IMG_INIT_PNG habilita suporte a PNG
    int flags = IMG_INIT_PNG;
    if ((IMG_Init(flags) & flags) != flags) {
        std::cerr << "Erro IMG_Init: " << IMG_GetError() << "\n";
        return false;
    }
    return true;
}

void ResourceManager::quit() {
    // Destrói todas as texturas do cache
    for (auto& pair : cache) {
        SDL_DestroyTexture(pair.second);
    }
    cache.clear();
    IMG_Quit();
}

SDL_Texture* ResourceManager::getTexture(SDL_Renderer* renderer,
                                          const std::string& path) {
    // Já está no cache? Retorna direto
    auto it = cache.find(path);
    if (it != cache.end()) {
        return it->second;
    }

    // Não está — carrega do disco
    SDL_Surface* surface = IMG_Load(path.c_str());
    if (!surface) {
        std::cerr << "Erro ao carregar imagem '" << path << "': "
                  << IMG_GetError() << "\n";
        return nullptr;
    }

    // Converte surface → texture (a GPU consegue usar texture diretamente)
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);  // surface não é mais necessária

    if (!texture) {
        std::cerr << "Erro SDL_CreateTextureFromSurface: "
                  << SDL_GetError() << "\n";
        return nullptr;
    }

    // Salva no cache e retorna
    cache[path] = texture;
    return texture;
}