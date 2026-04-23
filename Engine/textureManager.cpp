#include "TextureManager.h"
#include "textureLoader.h"
#include "Renderer.h"

TextureManager::TextureManager(Renderer &renderer) : renderer(renderer)
{
}

TextureManager::TexturePtr TextureManager::buildSDLTexture(const std::string &imageString)
{

    SDL_Texture *raw = static_cast<SDL_Texture *>(
        TextureLoader::loadTexture(imageString, renderer.getBackend()));
    return TexturePtr(raw, SDL_DestroyTexture);
}

// Public API

/**
 * @fn getTexture
 * @brief Returns a cached SDL texture. Loads and caches it if not already present.
 *
 * If the texture is not in the cache, it is loaded from disk and stored internally.
 * The TextureManager retains ownership of the texture.
 *
 * @param path Texture file path
 * @return Non-owning pointer to SDL_Texture (valid as long as TextureManager exists)
 */
SDL_Texture *TextureManager::getTexture(const std::string &path)
{
    auto it = textures.find(path);

    if (it != textures.end())
    {
        return it->second.get();
    }

    TexturePtr tex = buildSDLTexture(path);

    SDL_Texture *rawPtr = tex.get();

    textures.emplace(path, std::move(tex));

    return rawPtr;
}