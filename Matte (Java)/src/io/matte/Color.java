package io.matte;

import io.matte.Color;

public class Color {
    public final int r, g, b, a; // adiciona alpha

    public static final Color BLACK = new Color(0, 0, 0, 255);
    public static final Color WHITE = new Color(255, 255, 255, 255);
    public static final Color RED = new Color(255, 0, 0, 255);
    public static final Color GREEN = new Color(0, 255, 0, 255);
    public static final Color BLUE = new Color(0, 0, 255, 255);
    public static final Color GRAY = new Color(128, 128, 128, 255);
    public static final Color TRANSPARENT = new Color(0, 0, 0, 0);

    public Color(int r, int g, int b, int a) {
        this.r = r;
        this.g = g;
        this.b = b;
        this.a = a;
    }

    public Color(int r, int g, int b) {
        this(r, g, b, 255);
    }

    public static Color decode(String hex) {
        if (hex.startsWith("#"))
            hex = hex.substring(1);

        int rgb = Integer.parseInt(hex, 16);
        if (hex.length() == 8) {
            return new Color(
                    (rgb >> 24) & 0xFF,
                    (rgb >> 16) & 0xFF,
                    (rgb >> 8) & 0xFF,
                    rgb & 0xFF
            );
        } else {
            return new Color(
                    (rgb >> 16) & 0xFF,
                    (rgb >> 8) & 0xFF,
                    rgb & 0xFF
            );
        }
    }
}
