#include "circle.hpp"
#include <cmath>

Circle::Circle(SDL_Renderer* rd, Position center, float radius, Style stl, bool filled)
{
    renderer = rd;
    transform.position = center;
    style = stl;
    this->radius = radius;
    this->filled = filled;
}

void Circle::Draw()
{
    if(radius <= 0.f)
    {
        return;
    }

    Position c = GetGlobalPosition();
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, style.color.r, style.color.g, style.color.b, GetDrawAlpha());

    float innerRadius = radius - thickness;
    if(innerRadius < 0.f) innerRadius = 0.f;

    // draw the circle one row of pixels at a time, from top to bottom
    for(float y = -radius; y < radius; y += 1.f)
    {
        float dy = y + 0.5f;  // middle of the row
        float outer = std::sqrt(std::fmax(0.f, radius * radius - dy * dy));

        if(filled || std::fabs(dy) >= innerRadius)
        {
            // full row
            SDL_FRect row = {c.x - outer, c.y + y, outer * 2.f, 1.f};
            SDL_RenderFillRect(renderer, &row);
        }
        else
        {
            // ring: only the left and right parts of the row
            float inner = std::sqrt(std::fmax(0.f, innerRadius * innerRadius - dy * dy));
            SDL_FRect left = {c.x - outer, c.y + y, outer - inner, 1.f};
            SDL_FRect right = {c.x + inner, c.y + y, outer - inner, 1.f};
            SDL_RenderFillRect(renderer, &left);
            SDL_RenderFillRect(renderer, &right);
        }
    }
}
