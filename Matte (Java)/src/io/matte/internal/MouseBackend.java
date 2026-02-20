package io.matte.internal;

import java.awt.*;
import java.awt.event.*;

import io.matte.Component;
import io.matte.Mouse;
import io.matte.internal.SwingBackend;

public final class MouseBackend {

    private static boolean leftDown = false;
    private static boolean rightDown = false;

    private MouseBackend() {
    }

    public static void registerHold(Mouse button, Component target, Runnable action) {

        java.awt.Component awt = SwingBackend.getComponent(target);

        if (awt == null) {
            throw new RuntimeException("[SODIUM] Backend component not found");
        }

        awt.addMouseListener(new MouseAdapter() {

            @Override
            public void mousePressed(MouseEvent e) {
                if (button == Mouse.LEFT_CLICK && e.getButton() == MouseEvent.BUTTON1) {
                    leftDown = true;
                }
                if (button == Mouse.RIGHT_CLICK && e.getButton() == MouseEvent.BUTTON3) {
                    rightDown = true;
                }
            }

            @Override
            public void mouseReleased(MouseEvent e) {
                if (e.getButton() == MouseEvent.BUTTON1)
                    leftDown = false;
                if (e.getButton() == MouseEvent.BUTTON3)
                    rightDown = false;
            }
        });

        new Thread(() -> {
            while (true) {
                try {
                    Thread.sleep(16);
                } catch (InterruptedException ignored) {
                }

                if (button == Mouse.LEFT_CLICK && leftDown)
                    action.run();
                if (button == Mouse.RIGHT_CLICK && rightDown)
                    action.run();
            }
        }, "Sodium-Mouse-Hold").start();
    }

    public static int[] getMousePosition() {
        PointerInfo info = MouseInfo.getPointerInfo();
        Point p = info.getLocation();
        return new int[] { p.x, p.y };
    }
}
