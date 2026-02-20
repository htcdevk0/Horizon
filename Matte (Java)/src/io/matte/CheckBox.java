package io.matte;

import java.util.function.Consumer;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;

public class CheckBox extends Component {

    private boolean checked = false;
    private boolean visible = true;

    private Runnable onHoverEnter;
    private Runnable onHoverExit;

    private Consumer<Boolean> onChange;

    private Hands currentHand = Hands.DEFAULT;
    private boolean initialized = false;

    private int opacity = 255;
    private Shadow shadow;

    public CheckBox() {
        setSize(20, 20);
    }

    @Override
    public CheckBox setPosition(int x, int y) {
        super.setPosition(x, y);
        return this;
    }

    @Override
    public CheckBox setSize(int width, int height) {
        super.setSize(width, height);
        return this;
    }

    @Override
    public CheckBox setCornerRadius(int radius) {
        super.setCornerRadius(radius);
        return this;
    }

    @Override
    public CheckBox setBackgroundColor(Color color) {
        super.setBackgroundColor(color);
        return this;
    }

    public CheckBox setVisible(boolean visible) {
        this.visible = visible;
        return this;
    }

    @Override
    public boolean isVisible() {
        return visible;
    }

    public boolean isChecked() {
        return checked;
    }

    public CheckBox setChecked(boolean value) {
        this.checked = value;
        return this;
    }

    public CheckBox setCheckedInitial(boolean value) {
        this.checked = value;
        this.initialized = true;
        return this;
    }

    public void toggle() {
        this.checked = !this.checked;
    }

    public CheckBox onChange(Consumer<Boolean> listener) {
        this.onChange = listener;
        return this;
    }

    public Consumer<Boolean> getOnChange() {
        return onChange;
    }

    public CheckBox setBorder(BorderType type, Color color, int size) {
        this.borderType = type;
        this.borderColor = color;
        this.borderSize = size;
        return this;
    }

    public CheckBox onHover(Runnable enter, Runnable exit) {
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

    public CheckBox setHand(Hands hand) {
        this.currentHand = hand;
        return this;
    }

    public Hands getHand() {
        return currentHand;
    }
    
    public CheckBox setOpacity(int value) {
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
