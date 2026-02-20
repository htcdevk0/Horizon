package io.matte;

import io.matte.Window;
import io.matte.internal.SwingBackend;

public class Properties {

    public static void windowResizable(Window w, boolean resizable) {
        SwingBackend.setResizable(w, resizable);
    }

    public static void fullscreenMode(Window w) {
        SwingBackend.toggleFullscreen(w);
    }

}
