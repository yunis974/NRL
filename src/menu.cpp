#include "menu.hpp"

Menu::Menu(Transform transf, float spacing, bool horizontal)
{
    transform = transf;
    this->spacing = spacing;
    this->horizontal = horizontal;
}

Button* Menu::AddButton(std::unique_ptr<Button> button)
{
    if(button == nullptr)
    {
        return nullptr;
    }

    // place the new button right after the last one
    Position pos = {0, 0};
    if(!buttons.empty())
    {
        Button* last = buttons.back();
        if(horizontal)
        {
            pos.x = last->transform.position.x + last->transform.scale.x + spacing;
        }
        else
        {
            pos.y = last->transform.position.y + last->transform.scale.y + spacing;
        }
    }
    button->transform.position = pos;

    Button* added = button.get();
    AddChild(std::move(button));
    buttons.push_back(added);

    // the first button gets the focus
    added->SetFocused((int)buttons.size() - 1 == selected);
    return added;
}

void Menu::Clear()
{
    for(Button* button : buttons)
    {
        RemoveChild(button);
    }
    buttons.clear();
    selected = 0;
}

bool Menu::HandleEvent(const SDL_Event& event)
{
    if(!style.visible || buttons.empty())
    {
        return false;
    }

    if(event.type == SDL_EVENT_KEY_DOWN)
    {
        SDL_Keycode key = event.key.key;

        if((!horizontal && key == SDLK_DOWN) || (horizontal && key == SDLK_RIGHT))
        {
            SelectNext();
            return true;
        }
        if((!horizontal && key == SDLK_UP) || (horizontal && key == SDLK_LEFT))
        {
            SelectPrevious();
            return true;
        }
        // no key repeat for validate/back, holding the key must not trigger it again
        if(!event.key.repeat && (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE))
        {
            PressSelected();
            return true;
        }
        if(!event.key.repeat && (key == SDLK_ESCAPE || key == SDLK_BACKSPACE))
        {
            if(onBack) onBack();
            return true;
        }
    }

    if(event.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
    {
        Uint8 button = event.gbutton.button;

        if((!horizontal && button == SDL_GAMEPAD_BUTTON_DPAD_DOWN) || (horizontal && button == SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
        {
            SelectNext();
            return true;
        }
        if((!horizontal && button == SDL_GAMEPAD_BUTTON_DPAD_UP) || (horizontal && button == SDL_GAMEPAD_BUTTON_DPAD_LEFT))
        {
            SelectPrevious();
            return true;
        }
        if(button == SDL_GAMEPAD_BUTTON_SOUTH || button == SDL_GAMEPAD_BUTTON_START)
        {
            PressSelected();
            return true;
        }
        if(button == SDL_GAMEPAD_BUTTON_EAST)
        {
            if(onBack) onBack();
            return true;
        }
    }

    return false;
}

void Menu::Move(int direction)
{
    int count = (int)buttons.size();
    if(count == 0)
    {
        return;
    }

    int index = selected + direction;
    if(index < 0)
    {
        index = wrap ? count - 1 : 0;
    }
    if(index >= count)
    {
        index = wrap ? 0 : count - 1;
    }

    SetSelected(index);
}

void Menu::SelectNext()
{
    Move(1);
}

void Menu::SelectPrevious()
{
    Move(-1);
}

void Menu::SetSelected(int index)
{
    if(index < 0 || index >= (int)buttons.size())
    {
        return;
    }

    selected = index;
    for(int i = 0; i < (int)buttons.size(); i++)
    {
        buttons[i]->SetFocused(i == selected);
    }
}

int Menu::GetSelected() const
{
    return selected;
}

Button* Menu::GetSelectedButton()
{
    if(buttons.empty())
    {
        return nullptr;
    }
    return buttons[selected];
}

void Menu::PressSelected()
{
    Button* button = GetSelectedButton();
    if(button != nullptr)
    {
        button->Press();
    }
}
