#include "SDLRenderer.h"
#include <iostream>
/**
 * @param Renderer class that intializes the render from SDL2
 *
 */

/**
 * @param title type const char pointer
 * @param width type int - initial width of window
 * @param height type int - initial height of window
 */
SDLRenderer::SDLRenderer(const char *title, int width, int height)
{

    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMECONTROLLER) != 0)
    {
        std::cout << "SDL_Init Error: " << SDL_GetError() << "\n";
        return;
    }

    if (SDL_NumJoysticks() > 0)
    {
        SDL_GameController *controller = SDL_GameControllerOpen(0);

        if (controller)
        {
            std::cout << "Controller connected!\n";
        }
        else
        {
            std::cout << "Failed to open controller: " << SDL_GetError() << "\n";
        }
    }
    else
    {
        std::cout << "No controllers detected\n";
    }

    window = SDL_CreateWindow(
        title,
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        width,
        height,
        SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);

    if (!window)
    {
        std::cout << "SDL_CreateWindow Error: " << SDL_GetError() << "\n";
        return;
    }
    // force opengl to fix artifacting issues
    // SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer)
    {
        std::cout << "SDL_CreateRenderer Error: " << SDL_GetError() << "\n";
    }
}

SDLRenderer::~SDLRenderer()
{
    if (renderer)
        SDL_DestroyRenderer(renderer);
    if (window)
        SDL_DestroyWindow(window);
    SDL_Quit();
}

void SDLRenderer::clear()
{
    SDL_RenderClear(renderer);
}

void SDLRenderer::present()
{
    SDL_RenderPresent(renderer);
}
void SDLRenderer::drawTexture(void *texture, int x, int y, int w, int h)
{
    SDL_Texture *tex = static_cast<SDL_Texture *>(texture);

    SDL_Rect dst;
    dst.x = x;
    dst.y = y;
    dst.w = w;
    dst.h = h;

    SDL_RenderCopy(renderer, tex, nullptr, &dst);
}