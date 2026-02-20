#include <river.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <cstring>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

struct InputState
{

    unsigned char keys[348];
    unsigned char prevKeys[348];

    float mouseX, mouseY;
    float prevMouseX, prevMouseY;
    unsigned char mouseButtons[8];
    unsigned char prevMouseButtons[8];

    int mouseLocked;
    float centerX, centerY;
};

static int convertKeyCode(int rvKey)
{

    return rvKey;
}

static InputState *getInputState(rvWindow *window)
{

    return (InputState *)glfwGetWindowUserPointer((GLFWwindow *)window);
}

static void keyCallback(GLFWwindow *glfwWindow, int key, int scancode, int action, int mods)
{
    InputState *state = (InputState *)glfwGetWindowUserPointer(glfwWindow);
    if (!state || key < 0 || key >= 348)
        return;

    state->keys[key] = (action != GLFW_RELEASE);
}

static void mouseButtonCallback(GLFWwindow *glfwWindow, int button, int action, int mods)
{
    InputState *state = (InputState *)glfwGetWindowUserPointer(glfwWindow);
    if (!state || button < 0 || button >= 8)
        return;

    state->mouseButtons[button] = (action != GLFW_RELEASE);
}

static void cursorPosCallback(GLFWwindow *glfwWindow, double xpos, double ypos)
{
    InputState *state = (InputState *)glfwGetWindowUserPointer(glfwWindow);
    if (!state)
        return;

    state->mouseX = (float)xpos;
    state->mouseY = (float)ypos;
}

void initInputForWindow(rvWindow *window)
{
    GLFWwindow *glfwWindow = (GLFWwindow *)window;

    InputState *state = new InputState();
    memset(state, 0, sizeof(InputState));

    glfwSetWindowUserPointer(glfwWindow, state);

    glfwSetKeyCallback(glfwWindow, keyCallback);
    glfwSetMouseButtonCallback(glfwWindow, mouseButtonCallback);
    glfwSetCursorPosCallback(glfwWindow, cursorPosCallback);

    double x, y;
    glfwGetCursorPos(glfwWindow, &x, &y);
    state->mouseX = state->prevMouseX = (float)x;
    state->mouseY = state->prevMouseY = (float)y;
}

void updateInput(rvWindow *window)
{
    InputState *state = getInputState(window);
    if (!state)
        return;

    memcpy(state->prevKeys, state->keys, sizeof(state->keys));
    memcpy(state->prevMouseButtons, state->mouseButtons, sizeof(state->mouseButtons));

    state->prevMouseX = state->mouseX;
    state->prevMouseY = state->mouseY;

    if (state->mouseLocked)
    {
        GLFWwindow *glfwWindow = (GLFWwindow *)window;
        int width, height;
        glfwGetWindowSize(glfwWindow, &width, &height);

        state->centerX = width / 2.0f;
        state->centerY = height / 2.0f;

        glfwSetCursorPos(glfwWindow, state->centerX, state->centerY);
        state->mouseX = state->centerX;
        state->mouseY = state->centerY;
    }
}

RV_API int rvKeyPressed(rvWindow *window, int key)
{
    InputState *state = getInputState(window);
    if (!state)
        return RV_KEY_RELEASED;

    int glfwKey = convertKeyCode(key);
    if (glfwKey < 0 || glfwKey >= 348)
        return RV_KEY_RELEASED;

    if (state->keys[glfwKey] && !state->prevKeys[glfwKey])
    {
        return RV_KEY_PRESSED;
    }

    return RV_KEY_RELEASED;
}

RV_API int rvKeyDown(rvWindow *window, int key)
{
    InputState *state = getInputState(window);
    if (!state)
        return 0;

    int glfwKey = convertKeyCode(key);
    if (glfwKey < 0 || glfwKey >= 348)
        return 0;

    return state->keys[glfwKey] ? 1 : 0;
}

RV_API int rvKeyReleased(rvWindow *window, int key)
{
    InputState *state = getInputState(window);
    if (!state)
        return 0;

    int glfwKey = convertKeyCode(key);
    if (glfwKey < 0 || glfwKey >= 348)
        return 0;

    if (!state->keys[glfwKey] && state->prevKeys[glfwKey])
    {
        return 1;
    }

    return 0;
}

RV_API void rvGetMousePosition(rvWindow *window, float *x, float *y)
{
    InputState *state = getInputState(window);
    if (!state)
    {
        if (x)
            *x = 0;
        if (y)
            *y = 0;
        return;
    }

    if (x)
        *x = state->mouseX;
    if (y)
        *y = state->mouseY;
}

RV_API void rvGetMouseDelta(rvWindow *window, float *dx, float *dy)
{
    InputState *state = getInputState(window);
    if (!state)
    {
        if (dx)
            *dx = 0;
        if (dy)
            *dy = 0;
        return;
    }

    if (dx)
        *dx = state->mouseX - state->prevMouseX;
    if (dy)
        *dy = state->mouseY - state->prevMouseY;
}

RV_API int rvMouseButtonPressed(rvWindow *window, int button)
{
    InputState *state = getInputState(window);
    if (!state || button < 0 || button >= 8)
        return 0;

    if (state->mouseButtons[button] && !state->prevMouseButtons[button])
    {
        return 1;
    }

    return 0;
}

RV_API int rvMouseButtonDown(rvWindow *window, int button)
{
    InputState *state = getInputState(window);
    if (!state || button < 0 || button >= 8)
        return 0;

    return state->mouseButtons[button] ? 1 : 0;
}

RV_API void rvSetMouseLock(rvWindow *window, int lock)
{
    InputState *state = getInputState(window);
    if (!state)
        return;

    state->mouseLocked = lock ? 1 : 0;
    GLFWwindow *glfwWindow = (GLFWwindow *)window;

    if (lock)
    {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else
    {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

RV_API int rvGetMouseLock(rvWindow *window)
{
    InputState *state = getInputState(window);
    if (!state)
        return 0;

    return state->mouseLocked;
}