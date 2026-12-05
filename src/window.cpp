#include "window.hpp"
#include <iostream>

Window::Window(const char* title, Transform transf, bool fullscreen){
    transform = transf;
    // the window is the root, its children positions start at (0,0)
    transform.position = {0, 0};
    style.color = {0, 0, 0, 255};

    SDL_WindowFlags flags = 0;
    if(fullscreen)
    {
        flags |= SDL_WINDOW_FULLSCREEN;
    }

    sdlWindow = SDL_CreateWindow(title, (int)transf.scale.x, (int)transf.scale.y, flags);

    if (sdlWindow == nullptr)
    {
        SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
        return;
    }
    else
    {
        SDL_Log("Window created successfully!");
    }

    sdlRenderer = SDL_CreateRenderer(sdlWindow, nullptr);

    if(sdlRenderer == nullptr)
    {
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return;
    }
    else
    {
        SDL_Log("SDL_Renderer created succesfully!");
    }

    // draw everything in transf.scale coordinates, SDL scales it to the real screen size
    SDL_SetRenderLogicalPresentation(sdlRenderer, (int)transf.scale.x, (int)transf.scale.y, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetRenderVSync(sdlRenderer, 1);

    if(fullscreen)
    {
        // no mouse on the console
        SDL_HideCursor();
    }
}

Window::~Window()
{
    // children may own textures, they must be destroyed before the renderer
    children.clear();

    if(sdlRenderer != nullptr)
    {
        SDL_DestroyRenderer(sdlRenderer);
    }

    if(sdlWindow != nullptr)
    {
        SDL_DestroyWindow(sdlWindow);
    }
}

SDL_Renderer* Window::GetRenderer()
{
    return sdlRenderer;
}

void Window::Draw()
{
    if(sdlRenderer == nullptr)
    {
        return;
    }

    // clear the screen with the background color
    SDL_SetRenderDrawColor(sdlRenderer, style.color.r, style.color.g, style.color.b, 255);
    SDL_RenderClear(sdlRenderer);
}
