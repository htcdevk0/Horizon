package io.matte;

import java.awt.Font;
import java.util.ArrayList;
import java.util.List;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;
import io.matte.Shadow;

public class Button extends Component {
    private String text;
    private Runnable onClick;
    private Color color = Color.GRAY;
    private int fontWeight = Font.PLAIN;
    private int fontSize = 12;
    private boolean visible = true;
    private String imagePath = null;
    private List<Runnable> onHoverEnterListeners = new ArrayList<>();  // <-- LISTA
    private List<Runnable> onHoverExitListeners = new ArrayList<>();   // <-- LISTA
    private Hands currentHand = Hands.DEFAULT;
    private String fontPath = null;
    private int opacity = 255;
    private Shadow shadow;

    public Button(String text) {
        this.text = text;
    }

    @Override
    public Button setPosition(int x, int y) {
        super.setPosition(x, y);
        return this;
    }

    @Override
    public Button setSize(int width, int height) {
        super.setSize(width, height);
        return this;
    }

    @Override
    public Button setCornerRadius(int radius) {
        super.setCornerRadius(radius);
        return this;
    }

    @Override
    public Button setBackgroundColor(Color color) {
        super.setBackgroundColor(color);
        return this;
    }

    public Button onClick(Runnable action) {
        this.onClick = action;
        return this;
    }

    public Button color(Color color) {
        if (color != null)
            this.color = color;
        return this;
    }

    public Color getColor() {
        return color;
    }

    public String getText() {
        return text;
    }

    public Runnable getOnClick() {
        return onClick;
    }

    public Button setText(String ntext) {
        this.text = ntext;
        return this;
    }

    public Button fontWeight(int weight) {
        this.fontWeight = weight;
        return this;
    }

    public int getFontWeight() {
        return fontWeight;
    }

    public int getFontSize() {
        return fontSize;
    }

    public Button fontSize(int size) {
        this.fontSize = size;
        return this;
    }

    public Button setVisible(boolean visible) {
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

    public Button setBorder(BorderType type, Color color, int size) {
        this.borderType = type;
        this.borderColor = color;
        this.borderSize = size;
        return this;
    }

    public Button setBackgroundImage(String path) {
        this.imagePath = path;
        return this;
    }

    public String getImagePath() {
        return imagePath;
    }

    // MODIFICADO: agora ADICIONA em vez de SUBSTITUIR
    public Button onHover(Runnable enter, Runnable exit) {
        if (enter != null) this.onHoverEnterListeners.add(enter);
        if (exit != null) this.onHoverExitListeners.add(exit);
        return this;
    }

    // NOVO: executa todos os listeners de enter
    public void fireHoverEnter() {
        for (Runnable r : onHoverEnterListeners) {
            if (r != null) r.run();
        }
    }

    // NOVO: executa todos os listeners de exit
    public void fireHoverExit() {
        for (Runnable r : onHoverExitListeners) {
            if (r != null) r.run();
        }
    }

    // Mantido para compatibilidade (retorna o primeiro ou null)
    public Runnable getOnHoverEnter() {
        return onHoverEnterListeners.isEmpty() ? null : onHoverEnterListeners.get(0);
    }

    public Runnable getOnHoverExit() {
        return onHoverExitListeners.isEmpty() ? null : onHoverExitListeners.get(0);
    }

    public Button setHand(Hands hand) {
        this.currentHand = hand;
        return this;
    }

    public Hands getHand() {
        return currentHand;
    }

    public Button setFont(String path) {
        this.fontPath = path;
        return this;
    }

    public String getFontPath() {
        return fontPath;
    }

    public Button setShadow(Shadow shadow) {
        this.shadow = shadow;
        return this;
    }

    public boolean hasShadow() {
        return shadow != null;
    }

    public Shadow getShadow() {
        return shadow;
    }

    public Button setOpacity(int value) {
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