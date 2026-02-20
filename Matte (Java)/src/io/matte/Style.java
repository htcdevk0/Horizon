package io.matte;

import io.matte.BorderType;
import io.matte.Color;
import io.matte.Component;

public class Style {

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

    public static void setCorners(Component widget, int radius) {
        if (widget != null) {
            widget.setCornerRadius(radius);
        }
    }

}
