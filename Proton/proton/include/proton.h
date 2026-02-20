#ifndef PROTON_H
#define PROTON_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "proton/PROTONExport.h"

#define PROTON_CPP_DEF
#ifdef PROTON_CPP_DEF
    #include <iostream>
    #include <string>
#endif
#ifdef PROTON_IMPL_INCLUDE
    #include <_proton_impl.h>
#endif

class Window;
class Sprite;
class Color;

class PROTON_API Drawable
{
public:
    virtual void Draw(Window *window) = 0;
    virtual int GetIndex() const = 0;
    virtual ~Drawable() = default;
};

enum class Key;

PROTON_API bool Init(int width, int height, const char *title, Window &window);
PROTON_API bool Init(int width, int height, const char *title);

PROTON_API bool IsRunning();
PROTON_API void Clear(const Color &color);
PROTON_API void Update();
PROTON_API void Shutdown();

PROTON_API void SetFullscreen(bool fullscreen);
PROTON_API bool IsFullscreen();

PROTON_API int CloseWindow(int code);

PROTON_API void Draw(Sprite &sprite);

PROTON_API void SetTargetFPS(float fps);
PROTON_API void LimitFPS();

PROTON_API void RegisterDrawable(Drawable *element);
PROTON_API void UnregisterDrawable(Drawable *element);
PROTON_API void DrawAll(Window *window = nullptr);

PROTON_API float Vsync();
PROTON_API bool KeyDown(Key key);
PROTON_API bool KeyPressed(Key key);
PROTON_API bool KeyReleased(Key key);
PROTON_API float GetWindowFramerate();

PROTON_API bool SetIcon(const std::string &iconPath);
PROTON_API void SetWindowResizable(bool canResize);
PROTON_API bool IsWindowResizable();
PROTON_API void SetWindowNullBorders(bool noBorders);
PROTON_API bool HasWindowNullBorders();
PROTON_API bool SetWindowCursor(const std::string &cursorImagePath);
PROTON_API void HideWindowCursor(bool hide);
PROTON_API void RestoreDefaultWindowCursor();
PROTON_API bool IsWindowCursorHidden();

#ifdef PROTON_IMPL
    #pragma once
    #include "proton/Sprite.h"
    #include "proton/Color.h"
    #include "proton/Input.h"
    #include "proton/Key.h"
    #include "proton/Frame.h"
    #include "proton/Label.h"
    #include "proton/Checkbox.h"
    #include "proton/TextBox.h"
#endif

#endif