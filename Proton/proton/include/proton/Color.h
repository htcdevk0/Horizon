#ifndef PROTON_COLOR_H
#define PROTON_COLOR_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"

class PROTON_API Color
{
public:
    float r, g, b, a;

    Color();
    Color(float red, float green, float blue, float alpha);

    static Color ColorRGBA(
        unsigned char red,
        unsigned char green,
        unsigned char blue,
        unsigned char alpha = 255);

    static Color Red() { return ColorRGBA(255, 0, 0); }
    static Color Green() { return ColorRGBA(0, 255, 0); }
    static Color Blue() { return ColorRGBA(0, 0, 255); }
    static Color Yellow() { return ColorRGBA(255, 255, 0); }
    static Color Cyan() { return ColorRGBA(0, 255, 255); }
    static Color Magenta() { return ColorRGBA(255, 0, 255); }
    static Color White() { return ColorRGBA(255, 255, 255); }
    static Color Black() { return ColorRGBA(0, 0, 0); }
    static Color Gray() { return ColorRGBA(128, 128, 128); }

    static Color LightGray() { return ColorRGBA(192, 192, 192); }
    static Color DarkGray() { return ColorRGBA(64, 64, 64); }
    static Color Silver() { return ColorRGBA(200, 200, 200); }
    static Color DimGray() { return ColorRGBA(105, 105, 105); }

    static Color Orange() { return ColorRGBA(255, 165, 0); }
    static Color Gold() { return ColorRGBA(255, 215, 0); }
    static Color Coral() { return ColorRGBA(255, 127, 80); }
    static Color Tomato() { return ColorRGBA(255, 99, 71); }
    static Color Salmon() { return ColorRGBA(250, 128, 114); }
    static Color LightSalmon() { return ColorRGBA(255, 160, 122); }
    static Color DarkOrange() { return ColorRGBA(255, 140, 0); }

    static Color LightBlue() { return ColorRGBA(173, 216, 230); }
    static Color SkyBlue() { return ColorRGBA(135, 206, 235); }
    static Color DeepSkyBlue() { return ColorRGBA(0, 191, 255); }
    static Color DodgerBlue() { return ColorRGBA(30, 144, 255); }
    static Color RoyalBlue() { return ColorRGBA(65, 105, 225); }
    static Color Navy() { return ColorRGBA(0, 0, 128); }
    static Color MidnightBlue() { return ColorRGBA(25, 25, 112); }

    static Color Lime() { return ColorRGBA(0, 255, 0); }
    static Color LimeGreen() { return ColorRGBA(50, 205, 50); }
    static Color ForestGreen() { return ColorRGBA(34, 139, 34); }
    static Color SeaGreen() { return ColorRGBA(46, 139, 87); }
    static Color SpringGreen() { return ColorRGBA(0, 255, 127); }
    static Color DarkGreen() { return ColorRGBA(0, 100, 0); }
    static Color Olive() { return ColorRGBA(128, 128, 0); }
    static Color OliveDrab() { return ColorRGBA(107, 142, 35); }

    static Color Brown() { return ColorRGBA(165, 42, 42); }
    static Color SaddleBrown() { return ColorRGBA(139, 69, 19); }
    static Color Sienna() { return ColorRGBA(160, 82, 45); }
    static Color Chocolate() { return ColorRGBA(210, 105, 30); }
    static Color Peru() { return ColorRGBA(205, 133, 63); }
    static Color SandyBrown() { return ColorRGBA(244, 164, 96); }
    static Color BurlyWood() { return ColorRGBA(222, 184, 135); }
    static Color Tan() { return ColorRGBA(210, 180, 140); }

    static Color Pink() { return ColorRGBA(255, 192, 203); }
    static Color LightPink() { return ColorRGBA(255, 182, 193); }
    static Color HotPink() { return ColorRGBA(255, 105, 180); }
    static Color DeepPink() { return ColorRGBA(255, 20, 147); }
    static Color Violet() { return ColorRGBA(238, 130, 238); }
    static Color Purple() { return ColorRGBA(128, 0, 128); }
    static Color Indigo() { return ColorRGBA(75, 0, 130); }
    static Color Orchid() { return ColorRGBA(218, 112, 214); }
    static Color Plum() { return ColorRGBA(221, 160, 221); }
    static Color Lavender() { return ColorRGBA(230, 230, 250); }

