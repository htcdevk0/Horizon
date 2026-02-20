package io.matte;

import javax.swing.*;
import java.util.concurrent.CountDownLatch;

public class Tools {
    public static void wait(int milliseconds) {
        if (milliseconds <= 0) return;

        CountDownLatch latch = new CountDownLatch(1);
        Timer timer = new Timer(milliseconds, e -> latch.countDown());
        timer.setRepeats(false);
        timer.start();

        try {
            latch.await();
        } catch (InterruptedException ignored) {}
    }
}
