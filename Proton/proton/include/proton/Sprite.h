#ifndef PROTON_SPRITE_H
#define PROTON_SPRITE_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include <string>
#include <vector>
#include <functional>
#include <initializer_list>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Window.h"
#include "Mouse.h"
#include "Input.h"

class PROTON_API Sprite
{
private:
    unsigned int textureID;
    unsigned int shaderProgram;
    unsigned int VAO, VBO, EBO;

    float x, y;
    float width, height;
    float scaleX, scaleY;

    Window *linkedWindow;

    std::vector<std::function<void()>> onClickCallbacks[8];
    std::vector<std::function<void()>> onHoverEnterCallbacks;
    std::vector<std::function<void()>> onHoverExitCallbacks;

    bool isHovered;
    bool visible;
    bool glReady;
    bool initialized;

    std::string texturePath;

public:
    explicit Sprite(const std::string &path);
    ~Sprite();

    void InitGL();

    void SetPosition(float newX, float newY);
    void SetScale(float sx, float sy);
    void Move(float dx, float dy);

    void Draw(Window *specificWindow = nullptr);

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;

    void LinkWindow(Window &window);
    void UnlinkWindow();
    Window *GetLinkedWindow() const;

    void OnMouseClick(Mouse button, std::function<void()> callback);
    void RemoveMouseClick(Mouse button);
    void ClearMouseCallbacks();

    bool IsMouseOver(float mouseX, float mouseY) const;
    void CheckMouseClick(float mouseX, float mouseY, Mouse button);

    void OnMouseHover(std::function<void()> callback);
    void OnHoverEnter(std::function<void()> callback);
    void OnHoverExit(std::function<void()> callback);
    void ClearHoverCallbacks();

    bool IsHovered() const;
    void SetHovered(bool hovered);

    void SetVisible(bool isVisible);
    bool IsVisible() const;

    void JumpSupport(
        std::initializer_list<Key> keys = {Key::W, Key::Space, Key::Up},
        float jumpHeight = 15.0f);

    void UpdateJumpSupport();
    bool IsJumping() const;

    void SetTexture(const std::string &newTexturePath);
};

#endif