    static Color UIRed() { return ColorRGBA(220, 60, 60); }
    static Color UIGreen() { return ColorRGBA(60, 220, 60); }
    static Color UIBlue() { return ColorRGBA(60, 60, 220); }
    static Color UIYellow() { return ColorRGBA(220, 220, 60); }
    static Color UIPurple() { return ColorRGBA(180, 60, 220); }
    static Color UIOrange() { return ColorRGBA(255, 140, 0); }

    static Color MaterialRed() { return ColorRGBA(244, 67, 54); }
    static Color MaterialPink() { return ColorRGBA(233, 30, 99); }
    static Color MaterialPurple() { return ColorRGBA(156, 39, 176); }
    static Color MaterialDeepPurple() { return ColorRGBA(103, 58, 183); }
    static Color MaterialIndigo() { return ColorRGBA(63, 81, 181); }
    static Color MaterialBlue() { return ColorRGBA(33, 150, 243); }
    static Color MaterialLightBlue() { return ColorRGBA(3, 169, 244); }
    static Color MaterialCyan() { return ColorRGBA(0, 188, 212); }
    static Color MaterialTeal() { return ColorRGBA(0, 150, 136); }
    static Color MaterialGreen() { return ColorRGBA(76, 175, 80); }
    static Color MaterialLightGreen() { return ColorRGBA(139, 195, 74); }
    static Color MaterialLime() { return ColorRGBA(205, 220, 57); }
    static Color MaterialYellow() { return ColorRGBA(255, 235, 59); }
    static Color MaterialAmber() { return ColorRGBA(255, 193, 7); }
    static Color MaterialOrange() { return ColorRGBA(255, 152, 0); }
    static Color MaterialDeepOrange() { return ColorRGBA(255, 87, 34); }
    static Color MaterialBrown() { return ColorRGBA(121, 85, 72); }
    static Color MaterialGray() { return ColorRGBA(158, 158, 158); }
    static Color MaterialBlueGray() { return ColorRGBA(96, 125, 139); }

    static Color Transparent() { return ColorRGBA(0, 0, 0, 0); }
    static Color SemiTransparentWhite() { return ColorRGBA(255, 255, 255, 128); }
    static Color SemiTransparentBlack() { return ColorRGBA(0, 0, 0, 128); }

    static Color WinBlue() { return ColorRGBA(0, 120, 215); }
    static Color WinLightBlue() { return ColorRGBA(0, 153, 188); }
    static Color WinDarkBlue() { return ColorRGBA(0, 90, 158); }
    static Color WinGray() { return ColorRGBA(242, 242, 242); }
    static Color WinDarkGray() { return ColorRGBA(51, 51, 51); }

    static Color GitHubBlack() { return ColorRGBA(22, 27, 34); }
    static Color GitHubGray() { return ColorRGBA(33, 38, 45); }
    static Color GitHubBlue() { return ColorRGBA(13, 17, 23); }
    static Color GitHubGreen() { return ColorRGBA(35, 134, 54); }

    static Color DiscordBlurple() { return ColorRGBA(88, 101, 242); }
    static Color DiscordGreen() { return ColorRGBA(87, 242, 135); }
    static Color DiscordYellow() { return ColorRGBA(254, 231, 92); }
    static Color DiscordFuchsia() { return ColorRGBA(235, 69, 158); }
    static Color DiscordRed() { return ColorRGBA(237, 66, 69); }

    static Color NESRed() { return ColorRGBA(228, 0, 88); }
    static Color NESBlue() { return ColorRGBA(0, 88, 248); }
    static Color NESGreen() { return ColorRGBA(104, 136, 0); }
    static Color NESYellow() { return ColorRGBA(248, 216, 0); }

    static Color SummerSky() { return ColorRGBA(135, 206, 250); }
    static Color SummerGrass() { return ColorRGBA(124, 252, 0); }
    static Color AutumnOrange() { return ColorRGBA(255, 140, 0); }
    static Color AutumnBrown() { return ColorRGBA(160, 82, 45); }
    static Color WinterBlue() { return ColorRGBA(173, 216, 230); }
    static Color WinterWhite() { return ColorRGBA(245, 245, 245); }
    static Color SpringPink() { return ColorRGBA(255, 182, 193); }
};

