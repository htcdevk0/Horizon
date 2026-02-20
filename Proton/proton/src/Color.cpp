#include <proton/Color.h>

Color::Color() : r(0), g(0), b(0), a(1) {}

Color::Color(float red, float green, float blue, float alpha)
    : r(red), g(green), b(blue), a(alpha) {}

Color Color::ColorRGBA(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha)
{
    return Color(red / 255.0f, green / 255.0f, blue / 255.0f, alpha / 255.0f);
}