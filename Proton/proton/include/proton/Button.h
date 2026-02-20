#ifndef PROTON_BUTTON_H
#define PROTON_BUTTON_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Frame.h"
#include "Label.h"
#include "Color.h"
#include "Mouse.h"
#include "Window.h"

#include <functional>
#include <vector>
#include <string>
#include <utility>

class PROTON_API Button
{
private:
    Frame frame;
    Label label;

    std::vector<std::function<void()>> onClickCallbacks[8];

    std::function<void()> onHoverEnterCallback;
    std::function<void()> onHoverExitCallback;

    bool isHovered;
    bool wasHoveredLastFrame;
    bool visible;

public:
    Button(
        float width,
        float height,
        const Color &frameColor,
        const std::string &text,
        const std::string &fontPath,
        float fontSize = 24.0f,
        const Color &textColor = Color(1, 1, 1, 1));

    void SetPosition(float newX, float newY);
    void Move(float dx, float dy);
    void Draw(Window *specificWindow = nullptr);

    void SetSize(float width, float height);
    void SetFrameColor(const Color &color);
    void SetTextColor(const Color &color);
    void SetText(const std::string &newText);
    void SetFontSize(float size);

    void OnMouseClick(Mouse button, std::function<void()> callback);
    void RemoveMouseClick(Mouse button);
    void ClearCallbacks();

    bool IsMouseOver(float mouseX, float mouseY) const;

    void LinkWindow(Window &window);
    void UnlinkWindow();
    Window *GetLinkedWindow() const;

    void CheckMouseClick(float mouseX, float mouseY, Mouse button);

    bool IsHovered() const;
    bool CheckHoverAndNotify(float mouseX, float mouseY);

    void OnHoverEnter(std::function<void()> callback);
    void OnHoverExit(std::function<void()> callback);

    void SetVisible(bool isVisible);
    bool IsVisible() const;

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;
    const std::string &GetText() const;
    const Color &GetFrameColor() const;
    const Color &GetTextColor() const;
};

#endif
