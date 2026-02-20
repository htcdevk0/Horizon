#include <river.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>
#include <cstring>
#include <vector>

#define RV_TYPES
#include <_rv_types.h>

#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_PNG
#define STBI_ONLY_JPEG
#define STBI_ONLY_BMP
#include "../../thirdparty/stb/stb_image.h"

#if _WIN32
#include <windows.h>
#endif

#if __linux__
#include <unistd.h>
#endif

struct rvRenderContext
{
    rvWindow *window;
    float clearColorR, clearColorG, clearColorB, clearColorA;
    int clearFlags;
};

typedef struct rvWindow {
    GLFWwindow *glfwWindow;
    int width;
    int height;
    int flags;
    double targetFrameTime;
    double lastFrameTime;
    unsigned char keys[348];
    unsigned char prevKeys[348];
    unsigned char mouseButtons[8];
    unsigned char prevMouseButtons[8];
    float mouseX, mouseY;
    float prevMouseX, prevMouseY;
    int mouseLocked;
} rvWindow;

static int glfw_initialized = 0;
static int glad_loaded = 0;

static void keyCallback(GLFWwindow *glfwWindow, int key, int scancode, int action, int mods)
{
    rvWindow *window = (rvWindow *)glfwGetWindowUserPointer(glfwWindow);
    if (!window || key < 0 || key >= 348)
        return;

    window->keys[key] = (action != GLFW_RELEASE);
}

static void mouseButtonCallback(GLFWwindow *glfwWindow, int button, int action, int mods)
{
    rvWindow *window = (rvWindow *)glfwGetWindowUserPointer(glfwWindow);
    if (!window || button < 0 || button >= 8)
        return;

    window->mouseButtons[button] = (action != GLFW_RELEASE);
}

static void cursorPosCallback(GLFWwindow *glfwWindow, double xpos, double ypos)
{
    rvWindow *window = (rvWindow *)glfwGetWindowUserPointer(glfwWindow);
    if (!window)
        return;

    window->mouseX = (float)xpos;
    window->mouseY = (float)ypos;
}

