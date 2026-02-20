/**
 * Plays a sound using the native Java audio system.
 *
 * Supported formats:
 * - WAV (PCM only)
 *
 * MP3 is NOT supported by design.
 */
package io.matte;

import javax.sound.sampled.*;
import javax.swing.JFrame;

import io.matte.Window;
import io.matte.internal.SwingBackend;

import java.io.File;
import java.awt.event.WindowAdapter;
import java.awt.event.WindowEvent;

public final class Media {

    private Media() {
    }

    public static void playSound(Window window, String path) {
        validate(window, path);

        new Thread(() -> {
            try {
                Clip clip = loadClip(path);
                clip.start();
            } catch (Exception e) {
                throw new RuntimeException("[SODIUM] Failed to play sound", e);
            }
        }).start();
    }

    public static void infiniteSound(Window window, String path) {
        validate(window, path);

        new Thread(() -> {
            try {
                Clip clip = loadClip(path);
                clip.loop(Clip.LOOP_CONTINUOUSLY);

                JFrame frame = SwingBackend.getFrame(window);

                if (frame != null) {
                    frame.addWindowListener(new WindowAdapter() {
                        @Override
                        public void windowClosing(WindowEvent e) {
                            clip.stop();
                            clip.close();
                        }

                        @Override
                        public void windowClosed(WindowEvent e) {
                            clip.stop();
                            clip.close();
                        }
                    });
                }

            } catch (Exception e) {
                throw new RuntimeException("[SODIUM] Failed to play infinite sound", e);
            }
        }).start();
    }

    private static Clip loadClip(String path) throws Exception {
        File file = new File(path);

        if (!file.exists()) {
            throw new RuntimeException("[SODIUM] Sound file not found: " + path);
        }

        AudioInputStream stream = AudioSystem.getAudioInputStream(file);
        Clip clip = AudioSystem.getClip();
        clip.open(stream);
        return clip;
    }

    private static void validate(Window window, String path) {
        if (window == null) {
            throw new IllegalArgumentException("[SODIUM] Window cannot be null");
        }

        if (path == null || path.isEmpty()) {
            throw new IllegalArgumentException("[SODIUM] Sound path is invalid");
        }
    }
}
