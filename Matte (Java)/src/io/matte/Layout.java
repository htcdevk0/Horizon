package io.matte;

import javax.swing.JComponent;
import io.matte.internal.SwingBackend;

public final class Layout {

    private Layout() {}

public static int horizontalCentered(Window window, Component component) {
    int windowWidth = SwingBackend.getContentWidth(window);
    int componentWidth;
    
    if (component instanceof Label label) {
        // Calcula o tamanho do label na hora
        java.awt.image.BufferedImage tmp = new java.awt.image.BufferedImage(1, 1, java.awt.image.BufferedImage.TYPE_INT_ARGB);
        java.awt.Graphics2D g2 = tmp.createGraphics();
        
        java.awt.Font font;
        if (label.getLoadedFont() != null) {
            font = label.getLoadedFont();
        } else {
            font = new java.awt.Font("Arial", label.getFontWeight(), label.getFontSize());
        }
        g2.setFont(font);
        java.awt.FontMetrics fm = g2.getFontMetrics();
        
        int w = 0;
        for (String line : label.getText().split("\n")) {
            w = Math.max(w, fm.stringWidth(line));
        }
        g2.dispose();
        
        componentWidth = w;
    } else {
        componentWidth = component.getWidth();
    }
    
    return (windowWidth - componentWidth) / 2;
}

    public static int verticalCentered(Window window, Component component) {
        int windowHeight = SwingBackend.getContentHeight(window);
        int componentHeight;
        
        if (component instanceof Label) {
            JComponent jc = SwingBackend.getComponent(component);
            if (jc != null) {
                componentHeight = jc.getHeight();
            } else {
                componentHeight = component.getHeight();
            }
        } else {
            componentHeight = component.getHeight();
        }
        
        return (windowHeight - componentHeight) / 2;
    }

    public static void center(Window window, Component component) {
        component.setPosition(
            horizontalCentered(window, component),
            verticalCentered(window, component)
        );
    }
}