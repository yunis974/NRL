#include "text.hpp"

Text::Text(SDL_Renderer* rd, const std::string& txt, const std::string& fontPath, float size, Transform transf, Style stl)
{
    renderer = rd;
    text = txt;
    fontSize = size;
    transform = transf;
    style = stl;

    font = TTF_OpenFont(fontPath.c_str(), fontSize);
    if(font == nullptr)
    {
        SDL_Log("TTF_OpenFont failed (%s): %s", fontPath.c_str(), SDL_GetError());
    }

    UpdateTexture();
}

Text::~Text()
{
    if(texture != nullptr)
    {
        SDL_DestroyTexture(texture);
    }

    if(font != nullptr)
    {
        TTF_CloseFont(font);
    }
}

void Text::SetText(const std::string& newTxt)
{
    if(newTxt == text)
    {
        return;
    }

    text = newTxt;
    UpdateTexture();
}

void Text::SetColor(Color newColor)
{
    // the texture is rendered in white and tinted when drawn, nothing to recreate
    style.color = newColor;
}

void Text::SetSize(float newSize)
{
    if(newSize == fontSize || font == nullptr)
    {
        return;
    }

    fontSize = newSize;
    TTF_SetFontSize(font, fontSize);
    UpdateTexture();
}

const std::string& Text::GetText() const
{
    return text;
}

float Text::GetSize() const
{
    return fontSize;
}

void Text::UpdateTexture()
{
    if(texture != nullptr)
    {
        SDL_DestroyTexture(texture);
        texture = nullptr;
    }
    transform.scale = {0, 0};

    if(font == nullptr || renderer == nullptr || text.empty())
    {
        return;
    }

    // rendered in white, the real color is applied with SDL_SetTextureColorMod in Draw()
    SDL_Color white = {255, 255, 255, 255};
    SDL_Surface* surf = TTF_RenderText_Blended(font, text.c_str(), text.size(), white);
    if(surf == nullptr)
    {
        SDL_Log("TTF_RenderText_Blended failed: %s", SDL_GetError());
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, surf);
    SDL_DestroySurface(surf);

    if(texture == nullptr)
    {
        SDL_Log("SDL_CreateTextureFromSurface failed: %s", SDL_GetError());
        return;
    }

    SDL_SetTextureBlendMode(texture, SDL_BLENDMODE_BLEND);
    transform.scale = {(float)texture->w, (float)texture->h};
}

void Text::Draw()
{
    if(texture == nullptr)
    {
        return;
    }

    Position pos = GetGlobalPosition();
    SDL_FRect dst = {pos.x, pos.y, (float)texture->w, (float)texture->h};

    SDL_SetTextureColorMod(texture, style.color.r, style.color.g, style.color.b);
    SDL_SetTextureAlphaMod(texture, GetDrawAlpha());
    SDL_RenderTexture(renderer, texture, nullptr, &dst);
}
