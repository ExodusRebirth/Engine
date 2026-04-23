#pragma once

#include <unordered_map>
#include <string>
#include <memory>
#include <SDL2/SDL.h>

class Renderer;

class TextureManager
{
public:
    using TexturePtr = std::unique_ptr<SDL_Texture, void (*)(SDL_Texture *)>;

    explicit TextureManager(Renderer& renderer);

    SDL_Texture* getTexture(const std::string& path);

private:
    TexturePtr buildSDLTexture(const std::string& imageString);

private:
    Renderer& renderer;
    std::unordered_map<std::string, TexturePtr> textures;
};