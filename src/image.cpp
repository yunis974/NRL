#include "image.hpp"
#include <SDL3_image/SDL_image.h>

Image::Image(SDL_Renderer* rd, const std::string& path, Transform transf, Style stl)
{
    renderer = rd;
    transform = transf;
    style = stl;

    Load(path);
}

Image::~Image()
{
    if(texture != nullptr)
    {
        SDL_DestroyTexture(texture);
    }
}

bool Image::Load(const std::string& path)
{
    if(texture != nullptr)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }

    if(renderer == nullptr)
    {
        return false;
    }

    texture = IMG_LoadTexture(renderer, path.c_str());
    if(texture == nullptr)
    {
        SDL_Log("IMG_LoadTexture failed (%s): %s", path.c_str(), SDL_GetError());
        return false;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    return true;
}

bool Image::IsLoaded() const
{
    return texture != nullptr;
}

Scale Image::GetOriginalSize() const
{
    if(texture == nullptr)
    {
        return {0, 0};
    }

    return {(float)texture->w, (float)texture->h};
}

void Image::Draw()
{
    if(texture == nullptr)
    {
        return;
    }

    // work out the displayed size (see image.hpp)
    float w = transform.scale.x;
    float h = transform.scale.y;
    float originalW = (float)texture->w;
    float originalH = (float)texture->h;

    if(w <= 0.f && h <= 0.f)
    {
        w = originalW;
        h = originalH;
    }
    else if(w <= 0.f)
    {
        w = h * originalW / originalH;
    }
    else if(h <= 0.f)
    {
        h = w * originalH / originalW;
    }

    Position pos = GetGlobalPosition();
    SDL_FRect dst = {pos.x, pos.y, w, h};

    SDL_SetTextureColorMod(texture, style.color.r, style.color.g, style.color.b);
    SDL_SetTextureAlphaMod(texture, GetDrawAlpha());
    SDL_RenderTexture(renderer, texture, nullptr, &dst);
}
