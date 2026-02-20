#ifndef PROTON_INPUT_H
#define PROTON_INPUT_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Key.h"
#include "Mouse.h"
#include "Button.h"

#include <vector>

class Sprite;
class Frame;
class Label;
class Button;

class PROTON_API Input
{
public:
    static bool KeyPressed(Key key);
    static bool KeyReleased(Key key);
    static bool KeyDown(Key key);

    static bool MousePressed(Mouse button);
    static bool MouseReleased(Mouse button);
    static bool MouseClicked(Mouse button);

    static void GetMousePosition(double &x, double &y);
    static void GetMousePosition(float &x, float &y);

    static void Update();

    static void RegisterSpriteForMouse(Sprite *sprite);
    static void UnregisterSpriteFromMouse(Sprite *sprite);

    static void RegisterFrameForMouse(Frame *frame);
    static void UnregisterFrameFromMouse(Frame *frame);

    static void RegisterButtonForMouse(Button *button);
    static void UnregisterButtonFromMouse(Button *button);

    static void RegisterForHover(Sprite *sprite);
    static void RegisterForHover(Frame *frame);
    static void RegisterForHover(Label *label);
    static void RegisterForHover(Button *button);

    static void UnregisterFromHover(Sprite *sprite);
    static void UnregisterFromHover(Frame *frame);
    static void UnregisterFromHover(Label *label);
    static void UnregisterFromHover(Button *button);

    static void ProcessHoverEvents();

private:
    Input() = delete;

    static std::vector<Sprite *> hoverSprites;
    static std::vector<Frame *> hoverFrames;
    static std::vector<Label *> hoverLabels;
    static std::vector<Button *> hoverButtons;

    static float lastMouseX;
    static float lastMouseY;
    static bool mouseMoved;
};

#endif
