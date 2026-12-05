#pragma once
#include <SDL3/SDL.h>
#include "type.h"
#include "node.hpp"

// Root node of the tree: owns the SDL window and renderer.
// transf.scale is the size of the UI in pixels. In fullscreen the UI is scaled
// to fit the screen (letterbox), so the same layout works on any resolution.
// style.color is the background color.
class Window : public Node{
public:
    Window(const char* title, Transform transf, bool fullscreen = false);
    ~Window();

    SDL_Renderer* GetRenderer();
    void Draw() override;

private:
    SDL_Window* sdlWindow = nullptr;
    SDL_Renderer* sdlRenderer = nullptr;
};
