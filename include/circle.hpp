#pragma once
#include "node.hpp"
#include <SDL3/SDL.h>

// Circle, filled or outline.
// Unlike the other nodes, transform.position is the CENTER of the circle.
class Circle : public Node
{
public:
    Circle(SDL_Renderer* rd, Position center, float radius, Style stl, bool filled = true);

    float radius = 0.f;
    bool filled = true;
    float thickness = 1.f;  // outline thickness in pixels (when filled is false)

    void Draw() override;

private:
    SDL_Renderer* renderer = nullptr;
};
