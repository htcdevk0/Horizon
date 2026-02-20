package io.matte;

import java.util.ArrayList;
import java.util.List;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;
import io.matte.Frame;

public class Frame extends Component {
    private final List<Component> components = new ArrayList<>();
    private final List<Component> children = new ArrayList<>();
    private boolean visible = true;
    private String imagePath = null;
    private Runnable onHoverEnter;
    private Runnable onHoverExit;
    private Hands currentHand = Hands.DEFAULT;
    private int opacity = 255;
    private Shadow shadow;

    public Frame() {
    }

    public Frame add(Component c) {
        children.add(c);
        return this;
    }

    public Frame insert(Component c) {
        children.add(c);
        return this;
    }

    public List<Component> getComponents() {
        return children;
    }

    public List<Component> getChildComponents() {
        return children;
    }

    @Override
    public Frame setPosition(int x, int y) {
        super.setPosition(x, y);
        return this;
    }

    @Override
    public Frame setSize(int width, int height) {
        super.setSize(width, height);
        return this;
    }

    @Override
    public Frame setCornerRadius(int radius) {
        super.setCornerRadius(radius);
        return this;
    }

    @Override
    public Frame setBackgroundColor(Color color) {
        super.setBackgroundColor(color);
        return this;
    }

    public Frame setVisible(boolean visible) {
        this.visible = visible;
        return this;
    }

    public boolean isVisible() {
        return visible;
    }

    public static void setBorders(
            Component widget,
            BorderType type,
            Color color,
            int size) {
        if (widget == null)
            return;
        if (size <= 0 || type == BorderType.NONE) {
            widget.setBorder(BorderType.NONE, Color.BLACK, 0);
            return;
        }

        widget.setBorder(type, color, size);
    }

    public Frame setBorder(BorderType type, Color color, int size) {
        this.borderType = type;
        this.borderColor = color;
        this.borderSize = size;
        return this;
    }

    public Frame setBackgroundImage(String path) {
        this.imagePath = path;
        return this;
    }

    public String getImagePath() {
        return imagePath;
    }

    public Frame onHover(Runnable enter, Runnable exit) {
        this.onHoverEnter = enter;
        this.onHoverExit = exit;
        return this;
    }

    public Runnable getOnHoverEnter() {
        return onHoverEnter;
    }

    public Runnable getOnHoverExit() {
        return onHoverExit;
    }

    public Frame setHand(Hands hand) {
        this.currentHand = hand;
        return this;
    }

    public Hands getHand() {
        return currentHand;
    }

    public Frame setShadow(Shadow shadow) {
        this.shadow = shadow;
        return this;
    }

    public boolean hasShadow() {
        return shadow != null;
    }

    public Shadow getShadow() {
        return shadow;
    }

    public Frame setOpacity(int value) {
        if (value < 0)
            value = 0;
        if (value > 255)
            value = 255;
        this.opacity = value;
        return this;
    }

    public int getOpacity() {
        return opacity;
    }

}
