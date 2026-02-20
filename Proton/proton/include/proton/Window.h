#ifndef PROTON_WINDOW_H
#define PROTON_WINDOW_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include <string>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include "PROTONExport.h"

struct GLFWwindow;
struct GLFWmonitor;

class PROTON_API Window
{
private:
    GLFWwindow *glfwWindow;
    GLFWmonitor *monitor;

    int width;
    int height;

    int windowedWidth;
    int windowedHeight;
    int windowedPosX;
    int windowedPosY;

    bool isFullscreen;
    std::string title;

    static float targetFPS;
    static double lastFrameTime;

    bool resizable;
    bool nullBorders;

    GLFWcursor *customCursor;
    bool cursorHidden;

public:
    Window();
    ~Window();

    bool Create(int w, int h, const std::string &winTitle);
    bool ShouldClose() const;

    void SwapBuffers();
    void PollEvents();

    void SetFullscreen(bool fullscreen);
    bool IsFullscreen() const;

    int GetWidth() const;
    int GetHeight() const;

    GLFWwindow *GetGLFWWindow() const;
    GLFWwindow *GetGLFWHandle() const { return glfwWindow; }

    void SetTitle(const std::string &newTitle);
    const std::string &GetTitle() const;

    static Window *currentWindow;

    static void SetTargetFPS(float fps);
    static void LimitFPS();

    int CloseWindow(int code);

    static float Vsync();
    static float GetWindowFramerate();

    bool SetIcon(const std::string &iconPath);

    void SetResizable(bool canResize);
    bool IsResizable() const;

    void SetNullBorders(bool noBorders);
    bool HasNullBorders() const;

    bool SetCursor(const std::string &cursorImagePath);
    void HideCursor(bool hide);
    bool IsCursorHidden() const;
    void RestoreDefaultCursor();
    void UpdateSize(int w, int h);
};

#endif
