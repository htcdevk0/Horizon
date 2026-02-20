#include "proton/Cursor.h"
#include <iostream>

GLFWcursor *Cursor::currentCursor = nullptr;
CursorType Cursor::currentType = CursorType::Arrow;

int Cursor::GetGLFWCursorShape(CursorType type)
{
    switch (type)
    {
    case CursorType::Arrow:
        return GLFW_ARROW_CURSOR;
    case CursorType::IBeam:
        return GLFW_IBEAM_CURSOR;
    case CursorType::Crosshair:
        return GLFW_CROSSHAIR_CURSOR;
    case CursorType::Hand:
        return GLFW_HAND_CURSOR;
    case CursorType::HResize:
        return GLFW_HRESIZE_CURSOR;
    case CursorType::VResize:
        return GLFW_VRESIZE_CURSOR;
    case CursorType::AllResize:
        return GLFW_RESIZE_ALL_CURSOR;
    case CursorType::NotAllowed:
        return GLFW_NOT_ALLOWED_CURSOR;
    default:
        return GLFW_ARROW_CURSOR;
    }
}

void Cursor::NativeCursor(CursorType type)
{

    GLFWwindow *window = glfwGetCurrentContext();
    if (!window)
    {
        std::cerr << "Cursor::NativeCursor: No GLFW window context!" << std::endl;
        return;
    }

    if (currentCursor)
    {
        glfwDestroyCursor(currentCursor);
        currentCursor = nullptr;
    }

    int shape = GetGLFWCursorShape(type);

    if (type == CursorType::Wait || type == CursorType::Progress)
    {
        shape = GLFW_ARROW_CURSOR;
    }
    else if (type == CursorType::PointingHand)
    {
        shape = GLFW_HAND_CURSOR;
    }

    currentCursor = glfwCreateStandardCursor(shape);
    if (currentCursor)
    {
        glfwSetCursor(window, currentCursor);
        currentType = type;
    }
    else
    {
        std::cerr << "Cursor::NativeCursor: Failed to create cursor!" << std::endl;
    }
}

void Cursor::CustomCursor(const unsigned char *pixels, int width, int height,
                          int hotX, int hotY)
{
    GLFWwindow *window = glfwGetCurrentContext();
    if (!window)
        return;

    if (currentCursor)
    {
        glfwDestroyCursor(currentCursor);
        currentCursor = nullptr;
    }

    GLFWimage image;
    image.width = width;
    image.height = height;
    image.pixels = const_cast<unsigned char *>(pixels);

    currentCursor = glfwCreateCursor(&image, hotX, hotY);
    if (currentCursor)
    {
        glfwSetCursor(window, currentCursor);
        currentType = CursorType::Arrow;
    }
}

void Cursor::Reset()
{
    GLFWwindow *window = glfwGetCurrentContext();
    if (!window)
        return;

    if (currentCursor)
    {
        glfwDestroyCursor(currentCursor);
        currentCursor = nullptr;
    }

    glfwSetCursor(window, nullptr);
    currentType = CursorType::Arrow;
}

CursorType Cursor::GetCurrentCursor()
{
    return currentType;
}

void Cursor::SetDefault()
{
    NativeCursor(CursorType::Arrow);
}

void Cursor::SetTextCursor()
{
    NativeCursor(CursorType::IBeam);
}

void Cursor::SetPointer()
{
    NativeCursor(CursorType::Hand);
}

void Cursor::SetResizeHorizontal()
{
    NativeCursor(CursorType::HResize);
}

void Cursor::SetResizeVertical()
{
    NativeCursor(CursorType::VResize);
}

void Cursor::SetWaitCursor()
{
    NativeCursor(CursorType::Wait);
}

void Cursor::SetNotAllowed()
{
    NativeCursor(CursorType::NotAllowed);
}