#endif
#ifndef PROTON_COLOR_H
#define PROTON_COLOR_H

#include "PROTONExport.h"

class PROTON_API Color
{
public:
    float r, g, b, a;

    Color();
    Color(float red, float green, float blue, float alpha);

    static Color ColorRGBA(
        unsigned char red,
        unsigned char green,
        unsigned char blue,
        unsigned char alpha = 255);

    static Color Red() { return ColorRGBA(255, 0, 0); }
    static Color Green() { return ColorRGBA(0, 255, 0); }
    static Color Blue() { return ColorRGBA(0, 0, 255); }
    static Color Yellow() { return ColorRGBA(255, 255, 0); }
    static Color Cyan() { return ColorRGBA(0, 255, 255); }
    static Color Magenta() { return ColorRGBA(255, 0, 255); }
    static Color White() { return ColorRGBA(255, 255, 255); }
    static Color Black() { return ColorRGBA(0, 0, 0); }
    static Color Gray() { return ColorRGBA(128, 128, 128); }

    static Color LightGray() { return ColorRGBA(192, 192, 192); }
    static Color DarkGray() { return ColorRGBA(64, 64, 64); }
    static Color Silver() { return ColorRGBA(200, 200, 200); }
    static Color DimGray() { return ColorRGBA(105, 105, 105); }

    static Color Orange() { return ColorRGBA(255, 165, 0); }
    static Color Gold() { return ColorRGBA(255, 215, 0); }
    static Color Coral() { return ColorRGBA(255, 127, 80); }
    static Color Tomato() { return ColorRGBA(255, 99, 71); }
    static Color Salmon() { return ColorRGBA(250, 128, 114); }
    static Color LightSalmon() { return ColorRGBA(255, 160, 122); }
    static Color DarkOrange() { return ColorRGBA(255, 140, 0); }

    static Color LightBlue() { return ColorRGBA(173, 216, 230); }
    static Color SkyBlue() { return ColorRGBA(135, 206, 235); }
    static Color DeepSkyBlue() { return ColorRGBA(0, 191, 255); }
    static Color DodgerBlue() { return ColorRGBA(30, 144, 255); }
    static Color RoyalBlue() { return ColorRGBA(65, 105, 225); }
    static Color Navy() { return ColorRGBA(0, 0, 128); }
    static Color MidnightBlue() { return ColorRGBA(25, 25, 112); }

    static Color Lime() { return ColorRGBA(0, 255, 0); }
    static Color LimeGreen() { return ColorRGBA(50, 205, 50); }
    static Color ForestGreen() { return ColorRGBA(34, 139, 34); }
    static Color SeaGreen() { return ColorRGBA(46, 139, 87); }
    static Color SpringGreen() { return ColorRGBA(0, 255, 127); }
    static Color DarkGreen() { return ColorRGBA(0, 100, 0); }
    static Color Olive() { return ColorRGBA(128, 128, 0); }
    static Color OliveDrab() { return ColorRGBA(107, 142, 35); }

    static Color Brown() { return ColorRGBA(165, 42, 42); }
    static Color SaddleBrown() { return ColorRGBA(139, 69, 19); }
    static Color Sienna() { return ColorRGBA(160, 82, 45); }
    static Color Chocolate() { return ColorRGBA(210, 105, 30); }
    static Color Peru() { return ColorRGBA(205, 133, 63); }
    static Color SandyBrown() { return ColorRGBA(244, 164, 96); }
    static Color BurlyWood() { return ColorRGBA(222, 184, 135); }
    static Color Tan() { return ColorRGBA(210, 180, 140); }

    static Color Pink() { return ColorRGBA(255, 192, 203); }
    static Color LightPink() { return ColorRGBA(255, 182, 193); }
    static Color HotPink() { return ColorRGBA(255, 105, 180); }
    static Color DeepPink() { return ColorRGBA(255, 20, 147); }
    static Color Violet() { return ColorRGBA(238, 130, 238); }
    static Color Purple() { return ColorRGBA(128, 0, 128); }
    static Color Indigo() { return ColorRGBA(75, 0, 130); }
    static Color Orchid() { return ColorRGBA(218, 112, 214); }
    static Color Plum() { return ColorRGBA(221, 160, 221); }
    static Color Lavender() { return ColorRGBA(230, 230, 250); }

