#include "line.hpp"
#include <cmath>

Line::Line(SDL_Renderer* rd, Position start, Position end, Style stl, float thickness)
{
    renderer = rd;
    style = stl;
    this->thickness = thickness;
    SetPoints(start, end);
}

void Line::SetPoints(Position start, Position end)
{
    transform.position = start;
    delta = {end.x - start.x, end.y - start.y};
}

void Line::Draw()
{
    Position a = GetGlobalPosition();
    Position b = {a.x + delta.x, a.y + delta.y};
    uint8_t alpha = GetDrawAlpha();

    if(thickness <= 1.f)
    {
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(renderer, style.color.r, style.color.g, style.color.b, alpha);
        SDL_RenderLine(renderer, a.x, a.y, b.x, b.y);
        return;
    }

    // thick line: a quad made of 2 triangles around the line
    float length = std::sqrt(delta.x * delta.x + delta.y * delta.y);
    if(length <= 0.f)
    {
        return;
    }

    // normal of the line (perpendicular), scaled to half the thickness
    float nx = -delta.y / length * thickness / 2.f;
    float ny = delta.x / length * thickness / 2.f;

    SDL_FColor color = {style.color.r / 255.f, style.color.g / 255.f, style.color.b / 255.f, alpha / 255.f};
    SDL_Vertex v[4];
    v[0] = {{a.x + nx, a.y + ny}, color, {0, 0}};
    v[1] = {{a.x - nx, a.y - ny}, color, {0, 0}};
    v[2] = {{b.x - nx, b.y - ny}, color, {0, 0}};
    v[3] = {{b.x + nx, b.y + ny}, color, {0, 0}};
    int indices[6] = {0, 1, 2, 0, 2, 3};

    SDL_RenderGeometry(renderer, nullptr, v, 4, indices, 6);
}
