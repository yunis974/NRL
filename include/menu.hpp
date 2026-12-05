#pragma once
#include "node.hpp"
#include "button.hpp"
#include <SDL3/SDL.h>
#include <functional>
#include <memory>
#include <vector>

// List of buttons navigable with the keyboard or a gamepad.
// The buttons are placed one after the other (vertical, or horizontal),
// separated by "spacing" pixels. Exactly one button has the focus.
//
// Controls:
//   up / down (left / right if horizontal) : keyboard arrows, gamepad d-pad
//   validate : Enter, Space, gamepad A (south button) or Start
//   back     : Escape, Backspace, gamepad B (east button) -> calls onBack
//
// An invisible menu ignores the events.
class Menu : public Node
{
public:
    Menu(Transform transf, float spacing, bool horizontal = false);

    float spacing = 0.f;
    bool horizontal = false;
    bool wrap = true;  // going down on the last button goes back to the first one

    // action when "back" is pressed (can be empty)
    std::function<void()> onBack;

    // takes ownership of the button, places it after the previous one
    Button* AddButton(std::unique_ptr<Button> button);
    // removes and destroys all the buttons
    void Clear();

    // returns true if the event was used by the menu
    bool HandleEvent(const SDL_Event& event);

    void SelectNext();
    void SelectPrevious();
    void SetSelected(int index);
    int GetSelected() const;
    // nullptr if the menu is empty
    Button* GetSelectedButton();
    void PressSelected();

private:
    void Move(int direction);

    std::vector<Button*> buttons;  // the buttons are owned by "children"
    int selected = 0;
};
