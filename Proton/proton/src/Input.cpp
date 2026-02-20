#include "proton/Input.h"
#include "proton/Window.h"
#include "proton/Sprite.h"
#include "proton/Frame.h"
#include <proton/Button.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <iostream>

static std::vector<Sprite *> spritesToCheck;
static std::vector<Frame *> framesToCheck;
static std::vector<Button *> buttonsToCheck;
static std::vector<Label *> labelsToCheck;
std::vector<Sprite *> Input::hoverSprites;
std::vector<Frame *> Input::hoverFrames;
std::vector<Label *> Input::hoverLabels;
std::vector<Button *> Input::hoverButtons;
float Input::lastMouseX = 0;
float Input::lastMouseY = 0;
bool Input::mouseMoved = false;

static bool keys[512] = {false};
static bool lastKeys[512] = {false};

bool Input::KeyDown(Key key)
{
    return keys[(int)key];
}

bool Input::KeyPressed(Key key)
{
    int k = (int)key;
    return keys[k] && !lastKeys[k];
}

bool Input::KeyReleased(Key key)
{
    int k = (int)key;
    return !keys[k] && lastKeys[k];
}

bool Input::MousePressed(Mouse button)
{
    if (!Window::currentWindow)
        return false;
    GLFWwindow *window = Window::currentWindow->GetGLFWWindow();
    if (!window)
        return false;
    return glfwGetMouseButton(window, static_cast<int>(button)) == GLFW_PRESS;
}

bool Input::MouseReleased(Mouse button)
{
    if (!Window::currentWindow)
        return false;
    GLFWwindow *window = Window::currentWindow->GetGLFWWindow();
    if (!window)
        return false;
    return glfwGetMouseButton(window, static_cast<int>(button)) == GLFW_RELEASE;
}

void Input::GetMousePosition(double &x, double &y)
{
    if (!Window::currentWindow)
    {
        x = y = 0;
        return;
    }
    GLFWwindow *window = Window::currentWindow->GetGLFWWindow();
    if (!window)
    {
        x = y = 0;
        return;
    }
    glfwGetCursorPos(window, &x, &y);
}

void Input::GetMousePosition(float &x, float &y)
{
    double dx, dy;
    GetMousePosition(dx, dy);
    x = static_cast<float>(dx);
    y = static_cast<float>(dy);
}

bool Input::MouseClicked(Mouse button)
{
    static bool wasPressed[8] = {false};
    bool isPressed = MousePressed(button);

    if (isPressed && !wasPressed[static_cast<int>(button)])
    {
        wasPressed[static_cast<int>(button)] = true;
        return true;
    }

    if (!isPressed)
    {
        wasPressed[static_cast<int>(button)] = false;
    }

    return false;
}

static void ProcessMouseEvents()
{
    for (int button = 0; button < 8; button++)
    {
        if (Input::MouseClicked(static_cast<Mouse>(button)))
        {
            float mouseX, mouseY;
            Input::GetMousePosition(mouseX, mouseY);

            for (auto sprite : spritesToCheck)
            {
                if (sprite)
                    sprite->CheckMouseClick(mouseX, mouseY, static_cast<Mouse>(button));
            }

            for (auto frame : framesToCheck)
            {
                if (frame)
                    frame->CheckMouseClick(mouseX, mouseY, static_cast<Mouse>(button));
            }
            for (auto btn : buttonsToCheck)
            {
                if (btn)
                    btn->CheckMouseClick(mouseX, mouseY, static_cast<Mouse>(button));
            }
        }
    }
}

void Input::Update()
{
    ProcessMouseEvents();

    float mouseX, mouseY;
    GetMousePosition(mouseX, mouseY);

    for (auto frame : framesToCheck)
    {
        if (frame)
            frame->CheckHoverAndNotify(mouseX, mouseY);
    }

    for (auto button : buttonsToCheck)
    {
        if (button)
            button->CheckHoverAndNotify(mouseX, mouseY);
    }

    for (auto label : labelsToCheck)
    {
        if (label)
            label->CheckHoverAndNotify(mouseX, mouseY);
    }

    for (int i = 0; i < 512; i++)
        lastKeys[i] = keys[i];

    if (!Window::currentWindow)
        return;

    GLFWwindow *window = Window::currentWindow->GetGLFWWindow();
    if (!window)
        return;

    for (int i = 0; i < 512; i++)
        keys[i] = glfwGetKey(window, i) == GLFW_PRESS;
}

