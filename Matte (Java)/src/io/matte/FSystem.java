package io.matte;

import io.matte.Button;
import io.matte.Frame;
import io.matte.Window;
import io.matte.internal.SwingBackend;

public class FSystem {
    public static void loadImage(Frame frame, String path) {
        if (frame == null || path == null)
            return;

        frame.setBackgroundImage(path);
        SwingBackend.refresh(frame);
    }

    public static void loadImage(Button button, String path) {
        if (button == null || path == null)
            return;

        button.setBackgroundImage(path);
        SwingBackend.refresh(button);
    }

    public static void loadImage(Window window, String path) {
        if (window == null || path == null)
            return;

        window.setBackgroundImage(path);
        SwingBackend.refresh(window);
    }
}
