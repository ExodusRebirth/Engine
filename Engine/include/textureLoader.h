#pragma once
#include <string>

class TextureLoader
{
public:
    static void *loadTexture(const std::string &path, void *rendererBackend);
};
