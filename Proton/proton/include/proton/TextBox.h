#ifndef PROTON_TEXTBOX_H
#define PROTON_TEXTBOX_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Frame.h"
#include "Label.h"

#include <string>
#include <functional>

class PROTON_API TextBox
{
private:
    Frame background;
    Label textDisplay;
    Label cursor;

    std::string text;
    std::string placeholder;

    size_t cursorPosition;
    bool hasFocus;
    bool visible;
    bool cursorVisible;
    float cursorBlinkTime;

    std::function<void(const std::string &)> onTextChanged;
    std::function<void()> onEnterPressed;
    std::function<void()> onFocusGained;
    std::function<void()> onFocusLost;

    float keyPressTime[256];
    bool keyWasPressed[256];

    const float KEY_REPEAT_DELAY = 0.5f;
    const float KEY_REPEAT_RATE = 0.05f;

public:
    TextBox(
        float width,
        float height,
        const Color &bgColor = Color(0.95f, 0.95f, 0.95f, 1.0f),
        const Color &textColor = Color(0.1f, 0.1f, 0.1f, 1.0f),
        const Color &placeholderColor = Color(0.6f, 0.6f, 0.6f, 1.0f),
        const Color &cursorColor = Color(0.2f, 0.5f, 0.8f, 1.0f),
        const std::string &placeholderText = "Digite aqui...",
        const std::string &fontPath = "arial.ttf",
        float fontSize = 24.0f);

    void SetPosition(float x, float y);
    void Move(float dx, float dy);
    void Draw(Window *specificWindow = nullptr);

    void SetText(const std::string &newText);
    const std::string &GetText() const;
    void Clear();

    void SetPlaceholder(const std::string &placeholder);
    const std::string &GetPlaceholder() const;

    void SetFocus(bool focus);
    bool HasFocus() const;

    void SetSize(float width, float height);
    void SetBackgroundColor(const Color &color);
    void SetTextColor(const Color &color);
    void SetPlaceholderColor(const Color &color);
    void SetCursorColor(const Color &color);
    void SetCornerRadius(float radius);
    void SetVisible(bool visible);
    void SetFontSize(float size);

    void OnTextChanged(std::function<void(const std::string &)> callback);
    void OnEnterPressed(std::function<void()> callback);
    void OnFocusGained(std::function<void()> callback);
    void OnFocusLost(std::function<void()> callback);

    void ProcessInput();

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;

    bool IsMouseOver(float mouseX, float mouseY) const;

private:
    void updateDisplay();
    void updateCursor();
    void insertChar(char c);
    void deleteChar(bool backspace = true);
    void moveCursor(int direction);
};

#endif
