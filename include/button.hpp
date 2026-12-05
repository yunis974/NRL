#pragma once
#include "node.hpp"
#include "rect.hpp"
#include "text.hpp"
#include <SDL3/SDL.h>
#include <functional>
#include <string>

// Selectable button: a rounded rectangle with a centered text.
// It changes color when it has the focus, and calls onPress when it's validated.
// style.color is the background color when NOT focused.
class Button : public Node
{
public:
    Button(SDL_Renderer* rd, const std::string& txt, const std::string& fontPath, float fontSize, Transform transf, Style stl);

    // action executed when the button is validated (can be empty)
    std::function<void()> onPress;

    Color focusColor = {230, 230, 240, 255};     // background when focused
    Color textColor = {230, 230, 240, 255};      // text when not focused
    Color focusTextColor = {20, 20, 40, 255};    // text when focused

    void SetFocused(bool newFocused);
    bool IsFocused() const;
    // calls onPress if it's set
    void Press();

    void SetLabel(const std::string& newLabel);
    Rect* GetBackground();
    Text* GetLabel();

    void Draw() override;

private:
    bool focused = false;
    Rect* background = nullptr;  // child, owned by this node
    Text* label = nullptr;       // child, owned by this node
};
