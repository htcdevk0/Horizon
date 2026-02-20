#ifndef PROTON_CHECKBOX_H
#define PROTON_CHECKBOX_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Frame.h"
#include "Label.h"
#include "Sound.h"

#include <functional>
#include <string>

class PROTON_API Checkbox
{
private:
    Frame outerBox;
    Frame checkMark;
    Label label;

    bool isChecked;
    bool visible;

    std::function<void(bool)> onCheckedCallback;
    std::function<void()> onCheckedSound;
    std::function<void()> onUncheckedSound;

public:
    Checkbox(
        float size,
        const Color &outerColor = Color(1.0f, 1.0f, 1.0f, 1.0f),
        const Color &checkColor = Color(0.0f, 0.0f, 0.0f, 1.0f),
        const std::string &text = "",
        const std::string &fontPath = "arial.ttf",
        float fontSize = 24.0f,
        const Color &textColor = Color(1.0f, 1.0f, 1.0f, 1.0f));

    void SetPosition(float x, float y);
    void Move(float dx, float dy);
    void Draw(Window *specificWindow = nullptr);

    void SetChecked(bool checked);
    bool IsChecked() const;
    void Toggle();

    void SetSize(float size);
    void SetOuterColor(const Color &color);
    void SetCheckColor(const Color &color);
    void SetText(const std::string &text);
    void SetTextColor(const Color &color);
    void SetCornerRadius(float radius);
    void SetVisible(bool visible);

    void OnChecked(std::function<void(bool)> callback);
    void OnCheckedSound(const std::string &soundFile);
    void OnUncheckedSound(const std::string &soundFile);

    float GetX() const;
    float GetY() const;
    float GetWidth() const;
    float GetHeight() const;
    const std::string &GetText() const;

    void ProcessClick(float mouseX, float mouseY);

private:
    void updateVisuals();
};

#endif
