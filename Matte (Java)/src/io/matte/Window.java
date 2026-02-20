package io.matte;

import java.util.ArrayList;
import java.util.List;

import io.matte.Color;
import io.matte.Component;
import io.matte.Icon;
import io.matte.Window;
import io.matte.internal.SwingBackend;

public class Window {
    public String title;
    public int width, height;
    private Color background = Color.WHITE;
    private List<Component> components = new ArrayList<>();
    private Icon icon;
    private boolean active = false;
    private boolean fullscreen = false;
    private boolean cursorVisible = true;
    private String backgroundImagePath;
    
    // NOVO: Lista de listeners de redimensionamento
    private List<Runnable> resizeListeners = new ArrayList<>();

    public Window setFullscreen(boolean mode) {
        this.fullscreen = mode;
        return this;
    }

    public boolean isFullscreen() {
        return fullscreen;
    }

    public Window(String title, int width, int height) {
        this.title = title;
        this.width = width;
        this.height = height;
    }

    public Window add(Component c) {
        components.add(c);
        return this;
    }

    public void show() {
        io.matte.internal.SwingBackend.show(this);
    }

    public String getTitle() {
        return title;
    }

    public int getWidth() {
        return width;
    }

    public int getHeight() {
        return height;
    }

    public Color getBackground() {
        return background;
    }

    public List<Component> getComponents() {
        return components;
    }

    public void setBackground(Color color) {
        this.background = color;
    }

    public void setIcon(Icon icon) {
        this.icon = icon;
        SwingBackend.setWindowIcon(this, icon);
    }

    public Icon getIcon() {
        return icon;
    }

    public static void windowResizable(Window w, boolean resizable) {
        SwingBackend.setResizable(w, resizable);
    }

    public void close() {
        active = false;
        io.matte.internal.SwingBackend.close(this);
        System.exit(0);
    }

    public void instaClose() {
        io.matte.internal.SwingBackend.close(this);
        System.exit(0);
    }

public void loop(Runnable action, int intervalMs) {
    SwingBackend.runLoop(this, action, intervalMs, 0);
}

public void loopDelayed(Runnable action, int intervalMs, int delayMs) {
    SwingBackend.runLoop(this, action, intervalMs, delayMs);
}

public void stopLoop() {
    SwingBackend.stopLoop(this);
}
    public void refresh(Component c) {
        io.matte.internal.SwingBackend.refresh(c);
    }

    public Window setCursorVisible(boolean visible) {
        this.cursorVisible = visible;
        io.matte.internal.SwingBackend.setCursorVisible(this, visible);
        return this;
    }

    public boolean isCursorVisible() {
        return cursorVisible;
    }

    public void setBackgroundImage(String path) {
        this.backgroundImagePath = path;
    }

    public String getBackgroundImage() {
        return backgroundImagePath;
    }
    
    // NOVOS MÉTODOS
    public void onResize(Runnable listener) {
        resizeListeners.add(listener);
    }
    
    public void fireResizeEvent() {
        for (Runnable listener : resizeListeners) {
            listener.run();
        }
    }
}