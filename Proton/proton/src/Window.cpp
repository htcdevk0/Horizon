#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "proton/Window.h"
#include <iostream>
#include <stb_image.h>

float Window::targetFPS = 60.0f;
double Window::lastFrameTime = 0.0;

Window *Window::currentWindow = nullptr;

Window::Window() : glfwWindow(nullptr), monitor(nullptr),
                   width(0), height(0), windowedWidth(0), windowedHeight(0),
                   windowedPosX(0), windowedPosY(0), isFullscreen(false),
                   resizable(true), nullBorders(false), customCursor(nullptr), cursorHidden(false) {}

Window::~Window()
{
    if (glfwWindow)
    {
        glfwDestroyWindow(glfwWindow);
    }
}

void Window::UpdateSize(int w, int h)
{
    width = w;
    height = h;
    glViewport(0, 0, w, h);
}

static void framebuffer_size_callback(GLFWwindow *window, int width, int height)
{
    Window *win = static_cast<Window *>(glfwGetWindowUserPointer(window));
    if (win)
    {
        win->UpdateSize(width, height);
    }
}

bool Window::Create(int w, int h, const std::string &winTitle)
{
    if (!glfwInit())
        return false;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, resizable ? GLFW_TRUE : GLFW_FALSE);
    glfwWindowHint(GLFW_DECORATED, nullBorders ? GLFW_FALSE : GLFW_TRUE);

    monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode *mode = glfwGetVideoMode(monitor);

    if (w <= 0 || h <= 0)
    {
        width = mode->width;
        height = mode->height;
        isFullscreen = true;
    }
    else
    {
        width = w;
        height = h;
        isFullscreen = false;
    }

    title = winTitle;

    if (isFullscreen)
    {
        glfwWindow = glfwCreateWindow(width, height, title.c_str(), monitor, nullptr);
    }
    else
    {
        glfwWindow = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    }

    if (!glfwWindow)
    {
        glfwTerminate();
        return false;
    }

    if (!isFullscreen)
    {
        windowedWidth = width;
        windowedHeight = height;
        glfwGetWindowPos(glfwWindow, &windowedPosX, &windowedPosY);
    }
    else
    {
        windowedWidth = 800;
        windowedHeight = 600;
        windowedPosX = 100;
        windowedPosY = 100;
    }

    glfwMakeContextCurrent(glfwWindow);
    glfwSwapInterval(1);
    glfwSetWindowUserPointer(glfwWindow, this);
    glfwSetFramebufferSizeCallback(glfwWindow, framebuffer_size_callback);

    return true;
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(glfwWindow);
}

void Window::SwapBuffers()
{
    glfwSwapBuffers(glfwWindow);
}

void Window::PollEvents()
{
    glfwPollEvents();
}

GLFWwindow *Window::GetGLFWWindow() const
{
    return glfwWindow;
}

int Window::GetWidth() const
{
    return width;
}

int Window::GetHeight() const
{
    return height;
}

void Window::SetTitle(const std::string &newTitle)
{
    title = newTitle;
    if (glfwWindow)
    {
        glfwSetWindowTitle(glfwWindow, newTitle.c_str());
    }
}

const std::string &Window::GetTitle() const
{
    return title;
}

bool Window::IsFullscreen() const
{
    return isFullscreen;
}

void Window::SetFullscreen(bool fullscreen)
{
    if (!glfwWindow || isFullscreen == fullscreen)
        return;

    if (fullscreen)
    {
        glfwGetWindowPos(glfwWindow, &windowedPosX, &windowedPosY);
        glfwGetWindowSize(glfwWindow, &windowedWidth, &windowedHeight);

        monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode *mode = glfwGetVideoMode(monitor);

        glfwSetWindowMonitor(glfwWindow, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);

        width = mode->width;
        height = mode->height;
    }
    else
    {
        glfwSetWindowMonitor(glfwWindow, nullptr, windowedPosX, windowedPosY, windowedWidth, windowedHeight, 0);

        width = windowedWidth;
        height = windowedHeight;
    }

    isFullscreen = fullscreen;
    glViewport(0, 0, width, height);
}

void Window::SetTargetFPS(float fps)
{
    if (fps > 0)
    {
        targetFPS = fps;
    }
    else
    {
        targetFPS = 0;
    }
}

void Window::LimitFPS()
{
    if (targetFPS <= 0)
        return;

    double frameTime = 1.0 / targetFPS;
    double currentTime = glfwGetTime();
    double elapsed = currentTime - lastFrameTime;

    if (elapsed < frameTime)
    {
        double sleepTime = frameTime - elapsed;

        double endTime = currentTime + sleepTime;
        while (glfwGetTime() < endTime)
        {
        }
    }

    lastFrameTime = glfwGetTime();
}