    static Color UIRed() { return ColorRGBA(220, 60, 60); }
    static Color UIGreen() { return ColorRGBA(60, 220, 60); }
    static Color UIBlue() { return ColorRGBA(60, 60, 220); }
    static Color UIYellow() { return ColorRGBA(220, 220, 60); }
    static Color UIPurple() { return ColorRGBA(180, 60, 220); }
    static Color UIOrange() { return ColorRGBA(255, 140, 0); }

    static Color MaterialRed() { return ColorRGBA(244, 67, 54); }
    static Color MaterialPink() { return ColorRGBA(233, 30, 99); }
    static Color MaterialPurple() { return ColorRGBA(156, 39, 176); }
    static Color MaterialDeepPurple() { return ColorRGBA(103, 58, 183); }
    static Color MaterialIndigo() { return ColorRGBA(63, 81, 181); }
    static Color MaterialBlue() { return ColorRGBA(33, 150, 243); }
    static Color MaterialLightBlue() { return ColorRGBA(3, 169, 244); }
    static Color MaterialCyan() { return ColorRGBA(0, 188, 212); }
    static Color MaterialTeal() { return ColorRGBA(0, 150, 136); }
    static Color MaterialGreen() { return ColorRGBA(76, 175, 80); }
    static Color MaterialLightGreen() { return ColorRGBA(139, 195, 74); }
    static Color MaterialLime() { return ColorRGBA(205, 220, 57); }
    static Color MaterialYellow() { return ColorRGBA(255, 235, 59); }
    static Color MaterialAmber() { return ColorRGBA(255, 193, 7); }
    static Color MaterialOrange() { return ColorRGBA(255, 152, 0); }
    static Color MaterialDeepOrange() { return ColorRGBA(255, 87, 34); }
    static Color MaterialBrown() { return ColorRGBA(121, 85, 72); }
    static Color MaterialGray() { return ColorRGBA(158, 158, 158); }
    static Color MaterialBlueGray() { return ColorRGBA(96, 125, 139); }

    static Color Transparent() { return ColorRGBA(0, 0, 0, 0); }
    static Color SemiTransparentWhite() { return ColorRGBA(255, 255, 255, 128); }
    static Color SemiTransparentBlack() { return ColorRGBA(0, 0, 0, 128); }

    static Color WinBlue() { return ColorRGBA(0, 120, 215); }
    static Color WinLightBlue() { return ColorRGBA(0, 153, 188); }
    static Color WinDarkBlue() { return ColorRGBA(0, 90, 158); }
    static Color WinGray() { return ColorRGBA(242, 242, 242); }
    static Color WinDarkGray() { return ColorRGBA(51, 51, 51); }

    static Color GitHubBlack() { return ColorRGBA(22, 27, 34); }
    static Color GitHubGray() { return ColorRGBA(33, 38, 45); }
    static Color GitHubBlue() { return ColorRGBA(13, 17, 23); }
    static Color GitHubGreen() { return ColorRGBA(35, 134, 54); }

    static Color DiscordBlurple() { return ColorRGBA(88, 101, 242); }
    static Color DiscordGreen() { return ColorRGBA(87, 242, 135); }
    static Color DiscordYellow() { return ColorRGBA(254, 231, 92); }
    static Color DiscordFuchsia() { return ColorRGBA(235, 69, 158); }
    static Color DiscordRed() { return ColorRGBA(237, 66, 69); }

    static Color NESRed() { return ColorRGBA(228, 0, 88); }
    static Color NESBlue() { return ColorRGBA(0, 88, 248); }
    static Color NESGreen() { return ColorRGBA(104, 136, 0); }
    static Color NESYellow() { return ColorRGBA(248, 216, 0); }

    static Color SummerSky() { return ColorRGBA(135, 206, 250); }
    static Color SummerGrass() { return ColorRGBA(124, 252, 0); }
    static Color AutumnOrange() { return ColorRGBA(255, 140, 0); }
    static Color AutumnBrown() { return ColorRGBA(160, 82, 45); }
    static Color WinterBlue() { return ColorRGBA(173, 216, 230); }
    static Color WinterWhite() { return ColorRGBA(245, 245, 245); }
    static Color SpringPink() { return ColorRGBA(255, 182, 193); }
};

#endif
