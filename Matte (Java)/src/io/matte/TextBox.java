package io.matte;

import java.awt.Font;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;

public class TextBox extends Component {

    private String text = "";
    private Color textColor = Color.WHITE;
    private int fontWeight = Font.PLAIN;
    private int fontSize = 14;
    private boolean visible = true;
    private String imagePath = null;
    private Hands currentHand = Hands.TEXT;
    private Runnable onHoverEnter;
    private Runnable onHoverExit;
    private String fontPath = null;
    private int opacity = 255;
    private Shadow shadow;

    public TextBox() {
    }

    @Override
    public TextBox setPosition(int x, int y) {
        super.setPosition(x, y);
        return this;
    }

    @Override
    public TextBox setSize(int width, int height) {
        super.setSize(width, height);
        return this;
    }

    @Override
    public TextBox setCornerRadius(int radius) {
        super.setCornerRadius(radius);
        return this;
    }

    @Override
    public TextBox setBackgroundColor(Color color) {
        super.setBackgroundColor(color);
        return this;
    }

    public TextBox color(Color color) {
        if (color != null)
            this.textColor = color;
        return this;
    }

    public Color getColor() {
        return textColor;
    }

    public TextBox fontWeight(int weight) {
        this.fontWeight = weight;
        return this;
    }

    public int getFontWeight() {
        return fontWeight;
    }

    public TextBox fontSize(int size) {
        this.fontSize = size;
        return this;
    }

    public int getFontSize() {
        return fontSize;
    }

    public TextBox setText(String text) {
        this.text = text != null ? text : "";
        return this;
    }

    public String getText() {
        return text;
    }

    public TextBox setVisible(boolean visible) {
        this.visible = visible;
        return this;
    }

    public boolean isVisible() {
        return visible;
    }

    public TextBox setBackgroundImage(String path) {
        this.imagePath = path;
        return this;
    }

    public String getImagePath() {
        return imagePath;
    }

    public TextBox setHand(Hands hand) {
        this.currentHand = hand;
        return this;
    }

    public Hands getHand() {
        return currentHand;
    }

    @Override
    public TextBox setBorder(BorderType type, Color color, int size) {
        super.setBorder(type, color, size);
        return this;
    }

    public TextBox onHover(Runnable enter, Runnable exit) {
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

    public TextBox setFont(String path) {
        this.fontPath = path;
        return this;
    }

    public String getFontPath() {
        return fontPath;
    }

    public TextBox setShadow(Shadow shadow) {
        this.shadow = shadow;
        return this;
    }

    public boolean hasShadow() {
        return shadow != null;
    }

    public Shadow getShadow() {
        return shadow;
    }

    public TextBox setOpacity(int value) {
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
