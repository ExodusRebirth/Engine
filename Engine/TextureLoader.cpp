#include "textureLoader.h"
#include <SDL2/SDL_image.h>

void *TextureLoader::loadTexture(const std::string &path, void *rendererBackend)
{

    SDL_Renderer *renderer = static_cast<SDL_Renderer *>(rendererBackend);
    SDL_Texture *tex = IMG_LoadTexture(renderer, path.c_str());
     if (!tex)
            printf("IMG_LoadTexture failed: %s\n", IMG_GetError());
     if(!renderer)\
            printf("Renderer Error");       

    return tex;
}