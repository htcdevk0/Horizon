#ifndef PROTON_FRAME_H
#define PROTON_FRAME_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Window.h"
#include "Color.h"
#include "Mouse.h"

#include <functional>
#include <vector>
#include <initializer_list>

enum class Key;
class Input;

class PROTON_API Frame
{
private:
    float x, y;
    float width, height;
    float scaleX, scaleY;

    Window *linkedWindow;
    Color color;

    std::vector<std::function<void()>> onClickCallbacks[8];

    unsigned int shaderProgram;
    unsigned int VAO, VBO, EBO;

    std::function<void()> onHoverEnterCallback;
    std::function<void()> onHoverExitCallback;

    bool isHovered;
    bool wasHoveredLastFrame;
    bool visible;

    int zIndex;
    float cornerRadius;

public:
    Frame(float w, float h, const Color &col);
    ~Frame();

    void SetPosition(float newX, float newY);
    void SetScale(float sx, float sy);
    void SetSize(float w, float h);
    void Move(float dx, float dy);

    void SetColor(const Color &col);

    void Draw(Window *specificWindow = nullptr);

    void LinkWindow(Window &window);
    void UnlinkWindow();
    Window *GetLinkedWindow() const;

    void OnMouseClick(Mouse button, std::function<void()> callback);
    void RemoveMouseClick(Mouse button);
    void ClearMouseCallbacks();
    void CheckMouseClick(float mouseX, float mouseY, Mouse button);

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;
    const Color &GetColor() const;

    bool CheckHoverAndNotify(float mouseX, float mouseY);
    void OnMouseHover(std::function<void()> callback);
    void OnHoverEnter(std::function<void()> callback);
    void OnHoverExit(std::function<void()> callback);
    void ClearHoverCallbacks();

    bool IsHovered() const;
    void SetHovered(bool hovered);
    bool IsMouseOver(float mouseX, float mouseY) const;

    void SetVisible(bool isVisible);
    bool IsVisible() const;

    void SetCornerRadius(float radius);
    float GetCornerRadius() const;

    void JumpSupport(
        std::initializer_list<Key> keys,
        float jumpHeight = 15.0f);

    void UpdateJumpSupport();
    bool IsJumping() const;
};

#endif
