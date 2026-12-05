#pragma once
#include <cstdint>

struct Position
{
    float x = 0.f;
    float y = 0.f;
};


struct Scale
{
    float x = 0.f;
    float y = 0.f;
};


// position is relative to the parent node, scale is the size in pixels
struct Transform
{
    struct Position position;
    struct Scale scale;

};


struct Color
{
    uint8_t r = 255;
    uint8_t g = 255;
    uint8_t b = 255;
    uint8_t a = 255;
};


struct Style
{
    struct Color color;
    float opacity = 1.f;  // 0 = invisible, 1 = opaque (multiplied by the parents opacity)
    bool visible = true;  // an invisible node doesn't draw its children either
};
