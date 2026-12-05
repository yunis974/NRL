#pragma once
#include "node.hpp"
#include <SDL3/SDL.h>

// Straight line between two points (both relative to the parent).
// transform.position is the start point, "delta" is the end point relative to the start,
// so moving transform.position moves the whole line.
class Line : public Node
{
public:
    Line(SDL_Renderer* rd, Position start, Position end, Style stl, float thickness = 1.f);

    // changes both points (relative to the parent)
    void SetPoints(Position start, Position end);

    Position delta;
    float thickness = 1.f;

    void Draw() override;

private:
    SDL_Renderer* renderer = nullptr;
};
