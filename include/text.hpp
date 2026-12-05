#pragma once
#include "node.hpp"
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>

// Text rendered with SDL3_ttf into a texture.
// The texture is only recreated when the text or the font size changes.
// transform.scale is set to the size of the rendered text (read it to center the text).
// style.color is the text color (applied at draw time, no need to recreate the texture).
// TTF_Init() must be called before creating a Text.
class Text : public Node
{
public:
    Text(SDL_Renderer* rd, const std::string& txt, const std::string& fontPath, float size, Transform transf, Style stl);
    ~Text() override;

    void SetText(const std::string& newTxt);
    void SetColor(Color newColor);
    void SetSize(float newSize);

    const std::string& GetText() const;
    float GetSize() const;

    void Draw() override;

private:
    void UpdateTexture();

    SDL_Renderer* renderer = nullptr;
    TTF_Font* font = nullptr;
    SDL_Texture* texture = nullptr;
    std::string text;
    float fontSize = 0.f;
};
