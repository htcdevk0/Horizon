#include "proton/Label.h"
#include "proton/Input.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <glad/glad.h>
#include <iostream>
#include <cmath>

std::map<std::string, std::map<unsigned int, Label::Character>> Label::loadedFonts;

Label::Label(const std::string &text, const std::string &fontPath, float fontSize)
    : text(text),
      x(0.0f),
      y(0.0f),
      fontSize(fontSize),
      color(Color::White()),
      linkedWindow(nullptr),
      fontPath(fontPath),
      shaderProgram(0),
      VAO(0),
      VBO(0),
      characters(nullptr),
      isHovered(false),
      wasHoveredLastFrame(false),
      visible(true)
{
    loadFont(fontPath, fontSize);
    characters = &loadedFonts[fontPath + std::to_string((int)fontSize)];

    Input::RegisterForHover(this);
}

Label::~Label()
{
    if (VAO)
        glDeleteVertexArrays(1, &VAO);
    if (VBO)
        glDeleteBuffers(1, &VBO);
}

bool Label::loadFont(const std::string &fontPath, float size)
{
    std::string key = fontPath + std::to_string((int)size);
    if (loadedFonts.count(key))
        return true;

    FT_Library ft;
    if (FT_Init_FreeType(&ft))
    {
        std::cerr << "Failed to init FreeType\n";
        return false;
    }

    FT_Face face;
    if (FT_New_Face(ft, fontPath.c_str(), 0, &face))
    {
        std::cerr << "Failed to load font: " << fontPath << "\n";
        FT_Done_FreeType(ft);
        return false;
    }

    FT_Set_Pixel_Sizes(face, 0, (int)size);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    std::map<unsigned int, Character> chars;

    for (unsigned char c = 32; c < 128; c++)
    {
        if (FT_Load_Char(face, c, FT_LOAD_RENDER))
            continue;

        unsigned int tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);

        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            face->glyph->bitmap.width,
            face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            face->glyph->bitmap.buffer);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        Character character{
            tex,
            (float)face->glyph->bitmap.width,
            (float)face->glyph->bitmap.rows,
            (float)face->glyph->bitmap_left,
            (float)face->glyph->bitmap_top,
            (float)(face->glyph->advance.x >> 6)};

        chars.insert({c, character});
    }

    loadedFonts[key] = chars;

    FT_Done_Face(face);
    FT_Done_FreeType(ft);

    return true;
}

void Label::SetPosition(float newX, float newY)
{
    x = newX;
    y = newY;
}

void Label::Move(float dx, float dy)
{
    x += dx;
    y += dy;
}

void Label::Draw(Window *specificWindow)
{
    if (!visible)
        return;
}

void Label::SetText(const std::string &newText)
{
    text = newText;
}

void Label::SetFontSize(float size)
{
    fontSize = size;
    loadFont(fontPath, fontSize);
    characters = &loadedFonts[fontPath + std::to_string((int)fontSize)];
}

void Label::SetColor(const Color &col)
{
    color = col;
}

void Label::LinkWindow(Window &window)
{
    linkedWindow = &window;
}

void Label::UnlinkWindow()
{
    linkedWindow = nullptr;
}

Window *Label::GetLinkedWindow() const
{
    return linkedWindow;
}

float Label::GetX() const { return x; }
float Label::GetY() const { return y; }

float Label::GetWidth() const
{
    float width = 0.0f;
    for (char c : text)
        width += (*characters)[c].advance;
    return width;
}

float Label::GetHeight() const
{
    return fontSize;
}

const std::string &Label::GetText() const { return text; }
const Color &Label::GetColor() const { return color; }
float Label::GetFontSize() const { return fontSize; }

void Label::ClearHoverCallbacks()
{
    onHoverEnterCallbacks.clear();
    onHoverExitCallbacks.clear();
}

bool Label::IsHovered() const
{
    return isHovered;
}

void Label::SetHovered(bool hovered)
{
    isHovered = hovered;
}

void Label::OnHoverEnter(std::function<void()> callback)
{
    onHoverEnterCallbacks.push_back(callback);
}

void Label::OnHoverExit(std::function<void()> callback)
{
    onHoverExitCallbacks.push_back(callback);
}

bool Label::CheckHoverAndNotify(float mouseX, float mouseY)
{
    bool hoveredNow = IsMouseOver(mouseX, mouseY);

    if (hoveredNow && !wasHoveredLastFrame)
    {
        for (auto &cb : onHoverEnterCallbacks)
            if (cb)
                cb();
    }
    else if (!hoveredNow && wasHoveredLastFrame)
    {
        for (auto &cb : onHoverExitCallbacks)
            if (cb)
                cb();
    }

    wasHoveredLastFrame = hoveredNow;
    isHovered = hoveredNow;

    return hoveredNow;
}

bool Label::IsMouseOver(float mouseX, float mouseY) const
{
    return mouseX >= x &&
           mouseX <= x + GetWidth() &&
           mouseY >= y &&
           mouseY <= y + GetHeight();
}

void Label::SetVisible(bool isVisible)
{
    visible = isVisible;
}

bool Label::IsVisible() const
{
    return visible;
}
