#ifndef PROTON_CURSOR_H
#define PROTON_CURSOR_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

#include "Window.h"
#include <GLFW/glfw3.h>

enum class CursorType
{
    Arrow,
    IBeam,
    Crosshair,
    Hand,
    HResize,
    VResize,
    AllResize,
    NotAllowed,
    Wait,
    Progress,
    PointingHand
};

class PROTON_API Cursor
{
private:
    static GLFWcursor *currentCursor;
    static CursorType currentType;

    static int GetGLFWCursorShape(CursorType type);

public:
    static void NativeCursor(CursorType type);

    static void CustomCursor(
        const unsigned char *pixels,
        int width,
        int height,
        int hotX = 0,
        int hotY = 0);

    static void Reset();

    static CursorType GetCurrentCursor();

    static void SetDefault();
    static void SetTextCursor();
    static void SetPointer();
    static void SetResizeHorizontal();
    static void SetResizeVertical();
    static void SetWaitCursor();
    static void SetNotAllowed();
};

#endif
