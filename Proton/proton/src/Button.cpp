#include "proton/Button.h"
#include "proton/Window.h"
#include "proton/Input.h"
#include "proton/Color.h"
#include <iostream>

Button::Button(float width, float height, const Color &frameColor,
               const std::string &text, const std::string &fontPath,
               float fontSize, const Color &textColor)
    : frame(width, height, frameColor),
      label(text, fontPath, fontSize),
      isHovered(false), visible(true)
{

    label.SetColor(textColor);

    Input::RegisterButtonForMouse(this);
    Input::RegisterForHover(this);
}

void Button::SetPosition(float newX, float newY)
{
    frame.SetPosition(newX, newY);

    float textX =
        newX - (label.GetWidth() / 2.0f);

    float textY =
        newY - (label.GetHeight() / 2.0f);

    label.SetPosition(textX, textY);
}

void Button::Move(float dx, float dy)
{
    frame.Move(dx, dy);
    label.Move(dx, dy);
}

void Button::Draw(Window *specificWindow)
{
    if (!visible)
        return;
    frame.Draw(specificWindow);
    label.Draw(specificWindow);
}

void Button::SetSize(float width, float height)
{
    frame.SetSize(width, height);

    float textX =
        frame.GetX() - (label.GetWidth() / 2.0f);

    float textY =
        frame.GetY() - (label.GetHeight() / 2.0f);

    label.SetPosition(textX, textY);
}

void Button::SetFrameColor(const Color &color)
{
    frame.SetColor(color);
}

void Button::SetTextColor(const Color &color)
{
    label.SetColor(color);
}

void Button::SetText(const std::string &newText)
{
    label.SetText(newText);
}

void Button::SetFontSize(float size)
{
    label.SetFontSize(size);
}

void Button::OnMouseClick(Mouse button, std::function<void()> callback)
{
    int buttonIndex = static_cast<int>(button);
    if (buttonIndex >= 0 && buttonIndex < 8)
    {
        onClickCallbacks[buttonIndex].push_back(callback);
    }
}

void Button::RemoveMouseClick(Mouse button)
{
    int buttonIndex = static_cast<int>(button);
    if (buttonIndex >= 0 && buttonIndex < 8)
    {
        onClickCallbacks[buttonIndex].clear();
    }
}

void Button::ClearCallbacks()
{
    for (int i = 0; i < 8; i++)
    {
        onClickCallbacks[i].clear();
    }
}

bool Button::IsMouseOver(float mouseX, float mouseY) const
{
    return frame.IsMouseOver(mouseX, mouseY);
}

void Button::LinkWindow(Window &window)
{
    frame.LinkWindow(window);
    label.LinkWindow(window);
}

void Button::UnlinkWindow()
{
    frame.UnlinkWindow();
    label.UnlinkWindow();
}

Window *Button::GetLinkedWindow() const
{
    return frame.GetLinkedWindow();
}

void Button::CheckMouseClick(float mouseX, float mouseY, Mouse button)
{
    if (IsMouseOver(mouseX, mouseY))
    {
        int buttonIndex = static_cast<int>(button);
        if (buttonIndex >= 0 && buttonIndex < 8)
        {
            for (auto &callback : onClickCallbacks[buttonIndex])
            {
                if (callback)
                    callback();
            }
        }
    }
}

bool Button::IsHovered() const
{
    return isHovered;
}

bool Button::CheckHoverAndNotify(float mouseX, float mouseY)
{
    bool isHoveredNow = IsMouseOver(mouseX, mouseY);

    if (isHoveredNow && !wasHoveredLastFrame)
    {
        if (onHoverEnterCallback)
            onHoverEnterCallback();
        wasHoveredLastFrame = true;
        return true;
    }
    else if (!isHoveredNow && wasHoveredLastFrame)
    {
        if (onHoverExitCallback)
            onHoverExitCallback();
        wasHoveredLastFrame = false;
        return true;
    }

    wasHoveredLastFrame = isHoveredNow;
    return false;
}

void Button::OnHoverEnter(std::function<void()> callback)
{
    onHoverEnterCallback = callback;
}

void Button::OnHoverExit(std::function<void()> callback)
{
    onHoverExitCallback = callback;
}

void Button::SetVisible(bool isVisible)
{
    visible = isVisible;
    frame.SetVisible(isVisible);
    label.SetVisible(isVisible);
}

bool Button::IsVisible() const
{
    return visible;
}

float Button::GetX() const { return frame.GetX(); }
float Button::GetY() const { return frame.GetY(); }
float Button::GetWidth() const { return frame.GetWidth(); }
float Button::GetHeight() const { return frame.GetHeight(); }
const std::string &Button::GetText() const { return label.GetText(); }
const Color &Button::GetFrameColor() const { return frame.GetColor(); }
const Color &Button::GetTextColor() const { return label.GetColor(); }