int Window::CloseWindow(int code)
{
    if (glfwWindow)
    {
        glfwSetWindowShouldClose(glfwWindow, GLFW_TRUE);
    }
    return code;
}

float Window::Vsync()
{

    if (!glfwGetCurrentContext())
    {
        return 60.0f;
    }

    GLFWwindow *currentWindow = glfwGetCurrentContext();
    GLFWmonitor *monitor = glfwGetWindowMonitor(currentWindow);

    if (!monitor)
    {
        monitor = glfwGetPrimaryMonitor();
    }

    if (monitor)
    {
        const GLFWvidmode *mode = glfwGetVideoMode(monitor);
        if (mode)
        {
            return static_cast<float>(mode->refreshRate);
        }
    }

    return 60.0f;
}

float Window::GetWindowFramerate()
{
    float F = Window::Vsync();
    return F;
}

bool Window::SetIcon(const std::string &iconPath)
{
    if (!glfwWindow)
        return false;

    int width, height, channels;
    unsigned char *data = stbi_load(
        iconPath.c_str(),
        &width,
        &height,
        &channels,
        4);

    if (!data)
    {
        std::cerr << "Failed to load icon: " << iconPath << std::endl;
        return false;
    }

    GLFWimage icon;
    icon.width = width;
    icon.height = height;
    icon.pixels = data;

    glfwSetWindowIcon(glfwWindow, 1, &icon);

    stbi_image_free(data);
    return true;
}

void Window::SetResizable(bool canResize)
{
    resizable = canResize;

    if (glfwWindow)
    {

        glfwSetWindowAttrib(glfwWindow, GLFW_RESIZABLE, canResize ? GLFW_TRUE : GLFW_FALSE);
    }
}

bool Window::IsResizable() const
{
    return resizable;
}

void Window::SetNullBorders(bool noBorders)
{
    nullBorders = noBorders;

    if (glfwWindow && glfwSetWindowAttrib)
    {
        glfwSetWindowAttrib(glfwWindow, GLFW_DECORATED, noBorders ? GLFW_FALSE : GLFW_TRUE);
    }
}

bool Window::HasNullBorders() const
{
    return nullBorders;
}

bool Window::SetCursor(const std::string &cursorImagePath)
{
    if (!glfwWindow)
        return false;

    int width, height, channels;
    unsigned char *data = stbi_load(cursorImagePath.c_str(), &width, &height, &channels, 0);

    if (!data)
    {
        std::cerr << "Failed to load cursor image: " << cursorImagePath << std::endl;
        return false;
    }

    unsigned char *rgbaData = data;
    if (channels == 3)
    {
        rgbaData = new unsigned char[width * height * 4];
        for (int i = 0; i < width * height; ++i)
        {
            rgbaData[i * 4] = data[i * 3];
            rgbaData[i * 4 + 1] = data[i * 3 + 1];
            rgbaData[i * 4 + 2] = data[i * 3 + 2];
            rgbaData[i * 4 + 3] = 255;
        }
        stbi_image_free(data);
    }

    GLFWimage cursorImage;
    cursorImage.width = width;
    cursorImage.height = height;
    cursorImage.pixels = rgbaData;

    GLFWcursor *newCursor = glfwCreateCursor(&cursorImage, width / 2, height / 2);

    if (channels == 3)
    {
        delete[] rgbaData;
    }
    else
    {
        stbi_image_free(data);
    }

    if (!newCursor)
    {
        std::cerr << "Failed to create cursor from: " << cursorImagePath << std::endl;
        return false;
    }

    if (customCursor)
    {
        glfwDestroyCursor(customCursor);
    }

    customCursor = newCursor;
    glfwSetCursor(glfwWindow, customCursor);

    return true;
}

void Window::HideCursor(bool hide)
{
    if (!glfwWindow)
        return;

    cursorHidden = hide;

    if (hide)
    {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);
    }
    else
    {
        glfwSetInputMode(glfwWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);

        if (customCursor)
        {
            glfwSetCursor(glfwWindow, customCursor);
        }
    }
}

bool Window::IsCursorHidden() const
{
    return cursorHidden;
}

void Window::RestoreDefaultCursor()
{
    if (!glfwWindow)
        return;

    if (customCursor)
    {
        glfwDestroyCursor(customCursor);
        customCursor = nullptr;
    }

    glfwSetCursor(glfwWindow, NULL);
}