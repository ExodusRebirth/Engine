#include "inputManager.h"
#include <SDL2/SDL.h>
#include <cstring>

// static instance
InputManager *InputManager::instance = nullptr;

InputManager::InputManager()
{
    actionDown.fill(false);
    actionPressed.fill(false);
    actionReleased.fill(false);

    memset(keyDown, 0, sizeof(keyDown));
    memset(controllerDown, 0, sizeof(controllerDown));
}

InputManager *InputManager::GetInstance()
{
    if (!instance)
        instance = new InputManager();
    return instance;
}

void InputManager::Update()
{
    // 1. reset FRAME events FIRST (critical)
    actionPressed.fill(false);
    actionReleased.fill(false);

    memset(keyUp, 0, sizeof(keyUp));
    memset(controllerUp, 0, sizeof(controllerUp));

    SDL_Event event;
}

void InputManager::ProcessEvent(const SDL_Event &event)
{
    // KEYBOARD
    if (event.type == SDL_KEYDOWN && event.key.repeat == 0)
    {
        if (event.key.keysym.sym == SDLK_SPACE)
            SetAction(Action::Jump, true);

        if (event.key.keysym.sym == SDLK_RETURN)
            SetAction(Action::Confirm, true);

        if (event.key.keysym.sym == SDLK_TAB)
            SetAction(Action::Pause, true);

        if (event.key.keysym.sym == SDLK_ESCAPE)
            SetAction(Action::Quit, true);

        if (event.key.keysym.sym == SDLK_b)
            SetAction(Action::Battle, true);
    }

    if (event.type == SDL_KEYUP && event.key.repeat == 0)
    {
        if (event.key.keysym.sym == SDLK_SPACE)
            SetAction(Action::Jump, false);

        if (event.key.keysym.sym == SDLK_RETURN)
            SetAction(Action::Confirm, false);

        if (event.key.keysym.sym == SDLK_TAB)
            SetAction(Action::Pause, false);

        if (event.key.keysym.sym == SDLK_ESCAPE)
            SetAction(Action::Quit, false);

        if (event.key.keysym.sym == SDLK_b)
            SetAction(Action::Battle, false);
    }

    // CONTROLLER
    if (event.type == SDL_CONTROLLERBUTTONDOWN)
    {
        switch (event.cbutton.button)
        {
        case SDL_CONTROLLER_BUTTON_A:
            SetAction(Action::Jump, true);
            break;

        case SDL_CONTROLLER_BUTTON_START:
            SetAction(Action::Pause, true);
            break;

        case SDL_CONTROLLER_BUTTON_BACK:
            SetAction(Action::Quit, true);
            break;

        case SDL_CONTROLLER_BUTTON_B:
            SetAction(Action::Battle, true);
            break;
        }
    }

    if (event.type == SDL_CONTROLLERBUTTONUP)
    {
        switch (event.cbutton.button)
        {
        case SDL_CONTROLLER_BUTTON_A:
            SetAction(Action::Jump, false);
            break;

        case SDL_CONTROLLER_BUTTON_START:
            SetAction(Action::Pause, false);
            break;

        case SDL_CONTROLLER_BUTTON_BACK:
            SetAction(Action::Quit, false);
            break;

        case SDL_CONTROLLER_BUTTON_B:
            SetAction(Action::Battle, false);
            break;
        }
    }
}

void InputManager::SetAction(Action action, bool pressed)
{
    size_t i = static_cast<size_t>(action);

        if (pressed && !actionDown[i])
    {
        actionPressed[i] = true;
    }

    if (!pressed && actionDown[i])
    {
        actionReleased[i] = true;
    }

    actionDown[i] = pressed;
}
bool InputManager::GetKey(Action action)
{
    return actionDown[static_cast<size_t>(action)];
}
bool InputManager::GetKeyDown(Action action)
{
    return actionPressed[static_cast<size_t>(action)];
}
bool InputManager::GetKeyUp(Action action)
{
    return actionReleased[static_cast<size_t>(action)];
}
InputManager::Action InputManager::GetKeyDownAction()
{
    for (size_t i = 0; i < actionPressed.size(); ++i)
    {
        if (actionPressed[i])
            return static_cast<Action>(i);
    }
    return Action::None;
}