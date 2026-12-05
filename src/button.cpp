#include "button.hpp"

Button::Button(SDL_Renderer* rd, const std::string& txt, const std::string& fontPath, float fontSize, Transform transf, Style stl)
{
    transform = transf;
    style = stl;

    // the background and the text are children of the button,
    // their positions are relative to it
    std::unique_ptr<Rect> rect = std::make_unique<Rect>(rd, Transform{}, Style{});
    rect->radius = 12.f;
    background = rect.get();
    AddChild(std::move(rect));

    std::unique_ptr<Text> text = std::make_unique<Text>(rd, txt, fontPath, fontSize, Transform{}, Style{});
    label = text.get();
    AddChild(std::move(text));
}

void Button::SetFocused(bool newFocused)
{
    focused = newFocused;
}

bool Button::IsFocused() const
{
    return focused;
}

void Button::Press()
{
    if(onPress)
    {
        onPress();
    }
}

void Button::SetLabel(const std::string& newLabel)
{
    label->SetText(newLabel);
}

Rect* Button::GetBackground()
{
    return background;
}

Text* Button::GetLabel()
{
    return label;
}

void Button::Draw()
{
    // the button draws nothing itself, it only updates its children
    // (they are drawn right after this, by Node::Render)
    background->transform.scale = transform.scale;
    background->style.color = focused ? focusColor : style.color;

    label->style.color = focused ? focusTextColor : textColor;
    label->transform.position.x = (transform.scale.x - label->transform.scale.x) / 2.f;
    label->transform.position.y = (transform.scale.y - label->transform.scale.y) / 2.f;
}
