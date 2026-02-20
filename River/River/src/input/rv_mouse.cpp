#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <river.h>

#define RV_TYPES
#include <_rv_types.h>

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

static int mouse_current[5] = {0};
static int mouse_previous[5] = {0};
static GLFWwindow *current_glfw_window = NULL;

static void mouse_button_callback(GLFWwindow *glfwWindow, int button, int action, int mods)
{
    (void)glfwWindow;
    (void)mods;

    int rvButton = -1;
    if (button == GLFW_MOUSE_BUTTON_LEFT)
        rvButton = RV_MOUSE_LEFT;
    else if (button == GLFW_MOUSE_BUTTON_RIGHT)
        rvButton = RV_MOUSE_RIGHT;
    else if (button == GLFW_MOUSE_BUTTON_MIDDLE)
        rvButton = RV_MOUSE_MIDDLE;
    else
        return;

    if (action == GLFW_PRESS)
        mouse_current[rvButton] = 1;
    else if (action == GLFW_RELEASE)
        mouse_current[rvButton] = 0;
}

RV_API void rvInitMouse(rvWindow *window)
{
    if (!window)
        return;

    current_glfw_window = rvGetGLFWWindow(window);

    if (current_glfw_window)
    {

        glfwSetMouseButtonCallback(current_glfw_window, mouse_button_callback);

        for (int i = 0; i < 5; i++)
        {
            int state = glfwGetMouseButton(current_glfw_window, i);
            mouse_current[i] = (state == GLFW_PRESS) ? 1 : 0;
            mouse_previous[i] = mouse_current[i];
        }
    }
}

RV_API void rvUpdateMouse()
{
    if (!current_glfw_window)
        return;

    for (int i = 0; i < 5; i++)
        mouse_previous[i] = mouse_current[i];

    for (int i = 0; i < 5; i++)
    {
        int state = glfwGetMouseButton(current_glfw_window, i);
        mouse_current[i] = (state == GLFW_PRESS) ? 1 : 0;
    }
}

RV_API float rvGetMouseX(rvWindow *window)
{
    (void)window;
    if (!current_glfw_window)
        return 0;

    double x, y;
    glfwGetCursorPos(current_glfw_window, &x, &y);
    return (float)x;
}

RV_API float rvGetMouseY(rvWindow *window)
{
    (void)window;
    if (!current_glfw_window)
        return 0;

    double x, y;
    glfwGetCursorPos(current_glfw_window, &x, &y);
    return (float)y;
}

RV_API void rvGetMousePos(rvWindow *window, float *x, float *y)
{
    (void)window;
    if (!current_glfw_window || !x || !y)
        return;

    double dx, dy;
    glfwGetCursorPos(current_glfw_window, &dx, &dy);
    *x = (float)dx;
    *y = (float)dy;
}

RV_API int rvMouseDown(rvWindow *window, rvMouseButton button)
{
    (void)window;
    if (button < 0 || button >= 5)
        return 0;
    return mouse_current[button] == 1;
}

RV_API int rvMousePressed(rvWindow *window, rvMouseButton button)
{
    (void)window;
    if (button < 0 || button >= 5)
        return 0;
    return mouse_current[button] == 1 && mouse_previous[button] == 0;
}

RV_API int rvMouseReleased(rvWindow *window, rvMouseButton button)
{
    (void)window;
    if (button < 0 || button >= 5)
        return 0;
    return mouse_current[button] == 0 && mouse_previous[button] == 1;
}
