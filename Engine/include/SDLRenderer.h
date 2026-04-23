#pragma once
#include <SDL2/SDL.h>
#include "Renderer.h"

class SDLRenderer : public Renderer
{
public:
    SDLRenderer(const char *title, int width, int height);
    ~SDLRenderer();

    void clear() override;
    void present() override;
    void drawTexture(void *texture, int x, int y, int w, int h) override;

    SDL_Window *getWindow() override
    {
        return window;
    }

    void *getBackend() override { return renderer; }

private:
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
};