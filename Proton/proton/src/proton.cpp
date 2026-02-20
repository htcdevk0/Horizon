#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <_proton_impl.h>
#include <proton/Window.h>
#include <proton/Sprite.h>
#include <proton/Input.h>
#include <proton/Color.h>
#include <iostream>

Window *currentWindow = nullptr;

bool Init(int width, int height, const char *title, Window &window)
{
    if (!window.Create(width, height, title))
    {
        return false;
    }

    Window::currentWindow = &window;

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD" << std::endl;
        return false;
    }

    int winWidth = window.GetWidth();
    int winHeight = window.GetHeight();

    if (winWidth <= 0 || winHeight <= 0)
    {
        winWidth = 800;
        winHeight = 600;
    }

    glViewport(0, 0, winWidth, winHeight);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    return true;
}

bool Init(int width, int height, const char *title)
{
    static Window defaultWindow;
    return Init(width, height, title, defaultWindow);
}

bool IsRunning()
{
    if (!Window::currentWindow)
        return false;
    return !Window::currentWindow->ShouldClose();
}

void Clear(const Color &color)
{
    glClearColor(color.r, color.g, color.b, color.a);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Shutdown()
{
}

int CloseWindow(int code)
{
    if (Window::currentWindow && Window::currentWindow->GetGLFWWindow())
    {
        glfwSetWindowShouldClose(Window::currentWindow->GetGLFWWindow(), GLFW_TRUE);
    }
    if (code < 0)
    {
        std::cerr << "Window closed with negative code." << std::endl;
    }
    return code;
}

void Draw(Sprite &sprite)
{
    sprite.Draw(Window::currentWindow);
}

void Update()
{
    if (!Window::currentWindow)
        return;
    Window::currentWindow->SwapBuffers();
    Window::currentWindow->PollEvents();
    Input::Update();
    Window::LimitFPS();
}

void SetTargetFPS(float fps)
{
    Window::SetTargetFPS(fps);
}

void LimitFPS()
{
    Window::LimitFPS();
}

float Vsync()
{
    return Window::Vsync();
}

bool KeyDown(Key key)
{
    return Input::KeyDown(key);
}

bool KeyPressed(Key key)
{
    return Input::KeyPressed(key);
}

bool KeyReleased(Key key)
{
    return Input::KeyReleased(key);
}

float GetWindowFramerate()
{
    return Window::GetWindowFramerate();
}

bool SetIcon(const std::string &iconPath)
{
    if (Window::currentWindow)
        return Window::currentWindow->SetIcon(iconPath);
    return false;
}

void SetWindowResizable(bool canResize)
{
    if (Window::currentWindow)
        Window::currentWindow->SetResizable(canResize);
}

bool IsWindowResizable()
{
    if (Window::currentWindow)
        return Window::currentWindow->IsResizable();
    return true;
}

void SetWindowNullBorders(bool noBorders)
{
    if (Window::currentWindow)
        Window::currentWindow->SetNullBorders(noBorders);
}

bool HasWindowNullBorders()
{
    if (Window::currentWindow)
        return Window::currentWindow->HasNullBorders();
    return false;
}

bool SetWindowCursor(const std::string &cursorImagePath)
{
    if (Window::currentWindow)
        return Window::currentWindow->SetCursor(cursorImagePath);
    return false;
}

void HideWindowCursor(bool hide)
{
    if (Window::currentWindow)
        Window::currentWindow->HideCursor(hide);
}

void RestoreDefaultWindowCursor()
{
    if (Window::currentWindow)
        Window::currentWindow->RestoreDefaultCursor();
}

bool IsWindowCursorHidden()
{
    if (Window::currentWindow)
        return Window::currentWindow->IsCursorHidden();
    return false;
}