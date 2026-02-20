#include "proton/TextBox.h"
#include "proton/Input.h"
#include <iostream>
#include <algorithm>

TextBox::TextBox(float width, float height,
                 const Color &bgColor,
                 const Color &textColor,
                 const Color &placeholderColor,
                 const Color &cursorColor,
                 const std::string &placeholderText,
                 const std::string &fontPath,
                 float fontSize)
    : background(width, height, bgColor),
      textDisplay("", fontPath, fontSize),
      cursor("|", fontPath, fontSize),
      placeholder(placeholderText),
      cursorPosition(0),
      hasFocus(false),
      visible(true),
      cursorVisible(true),
      cursorBlinkTime(0.0f)
{

    textDisplay.SetColor(textColor);
    cursor.SetColor(cursorColor);

    cursor.SetVisible(false);

    background.SetPosition(0, 0);
    textDisplay.SetPosition(0, 0);
    cursor.SetPosition(0, 0);
}

void TextBox::SetPosition(float x, float y)
{
    background.SetPosition(x, y);

    float textX = x - background.GetWidth() / 2.0f + 10.0f;
    float textY = y;

    float verticalOffset = textDisplay.GetHeight() / 4.0f;

    textDisplay.SetPosition(textX, y - verticalOffset);
    updateCursor();
}

void TextBox::Move(float dx, float dy)
{
    background.Move(dx, dy);
    textDisplay.Move(dx, dy);
    cursor.Move(dx, dy);
}

void TextBox::Draw(Window *specificWindow)
{
    if (!visible)
        return;

    background.Draw(specificWindow);

    if (text.empty() && !hasFocus)
    {
        static Label placeholderDisplay(placeholder, textDisplay.GetText(),
                                        textDisplay.GetFontSize());
        placeholderDisplay.SetColor(Color(0.6f, 0.6f, 0.6f, 1.0f));
        placeholderDisplay.SetPosition(textDisplay.GetX(), textDisplay.GetY());
        placeholderDisplay.Draw(specificWindow);
    }
    else
    {
        textDisplay.Draw(specificWindow);
    }

    if (hasFocus && cursorVisible)
    {
        cursor.Draw(specificWindow);
    }
}

void TextBox::SetText(const std::string &newText)
{
    if (text != newText)
    {
        text = newText;
        cursorPosition = text.length();
        updateDisplay();

        if (onTextChanged)
        {
            onTextChanged(text);
        }
    }
}

const std::string &TextBox::GetText() const
{
    return text;
}

void TextBox::Clear()
{
    SetText("");
}

void TextBox::SetPlaceholder(const std::string &placeholderText)
{
    placeholder = placeholderText;
}

const std::string &TextBox::GetPlaceholder() const
{
    return placeholder;
}

void TextBox::SetFocus(bool focus)
{
    if (hasFocus != focus)
    {
        hasFocus = focus;
        cursor.SetVisible(focus);

        if (focus && onFocusGained)
        {
            onFocusGained();
        }
        else if (!focus && onFocusLost)
        {
            onFocusLost();
        }
    }
}

bool TextBox::HasFocus() const
{
    return hasFocus;
}

void TextBox::SetSize(float width, float height)
{
    background.SetSize(width, height);
    updateDisplay();
}

void TextBox::SetBackgroundColor(const Color &color)
{
    background.SetColor(color);
}

void TextBox::SetTextColor(const Color &color)
{
    textDisplay.SetColor(color);
}

void TextBox::SetPlaceholderColor(const Color &color)
{
}

void TextBox::SetCursorColor(const Color &color)
{
    cursor.SetColor(color);
}

void TextBox::SetCornerRadius(float radius)
{
    background.SetCornerRadius(radius);
}

void TextBox::SetVisible(bool isVisible)
{
    visible = isVisible;
    background.SetVisible(isVisible);
    textDisplay.SetVisible(isVisible);
    cursor.SetVisible(isVisible && hasFocus);
}

void TextBox::SetFontSize(float size)
{
    textDisplay.SetFontSize(size);
    cursor.SetFontSize(size);
    updateDisplay();
}

void TextBox::OnTextChanged(std::function<void(const std::string &)> callback)
{
    onTextChanged = callback;
}

void TextBox::OnEnterPressed(std::function<void()> callback)
{
    onEnterPressed = callback;
}

void TextBox::OnFocusGained(std::function<void()> callback)
{
    onFocusGained = callback;
}

void TextBox::OnFocusLost(std::function<void()> callback)
{
    onFocusLost = callback;
}

