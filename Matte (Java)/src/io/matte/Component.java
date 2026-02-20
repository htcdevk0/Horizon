package io.matte;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;

public class Component {
    private int x = -1;
    private int y = -1;
    private int width = 100;
    private int height = 30;
    private boolean manualBounds = false;
    private boolean visible = true;

    protected BorderType borderType = BorderType.NONE;
    protected Color borderColor = Color.BLACK;
    protected int borderSize = 0;

    private int cornerRadius = 0;

    private Color background = Color.GRAY;

    public Component() {
    }

    public Component setPosition(int x, int y) {
        this.x = x;
        this.y = y;
        this.manualBounds = true;
        return this;
    }

    public Component setSize(int width, int height) {
        if (width > 0)
            this.width = width;
        if (height > 0)
            this.height = height;
        this.manualBounds = true;
        return this;
    }

    public boolean hasManualBounds() {
        return manualBounds;
    }

    public int getX() {
        return x >= 0 ? x : 0;
    }

    public int getY() {
        return y >= 0 ? y : 0;
    }

    public int getWidth() {
        return width;
    }

    public int getHeight() {
        return height;
    }

    public Component setCornerRadius(int radius) {
        if (radius >= 0)
            this.cornerRadius = radius;
        return this;
    }

    public int getCornerRadius() {
        return cornerRadius;
    }

    public Component setBackgroundColor(Color color) {
        if (color != null)
            this.background = color;
        return this;
    }

    public Color getBackgroundColor() {
        return background;
    }

    public Component setVisible(boolean visible) {
        this.visible = visible;
        return this;
    }

    public boolean isVisible() {
        return visible;
    }

    public Component setBorder(BorderType type, Color color, int size) {
        this.borderType = type;
        this.borderColor = color;
        this.borderSize = size;
        return this;
    }

    public BorderType getBorderType() {
        return borderType;
    }

    public Color getBorderColor() {
        return borderColor;
    }

    public int getBorderSize() {
        return borderSize;
    }

}