void Input::RegisterSpriteForMouse(Sprite *sprite)
{
    if (sprite)
        spritesToCheck.push_back(sprite);
}

void Input::UnregisterSpriteFromMouse(Sprite *sprite)
{
    for (auto it = spritesToCheck.begin(); it != spritesToCheck.end(); ++it)
    {
        if (*it == sprite)
        {
            spritesToCheck.erase(it);
            break;
        }
    }
}

void Input::RegisterFrameForMouse(Frame *frame)
{
    if (frame)
        framesToCheck.push_back(frame);
}

void Input::UnregisterFrameFromMouse(Frame *frame)
{
    for (auto it = framesToCheck.begin(); it != framesToCheck.end(); ++it)
    {
        if (*it == frame)
        {
            framesToCheck.erase(it);
            break;
        }
    }
}

float GetMouseX()
{
    if (!Window::currentWindow)
        return 0.0f;

    double x, y;
    glfwGetCursorPos(Window::currentWindow->GetGLFWHandle(), &x, &y);

    return static_cast<float>(x) - Window::currentWindow->GetWidth() / 2.0f;
}

float GetMouseY()
{
    if (!Window::currentWindow)
        return 0.0f;

    double x, y;
    glfwGetCursorPos(Window::currentWindow->GetGLFWHandle(), &x, &y);

    return static_cast<float>(y) - Window::currentWindow->GetHeight() / 2.0f;
}

void Input::RegisterButtonForMouse(Button *button)
{
    if (button)
        buttonsToCheck.push_back(button);
}

void Input::UnregisterButtonFromMouse(Button *button)
{
    for (auto it = buttonsToCheck.begin(); it != buttonsToCheck.end(); ++it)
    {
        if (*it == button)
        {
            buttonsToCheck.erase(it);
            break;
        }
    }
}

void Input::ProcessHoverEvents()
{
    float mouseX, mouseY;
    GetMousePosition(mouseX, mouseY);

    for (auto sprite : hoverSprites)
    {
        if (sprite)
        {
            bool isOver = sprite->IsMouseOver(mouseX, mouseY);
            if (sprite->IsHovered() != isOver)
            {
                sprite->SetHovered(isOver);
            }
        }
    }

    for (auto frame : hoverFrames)
    {
        if (frame)
        {
            bool isOver = frame->IsMouseOver(mouseX, mouseY);
            if (frame->IsHovered() != isOver)
            {
                frame->CheckHoverAndNotify(mouseX, mouseY);
            }
        }
    }

    for (auto label : hoverLabels)
    {
        if (label)
        {
            bool isOver = label->IsMouseOver(mouseX, mouseY);
            if (label->IsHovered() != isOver)
            {
                label->SetHovered(isOver);
            }
        }
    }

    for (auto button : hoverButtons)
    {
        if (button)
        {
            bool isOver = button->IsMouseOver(mouseX, mouseY);
            if (button->IsHovered() != isOver)
            {
                button->CheckHoverAndNotify(mouseX, mouseY);
            }
        }
    }
}

void Input::RegisterForHover(Sprite *sprite)
{
    if (sprite)
        hoverSprites.push_back(sprite);
}

void Input::RegisterForHover(Frame *frame)
{
    if (frame)
        hoverFrames.push_back(frame);
}

void Input::RegisterForHover(Label *label)
{
    if (label)
        labelsToCheck.push_back(label);
}

void Input::RegisterForHover(Button *button)
{
    if (button)
        hoverButtons.push_back(button);
}

void Input::UnregisterFromHover(Sprite *sprite)
{
    for (auto it = hoverSprites.begin(); it != hoverSprites.end(); ++it)
    {
        if (*it == sprite)
        {
            hoverSprites.erase(it);
            break;
        }
    }
}

void Input::UnregisterFromHover(Frame *frame)
{
    for (auto it = hoverFrames.begin(); it != hoverFrames.end(); ++it)
    {
        if (*it == frame)
        {
            hoverFrames.erase(it);
            break;
        }
    }
}

void Input::UnregisterFromHover(Label *label)
{
    for (auto it = hoverLabels.begin(); it != hoverLabels.end(); ++it)
    {
        if (*it == label)
        {
            hoverLabels.erase(it);
            break;
        }
    }
}

void Input::UnregisterFromHover(Button *button)
{
    for (auto it = hoverButtons.begin(); it != hoverButtons.end(); ++it)
    {
        if (*it == button)
        {
            hoverButtons.erase(it);
            break;
        }
    }
}