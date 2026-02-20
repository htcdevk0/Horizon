package io.matte;

import io.matte.Component;
import io.matte.internal.MouseBackend;

public enum Mouse {
    LEFT_CLICK,
    RIGHT_CLICK;

    public static final class Actions {

        private Actions() {}

        public static void holdOn(Mouse button, Component target, Runnable action) {
            if (target == null || action == null) {
                throw new IllegalArgumentException("[SODIUM] Target or action cannot be null");
            }

            MouseBackend.registerHold(button, target, action);
        }
        public static int[] getRealTimePos() {
            return MouseBackend.getMousePosition();
        }
    }
}
