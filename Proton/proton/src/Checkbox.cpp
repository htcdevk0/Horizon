#include "proton/Checkbox.h"
#include "proton/Input.h"
#include <iostream>

Checkbox::Checkbox(float size,
                   const Color &outerColor,
                   const Color &checkColor,
                   const std::string &text,
                   const std::string &fontPath,
                   float fontSize,
                   const Color &textColor)
    : outerBox(size, size, outerColor),
      checkMark(size * 0.8f, size * 0.8f, checkColor),
      label(text, fontPath, fontSize),
      isChecked(false),
      visible(true)
{

    outerBox.SetCornerRadius(15.0f);
    checkMark.SetCornerRadius(12.0f);
    checkMark.SetVisible(false);

    label.SetColor(textColor);

    Input::RegisterForHover(&outerBox);

    outerBox.OnMouseClick(Mouse::Left, [this]()
                          { this->Toggle(); });
}

void Checkbox::SetPosition(float x, float y)
{
    outerBox.SetPosition(x, y);
    checkMark.SetPosition(x, y);

    if (!label.GetText().empty())
    {
        label.SetPosition(x + outerBox.GetWidth() / 2.0f + 10.0f, y);
    }
}

void Checkbox::Move(float dx, float dy)
{
    outerBox.Move(dx, dy);
    checkMark.Move(dx, dy);
    label.Move(dx, dy);
}

void Checkbox::Draw(Window *specificWindow)
{
    if (!visible)
        return;

    outerBox.Draw(specificWindow);
    if (isChecked)
    {
        checkMark.Draw(specificWindow);
    }
    if (!label.GetText().empty())
    {
        label.Draw(specificWindow);
    }
}

void Checkbox::SetChecked(bool checked)
{
    if (isChecked != checked)
    {
        isChecked = checked;
        checkMark.SetVisible(checked);

        if (onCheckedCallback)
        {
            onCheckedCallback(isChecked);
        }

        if (isChecked && onCheckedSound)
        {
            onCheckedSound();
        }
        else if (!isChecked && onUncheckedSound)
        {
            onUncheckedSound();
        }
    }
}

bool Checkbox::IsChecked() const
{
    return isChecked;
}

void Checkbox::Toggle()
{
    SetChecked(!isChecked);
}

void Checkbox::SetSize(float size)
{
    outerBox.SetSize(size, size);
    checkMark.SetSize(size * 0.8f, size * 0.8f);
    updateVisuals();
}

void Checkbox::SetOuterColor(const Color &color)
{
    outerBox.SetColor(color);
}

void Checkbox::SetCheckColor(const Color &color)
{
    checkMark.SetColor(color);
}

void Checkbox::SetText(const std::string &text)
{
    label.SetText(text);
    updateVisuals();
}

void Checkbox::SetTextColor(const Color &color)
{
    label.SetColor(color);
}

void Checkbox::SetCornerRadius(float radius)
{
    outerBox.SetCornerRadius(radius);
    checkMark.SetCornerRadius(radius * 0.8f);
}

void Checkbox::SetVisible(bool visible)
{
    this->visible = visible;
    outerBox.SetVisible(visible);
    checkMark.SetVisible(visible && isChecked);
    label.SetVisible(visible);
}

void Checkbox::OnChecked(std::function<void(bool)> callback)
{
    onCheckedCallback = callback;
}

float Checkbox::GetX() const
{
    return outerBox.GetX();
}

float Checkbox::GetY() const
{
    return outerBox.GetY();
}

float Checkbox::GetWidth() const
{
    float textWidth = label.GetText().empty() ? 0 : label.GetWidth() + 10.0f;
    return outerBox.GetWidth() + textWidth;
}

float Checkbox::GetHeight() const
{
    return outerBox.GetHeight();
}

const std::string &Checkbox::GetText() const
{
    return label.GetText();
}

void Checkbox::ProcessClick(float mouseX, float mouseY)
{
    if (outerBox.IsMouseOver(mouseX, mouseY))
    {
        Toggle();
    }
}

void Checkbox::updateVisuals()
{
    float x = outerBox.GetX();
    float y = outerBox.GetY();

    checkMark.SetPosition(x, y);

    if (!label.GetText().empty())
    {
        label.SetPosition(x + outerBox.GetWidth() / 2.0f + 10.0f, y);
    }
}