RV_API int rvInit(int flags)
{
    if (glfw_initialized)
        return 1;

    if (!glfwInit())
    {
        std::cerr << "GLFW init failed!" << std::endl;
        return 0;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    glfw_initialized = 1;
    return 1;
}

RV_API void rvTerminate(void)
{
    if (glfw_initialized)
    {
        glfwTerminate();
        glfw_initialized = 0;
        glad_loaded = 0;
    }
}

RV_API rvWindow *rvCreateWindow(int width, int height, const char *title)
{
    if (!glfw_initialized)
    {
        std::cerr << "GLFW not initialized! Call rvInit() first!" << std::endl;
        return nullptr;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    rvWindow *window = new rvWindow();
    window->width = width;
    window->height = height;

    window->glfwWindow = glfwCreateWindow(width, height, title, NULL, NULL);

    if (!window->glfwWindow)
    {
        delete window;
        std::cerr << "Failed to create window!" << std::endl;
        return nullptr;
    }

    glfwMakeContextCurrent(window->glfwWindow);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD!" << std::endl;
        glfwDestroyWindow(window->glfwWindow);
        delete window;
        return nullptr;
    }

    glfwSwapInterval(0);
    glViewport(0, 0, width, height);
    glEnable(GL_DEPTH_TEST);

    memset(window->keys, 0, sizeof(window->keys));
    memset(window->prevKeys, 0, sizeof(window->prevKeys));
    memset(window->mouseButtons, 0, sizeof(window->mouseButtons));
    memset(window->prevMouseButtons, 0, sizeof(window->prevMouseButtons));
    window->mouseX = window->mouseY = 0.0f;
    window->prevMouseX = window->prevMouseY = 0.0f;

    window->flags = 0;
    window->flags |= RV_WINDOW_RESIZABLE;
    window->flags |= RV_WINDOW_DECORATED;
    window->flags |= RV_WINDOW_VISIBLE;
    window->flags |= RV_WINDOW_AUTO_ICONIFY;
    window->flags |= RV_WINDOW_FOCUS_ON_SHOW;

    glfwSetFramebufferSizeCallback(window->glfwWindow, [](GLFWwindow *glfwWin, int w, int h)
                                   {
                                       glViewport(0, 0, w, h);   
                                       rvUpdateWindowSize(w, h); });

    glfwSetKeyCallback(window->glfwWindow, keyCallback);
    glfwSetMouseButtonCallback(window->glfwWindow, mouseButtonCallback);
    glfwSetCursorPosCallback(window->glfwWindow, cursorPosCallback);

    glfwSetWindowUserPointer(window->glfwWindow, window);

    glfwShowWindow(window->glfwWindow);

    return window;
}

RV_API int rvWindowShouldClose(rvWindow *window)
{
    if (!window || !window->glfwWindow)
        return 1;
    return glfwWindowShouldClose(window->glfwWindow);
}

RV_API void rvPollEvents(rvWindow *window)
{
    if (!window)
        return;

    memcpy(window->prevKeys, window->keys, sizeof(window->keys));
    memcpy(window->prevMouseButtons, window->mouseButtons, sizeof(window->mouseButtons));
    window->prevMouseX = window->mouseX;
    window->prevMouseY = window->mouseY;

    for (int i = 0; i < 348; i++)
    {
        int state = glfwGetKey(window->glfwWindow, i);
        window->keys[i] = (state == GLFW_PRESS) ? 1 : 0;
    }

    if (window->mouseLocked && window->glfwWindow)
    {
        int width, height;
        glfwGetWindowSize(window->glfwWindow, &width, &height);

        float centerX = width / 2.0f;
        float centerY = height / 2.0f;

        glfwSetCursorPos(window->glfwWindow, centerX, centerY);
        window->mouseX = centerX;
        window->mouseY = centerY;
    }

    glfwPollEvents();
}

RV_API void rvSwapBuffers(rvWindow *window)
{
    if (window && window->glfwWindow)
    {
        glfwSwapBuffers(window->glfwWindow);
    }
}

RV_API void rvDestroyWindow(rvWindow *window)
{
    if (window)
    {
        if (window->glfwWindow)
        {
            glfwDestroyWindow(window->glfwWindow);
        }
        delete window;
    }
}

RV_API int rvKeyPressed(rvWindow *window, int key)
{
    if (!window || key < 0 || key >= 348)
        return RV_KEY_RELEASED;

    if (window->keys[key] && !window->prevKeys[key])
    {
        return RV_KEY_PRESSED;
    }

    return RV_KEY_RELEASED;
}

RV_API int rvKeyDown(rvWindow *window, int key)
{
    if (!window || key < 0 || key >= 348)
        return 0;
    return window->keys[key] ? 1 : 0;
}

RV_API int rvKeyReleased(rvWindow *window, int key)
{
    if (!window || key < 0 || key >= 348)
        return 0;

    if (!window->keys[key] && window->prevKeys[key])
    {
        return 1;
    }

    return 0;
}

RV_API void rvGetMousePosition(rvWindow *window, float *x, float *y)
{
    if (!window)
    {
        if (x)
            *x = 0;
        if (y)
            *y = 0;
        return;
    }

    if (x)
        *x = window->mouseX;
    if (y)
        *y = window->mouseY;
}

RV_API void rvGetMouseDelta(rvWindow *window, float *dx, float *dy)
{
    if (!window)
    {
        if (dx)
            *dx = 0;
        if (dy)
            *dy = 0;
        return;
    }

    if (dx)
        *dx = window->mouseX - window->prevMouseX;
    if (dy)
        *dy = window->mouseY - window->prevMouseY;
}

RV_API int rvMouseButtonPressed(rvWindow *window, int button)
{
    if (!window || button < 0 || button >= 8)
        return 0;

    if (window->mouseButtons[button] && !window->prevMouseButtons[button])
    {
        return 1;
    }

    return 0;
}

RV_API int rvMouseButtonDown(rvWindow *window, int button)
{
    if (!window || button < 0 || button >= 8)
        return 0;
    return window->mouseButtons[button] ? 1 : 0;
}

RV_API void rvSetMouseLock(rvWindow *window, int lock)
{
    if (!window || !window->glfwWindow)
        return;

    window->mouseLocked = lock ? 1 : 0;

    if (lock)
    {
        glfwSetInputMode(window->glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
    else
    {
        glfwSetInputMode(window->glfwWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
    }
}

RV_API int rvGetMouseLock(rvWindow *window)
{
    if (!window)
        return 0;
    return window->mouseLocked;
}

RV_API rvRenderContext *rvCreateRenderContext(rvWindow *window)
{
    if (!window)
        return nullptr;

    rvRenderContext *ctx = new rvRenderContext();
    ctx->window = window;
    ctx->clearColorR = 0.0f;
    ctx->clearColorG = 0.0f;
    ctx->clearColorB = 0.0f;
    ctx->clearColorA = 1.0f;
    ctx->clearFlags = RV_CLEAR_COLOR | RV_CLEAR_DEPTH;

    return ctx;
}

RV_API void rvDestroyRenderContext(rvRenderContext *ctx)
{
    if (ctx)
    {
        delete ctx;
    }
}

RV_API void rvClearColor(rvRenderContext *ctx, Vector4f color)
{
    if (!ctx)
        return;
    ctx->clearColorR = color.r;
    ctx->clearColorG = color.g;
    ctx->clearColorB = color.b;
    ctx->clearColorA = color.a;
}

RV_API void rvClear(rvRenderContext *ctx, int flags)
{
    if (!ctx || !ctx->window)
        return;

    glClearColor(ctx->clearColorR, ctx->clearColorG, ctx->clearColorB, ctx->clearColorA);

    GLbitfield glFlags = 0;
    if (flags & RV_CLEAR_COLOR)
        glFlags |= GL_COLOR_BUFFER_BIT;
    if (flags & RV_CLEAR_DEPTH)
        glFlags |= GL_DEPTH_BUFFER_BIT;

    glClear(glFlags);
}

RV_API void rvExitAndClean(rvWindow *window)
{
    if (!window)
        return;

    glfwSetWindowShouldClose(window->glfwWindow, 1);

    glfwPollEvents();

    glfwSwapBuffers(window->glfwWindow);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glfwSwapBuffers(window->glfwWindow);
}

RV_API void rvSetWindowIcon(rvWindow *window, const char *iconPath)
{
    if (!window || !window->glfwWindow || !iconPath)
        return;

    int width, height, channels;
    unsigned char *data = stbi_load(iconPath, &width, &height, &channels, 4);

    if (!data)
    {
        std::cerr << "ERROR: Could not load the icon: " << iconPath << std::endl;
        std::cerr << "Error: " << stbi_failure_reason() << std::endl;
        return;
    }

    GLFWimage icon;
    icon.width = width;
    icon.height = height;
    icon.pixels = data;

    glfwSetWindowIcon(window->glfwWindow, 1, &icon);

    stbi_image_free(data);
}

static void _rvApplyFullscreen(rvWindow *window, int fullscreen, int borderless)
{
    if (!window || !window->glfwWindow)
        return;

    if (fullscreen)
    {
        GLFWmonitor *monitor = glfwGetPrimaryMonitor();
        if (!monitor)
            return;

        const GLFWvidmode *mode = glfwGetVideoMode(monitor);

        if (borderless)
        {
            glfwSetWindowAttrib(window->glfwWindow, GLFW_DECORATED, GLFW_FALSE);
            glfwSetWindowAttrib(window->glfwWindow, GLFW_RESIZABLE, GLFW_FALSE);
            glfwSetWindowAttrib(window->glfwWindow, GLFW_MAXIMIZED, GLFW_TRUE);

            int wx, wy, ww, wh;
            glfwGetMonitorWorkarea(monitor, &wx, &wy, &ww, &wh);

            glfwSetWindowMonitor(
                window->glfwWindow,
                monitor,
                0, 0,
                mode->width,
                mode->height,
                mode->refreshRate);

            window->width = ww;
            window->height = wh;
        }
        else
        {
            glfwSetWindowMonitor(
                window->glfwWindow,
                monitor,
                0, 0,
                mode->width,
                mode->height,
                mode->refreshRate);

            window->width = mode->width;
            window->height = mode->height;
        }
    }
    else
    {
        glfwSetWindowMonitor(
            window->glfwWindow,
            NULL,
            100, 100,
            window->width,
            window->height,
            GLFW_DONT_CARE);

        glfwSetWindowAttrib(window->glfwWindow, GLFW_DECORATED, GLFW_TRUE);
        glfwSetWindowAttrib(window->glfwWindow, GLFW_RESIZABLE, GLFW_TRUE);
    }
}

RV_API void rvSetWindowFlags(rvWindow *window, int flags, int value)
{
    if (!window || !window->glfwWindow)
        return;

    if (flags & RV_WINDOW_RESIZABLE)
    {
        glfwSetWindowAttrib(window->glfwWindow, GLFW_RESIZABLE, value ? GLFW_TRUE : GLFW_FALSE);
    }
    if (flags & RV_WINDOW_DECORATED)
    {
        glfwSetWindowAttrib(window->glfwWindow, GLFW_DECORATED, value ? GLFW_TRUE : GLFW_FALSE);
    }
    if (flags & RV_WINDOW_FLOATING)
    {
        glfwSetWindowAttrib(window->glfwWindow, GLFW_FLOATING, value ? GLFW_TRUE : GLFW_FALSE);
    }
    if (flags & RV_WINDOW_VISIBLE)
    {
        if (value)
        {
            glfwShowWindow(window->glfwWindow);
        }
        else
        {
            glfwHideWindow(window->glfwWindow);
        }
    }
    if (flags & RV_WINDOW_AUTO_ICONIFY)
    {
        glfwSetWindowAttrib(window->glfwWindow, GLFW_AUTO_ICONIFY, value ? GLFW_TRUE : GLFW_FALSE);
    }
    if (flags & RV_WINDOW_MAXIMIZED)
    {
        if (value)
        {
            glfwMaximizeWindow(window->glfwWindow);
        }
        else
        {
            glfwRestoreWindow(window->glfwWindow);
        }
    }
    if (flags & RV_WINDOW_VSYNC)
    {
        glfwSwapInterval(value ? 1 : 0);
    }
    if (flags & RV_WINDOW_CENTER_CURSOR)
    {
        glfwSetInputMode(window->glfwWindow, GLFW_CURSOR,
                         value ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
    if (flags & RV_WINDOW_FOCUS_ON_SHOW)
    {
        glfwSetWindowAttrib(window->glfwWindow, GLFW_FOCUS_ON_SHOW, value ? GLFW_TRUE : GLFW_FALSE);
    }
    if (flags & RV_WINDOW_FULLSCREEN_BORDERLESS)
    {
        _rvApplyFullscreen(window, value, 1);

        if (value)
            window->flags |= RV_WINDOW_FULLSCREEN_BORDERLESS;
        else
            window->flags &= ~RV_WINDOW_FULLSCREEN_BORDERLESS;
    }

    if (flags & RV_WINDOW_CURSOR_DISABLED)
    {
        if (value)
        {
            glfwSetInputMode(window->glfwWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
        }
        else
        {
            glfwSetInputMode(window->glfwWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        }
    }

    if (value)
    {
        window->flags |= flags;
    }
    else
    {
        window->flags &= ~flags;
    }
}

RV_API void rvGetWindowFlags(rvWindow *window, int *flags)
{
    if (window && flags)
    {
        *flags = window->flags;
    }
}

RV_API void rvSetWindowTitle(rvWindow *window, const char *title)
{
    if (window && window->glfwWindow && title)
    {
        glfwSetWindowTitle(window->glfwWindow, title);
    }
}

RV_API void rvSetWindowSize(rvWindow *window, int width, int height)
{
    if (window && window->glfwWindow)
    {
        glfwSetWindowSize(window->glfwWindow, width, height);
        window->width = width;
        window->height = height;
        glViewport(0, 0, width, height);
    }
}

RV_API void rvSetWindowPos(rvWindow *window, int x, int y)
{
    if (window && window->glfwWindow)
    {
        glfwSetWindowPos(window->glfwWindow, x, y);
    }
}

RV_API void rvSetTargetFPS(rvWindow *window, int fps)
{
    if (!window || fps <= 0)
        return;

    window->targetFrameTime = 1.0 / fps;
    window->flags |= RV_WINDOW_TARGET_FPS;
}

RV_API void rvLimitFPS(rvWindow *window)
{
    if (!window)
        return;

    if (window->flags & RV_WINDOW_TARGET_FPS)
    {
        double currentTime = glfwGetTime();
        double elapsed = currentTime - window->lastFrameTime;

        if (elapsed < window->targetFrameTime)
        {
            double sleepTime = window->targetFrameTime - elapsed;

            int sleepMs = (int)(sleepTime * 1000.0);
            if (sleepMs > 0)
            {
#ifdef _WIN32
                Sleep(sleepMs);
#else
                usleep(sleepMs * 1000);
#endif
            }

            do
            {
                currentTime = glfwGetTime();
                elapsed = currentTime - window->lastFrameTime;
            } while (elapsed < window->targetFrameTime);
        }

        window->lastFrameTime = currentTime;
    }
    else
    {
        window->lastFrameTime = glfwGetTime();
    }
}

RV_API double rvGetCurrentFPS(rvWindow *window)
{
    if (!window)
        return 0.0;

    static double lastTime = glfwGetTime();
    static int frameCount = 0;
    static double fps = 0.0;

    double currentTime = glfwGetTime();
    frameCount++;

    if (currentTime - lastTime >= 1.0)
    {
        fps = frameCount / (currentTime - lastTime);
        frameCount = 0;
        lastTime = currentTime;
    }

    return fps;
}

RV_API void rvSetWindowFullscreen(rvWindow *window, int fullscreen, int borderless)
{
    _rvApplyFullscreen(window, fullscreen, borderless);

    if (fullscreen)
        window->flags |= RV_WINDOW_FULLSCREEN_BORDERLESS;
    else
        window->flags &= ~RV_WINDOW_FULLSCREEN_BORDERLESS;
}

RV_API int rvGetWindowWidth(rvWindow *window)
{
    if (!window)
        return 0;
    return window->width;
}

RV_API int rvGetWindowHeight(rvWindow *window)
{
    if (!window)
        return 0;
    return window->height;
}

RV_API GLFWwindow *rvGetGLFWWindow(rvWindow *window)
{
    if (!window)
        return NULL;
    return window->glfwWindow;
}