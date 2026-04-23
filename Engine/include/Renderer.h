#pragma once

// potential redenderer windows forward declaration
struct SDL_Window;

class Renderer
{

public:
    virtual ~Renderer() = default;

    virtual void clear() = 0;
    virtual void present() = 0;

    virtual void drawTexture(void *texture, int x, int y, int w, int h) = 0;
    virtual SDL_Window *getWindow() = 0;
    virtual void *getBackend() = 0;
};