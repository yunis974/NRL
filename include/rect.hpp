#pragma once
#include "node.hpp"
#include <SDL3/SDL.h>

// Rectangle, filled or outline, with optional rounded corners.
// transform.position is the top-left corner, transform.scale the size.
class Rect : public Node
{
public:
    Rect(SDL_Renderer* rd, Transform transf, Style stl, bool filled = true);

    bool filled = true;
    float thickness = 1.f;  // outline thickness in pixels (when filled is false)
    float radius = 0.f;     // corner radius in pixels, 0 = square corners

    void Draw() override;

private:
    SDL_Renderer* renderer = nullptr;
};
