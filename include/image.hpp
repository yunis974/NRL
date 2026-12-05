#pragma once
#include "node.hpp"
#include <SDL3/SDL.h>
#include <string>

// Image (PNG, JPG...) loaded with SDL3_image.
// transform.scale is the displayed size:
//   - {0, 0}      -> original size of the image
//   - only x or y -> the other one is computed to keep the aspect ratio
// style.color tints the image (white = no tint), style.opacity fades it.
class Image : public Node
{
public:
    Image(SDL_Renderer* rd, const std::string& path, Transform transf, Style stl);
    ~Image() override;

    // replaces the current image, returns false if loading failed
    bool Load(const std::string& path);
    bool IsLoaded() const;
    // original size of the image in pixels
    Scale GetOriginalSize() const;

    void Draw() override;

private:
    SDL_Renderer* renderer = nullptr;
    SDL_Texture* texture = nullptr;
};