void TextBox::ProcessInput()
{
    static float lastTime = 0.0f;
    float currentTime = glfwGetTime();

    if (hasFocus && currentTime - lastTime > 0.5f)
    {
        cursorVisible = !cursorVisible;
        lastTime = currentTime;
    }

    if (!hasFocus)
        return;

    float deltaTime = 1.0f / 60.0f;

    for (int keyCode = static_cast<int>(Key::A); keyCode <= static_cast<int>(Key::Z); ++keyCode)
    {
        Key key = static_cast<Key>(keyCode);
        bool isPressed = Input::KeyPressed(key);
        int index = keyCode;

        if (isPressed)
        {
            if (!keyWasPressed[index])
            {

                char c = 'a' + (keyCode - static_cast<int>(Key::A));
                if (Input::KeyPressed(Key::LeftShift) || Input::KeyPressed(Key::RightShift))
                {
                    c = toupper(c);
                }
                insertChar(c);
                keyPressTime[index] = currentTime;
                keyWasPressed[index] = true;
            }
            else if (currentTime - keyPressTime[index] > KEY_REPEAT_DELAY)
            {

                if (currentTime - keyPressTime[index] > KEY_REPEAT_RATE)
                {
                    char c = 'a' + (keyCode - static_cast<int>(Key::A));
                    if (Input::KeyPressed(Key::LeftShift) || Input::KeyPressed(Key::RightShift))
                    {
                        c = toupper(c);
                    }
                    insertChar(c);
                    keyPressTime[index] = currentTime;
                }
            }
        }
        else
        {
            keyWasPressed[index] = false;
        }
    }

    static float backspaceLastTime = 0;
    if (Input::KeyPressed(Key::Backspace))
    {
        if (currentTime - backspaceLastTime > KEY_REPEAT_DELAY || backspaceLastTime == 0)
        {
            deleteChar(true);
            backspaceLastTime = currentTime;
        }
    }
    else
    {
        backspaceLastTime = 0;
    }

    if (Input::KeyPressed(Key::Delete))
    {
        deleteChar(false);
    }

    if (Input::KeyPressed(Key::Enter))
    {
        if (onEnterPressed)
        {
            onEnterPressed();
        }
    }

    if (Input::KeyPressed(Key::Left))
    {
        moveCursor(-1);
    }
    if (Input::KeyPressed(Key::Right))
    {
        moveCursor(1);
    }
}

float TextBox::GetX() const
{
    return background.GetX();
}

float TextBox::GetY() const
{
    return background.GetY();
}

float TextBox::GetWidth() const
{
    return background.GetWidth();
}

float TextBox::GetHeight() const
{
    return background.GetHeight();
}

bool TextBox::IsMouseOver(float mouseX, float mouseY) const
{
    return background.IsMouseOver(mouseX, mouseY);
}

void TextBox::updateDisplay()
{
    textDisplay.SetText(text);
    updateCursor();
}

void TextBox::updateCursor()
{

    float cursorX = textDisplay.GetX() + textDisplay.GetWidth() + 2.0f;
    if (cursorPosition < text.length())
    {

        cursorX = textDisplay.GetX() + (cursorPosition * textDisplay.GetFontSize() * 0.6f);
    }

    cursor.SetPosition(cursorX, textDisplay.GetY());
}

void TextBox::insertChar(char c)
{

    float textWidth = textDisplay.GetWidth() + textDisplay.GetFontSize() * 0.6f;
    float containerWidth = background.GetWidth() - 20.0f;

    if (textWidth > containerWidth)
    {
        return;
    }

    if (cursorPosition <= text.length())
    {
        text.insert(cursorPosition, 1, c);
        cursorPosition++;
        updateDisplay();

        if (onTextChanged)
        {
            onTextChanged(text);
        }
    }
}

void TextBox::deleteChar(bool backspace)
{
    if (backspace && cursorPosition > 0)
    {
        text.erase(cursorPosition - 1, 1);
        cursorPosition--;
    }
    else if (!backspace && cursorPosition < text.length())
    {
        text.erase(cursorPosition, 1);
    }

    updateDisplay();

    if (onTextChanged)
    {
        onTextChanged(text);
    }
}

void TextBox::moveCursor(int direction)
{
    if (direction < 0 && cursorPosition > 0)
    {
        cursorPosition--;
    }
    else if (direction > 0 && cursorPosition < text.length())
    {
        cursorPosition++;
    }
    updateCursor();
}