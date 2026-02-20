#ifndef PROTON_LABEL_H
#define PROTON_LABEL_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Window.h"
#include "Color.h"

#include <string>
#include <map>
#include <sstream>
#include <utility>
#include <vector>
#include <functional>

class PROTON_API Label
{
private:
    struct Character
    {
        unsigned int textureID;
        float width;
        float height;
        float bearingX;
        float bearingY;
        float advance;
    };

    std::string text;
    float x, y;
    float fontSize;
    Color color;
    Window *linkedWindow;
    std::string fontPath;

    unsigned int shaderProgram;
    unsigned int VAO, VBO;

    static std::map<std::string, std::map<unsigned int, Character>> loadedFonts;
    std::map<unsigned int, Character> *characters;

    bool loadFont(const std::string &fontPath, float size);

    template <typename T>
    void buildString(std::ostringstream &ss, T &&value)
    {
        ss << std::forward<T>(value);
    }

    template <typename T, typename... Rest>
    void buildString(std::ostringstream &ss, T &&value, Rest &&...rest)
    {
        ss << std::forward<T>(value);
        buildString(ss, std::forward<Rest>(rest)...);
    }

    std::vector<std::function<void()>> onHoverEnterCallbacks;
    std::vector<std::function<void()>> onHoverExitCallbacks;

    bool isHovered;
    bool wasHoveredLastFrame;
    bool visible;

public:
    Label(const std::string &text, const std::string &fontPath, float fontSize = 32.0f);
    ~Label();

    void SetPosition(float newX, float newY);
    void Move(float dx, float dy);
    void Draw(Window *specificWindow = nullptr);

    void SetText(const std::string &newText);

    template <typename... Args>
    void SetText(Args &&...args)
    {
        std::ostringstream ss;
        buildString(ss, std::forward<Args>(args)...);
        text = ss.str();
    }

    void SetFontSize(float size);
    void SetColor(const Color &col);

    void LinkWindow(Window &window);
    void UnlinkWindow();
    Window *GetLinkedWindow() const;

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;

    const std::string &GetText() const;
    const Color &GetColor() const;
    float GetFontSize() const;

    void ClearHoverCallbacks();

    bool IsHovered() const;
    void SetHovered(bool hovered);

    void OnHoverEnter(std::function<void()> callback);
    void OnHoverExit(std::function<void()> callback);

    bool CheckHoverAndNotify(float mouseX, float mouseY);
    bool IsMouseOver(float mouseX, float mouseY) const;

    void SetVisible(bool isVisible);
    bool IsVisible() const;
};

#endif
