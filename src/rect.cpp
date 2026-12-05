#include "rect.hpp"
#include <cmath>

Rect::Rect(SDL_Renderer* rd, Transform transf, Style stl, bool filled)
{
    renderer = rd;
    transform = transf;
    style = stl;
    this->filled = filled;
}

// How far from the left/right edge a row starts, because of the rounded corners.
// rowY is the middle of the row, measured from the top of the shape.
static float CornerInset(float rowY, float height, float r)
{
    float dy = 0.f;
    if(rowY < r)
    {
        dy = r - rowY;
    }
    else if(rowY > height - r)
    {
        dy = rowY - (height - r);
    }
    else
    {
        return 0.f;
    }

    float inside = r * r - dy * dy;
    if(inside < 0.f) inside = 0.f;
    return r - std::sqrt(inside);
}

void Rect::Draw()
{
    float w = transform.scale.x;
    float h = transform.scale.y;
    if(w <= 0.f || h <= 0.f)
    {
        return;
    }

    Position pos = GetGlobalPosition();
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, style.color.r, style.color.g, style.color.b, GetDrawAlpha());

    float t = thickness;
    if(t < 1.f) t = 1.f;

    // radius can't be bigger than half the smallest side
    float r = radius;
    if(r > w / 2.f) r = w / 2.f;
    if(r > h / 2.f) r = h / 2.f;

    // simple case: square corners
    if(r <= 0.f)
    {
        if(filled)
        {
            SDL_FRect rect = {pos.x, pos.y, w, h};
            SDL_RenderFillRect(renderer, &rect);
        }
        else
        {
            // 4 bands: top, bottom, left, right
            SDL_FRect sides[4] = {
                {pos.x, pos.y, w, t},
                {pos.x, pos.y + h - t, w, t},
                {pos.x, pos.y + t, t, h - 2 * t},
                {pos.x + w - t, pos.y + t, t, h - 2 * t},
            };
            SDL_RenderFillRects(renderer, sides, 4);
        }
        return;
    }

    // rounded corners: draw the shape one row of pixels at a time
    for(float y = 0.f; y < h; y += 1.f)
    {
        float rowY = y + 0.5f;
        float outer = CornerInset(rowY, h, r);

        // inner shape of the outline: the rectangle shrunk by the thickness
        bool hasInner = !filled && rowY > t && rowY < h - t;

        if(!hasInner)
        {
            SDL_FRect row = {pos.x + outer, pos.y + y, w - 2 * outer, 1.f};
            SDL_RenderFillRect(renderer, &row);
        }
        else
        {
            float innerR = r - t;
            if(innerR < 0.f) innerR = 0.f;
            float inner = t + CornerInset(rowY - t, h - 2 * t, innerR);

            SDL_FRect left = {pos.x + outer, pos.y + y, inner - outer, 1.f};
            SDL_FRect right = {pos.x + w - inner, pos.y + y, inner - outer, 1.f};
            SDL_RenderFillRect(renderer, &left);
            SDL_RenderFillRect(renderer, &right);
        }
    }
}
