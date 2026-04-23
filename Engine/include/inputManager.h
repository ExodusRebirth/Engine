#ifndef INPUTMANAGER_H
#define INPUTMANAGER_H

#include <SDL2/SDL.h>
#include <array>

class InputManager
{
private:
    static InputManager *instance;

    bool keyDown[SDL_NUM_SCANCODES];
    bool keyUp[SDL_NUM_SCANCODES];

    bool controllerDown[SDL_CONTROLLER_BUTTON_MAX];
    bool controllerUp[SDL_CONTROLLER_BUTTON_MAX];

    bool usingController;

    InputManager();

public:
    enum class Action
    {
        Jump,
        Attack,
        Confirm,
        Pause,
        Quit,
        Battle,
        None,
        COUNT
    };

    static InputManager *GetInstance();

    void Update();
    void ProcessEvent(const SDL_Event &event);

    // action system
    void SetAction(Action action, bool pressed);
    bool GetKey(Action action);
    bool GetKeyUp(Action action);
    bool GetKeyDown(Action action);
    Action GetKeyDownAction();

private:
    std::array<bool, (size_t)Action::COUNT> actionDown;
    std::array<bool, (size_t)Action::COUNT> actionPressed;
    std::array<bool, (size_t)Action::COUNT> actionReleased;
};

#endif