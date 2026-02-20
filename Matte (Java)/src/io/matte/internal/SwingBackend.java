package io.matte.internal;

import javax.imageio.ImageIO;
import javax.swing.*;

import io.matte.BorderType;
import io.matte.Button;
import io.matte.CheckBox;
import io.matte.Color;
import io.matte.Component;
import io.matte.Frame;
import io.matte.Icon;
import io.matte.Label;
import io.matte.Shadow;
import io.matte.TextBox;
import io.matte.Window;

import java.awt.*;
import java.awt.event.KeyAdapter;
import java.awt.event.KeyEvent;
import java.awt.image.BufferedImage;
import java.io.File;
import java.io.IOException;
import java.net.URL;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

public final class SwingBackend {

    private static final Map<Window, JFrame> windows = new HashMap<>();
    private static final Map<Component, JComponent> components = new HashMap<>();
    private static final Map<Window, String> pendingIconPaths = new HashMap<>();
    private static final Map<Window, List<Runnable>> pendingActions = new HashMap<>();
    private static final Map<Window, Boolean> pendingResizable = new HashMap<>();
    private static final Map<Integer, Boolean> keyStates = new HashMap<>();
    private static final Map<Window, Timer> loopTimers = new HashMap<>();
    private final List<Runnable> closeListeners = new ArrayList<>();
    private static final Map<Window, Dimension> initialWindowSizes = new HashMap<>();
    private static boolean isMaximizing = false;

    // ==================== NOVO: BaseBounds ====================
    private static final class BaseBounds {
        final int x, y, width, height;
        BaseBounds(int x, int y, int width, int height) {
            this.x = x;
            this.y = y;
            this.width = width;
            this.height = height;
        }
    }
    private static final Map<Component, BaseBounds> baseBounds = new HashMap<>();

    // ==================== Métodos de acesso à janela ====================
    public static int getWindowWidth(Window window) {
        return window.width;
    }

    public static int getWindowHeight(Window window) {
        return window.height;
    }

    public static void setWindowWidth(Window window, int width) {
        JFrame frame = windows.get(window);
        if (frame != null) {
            frame.setSize(width, frame.getHeight());
        } else {
            window.width = width;
        }
    }

    public static void setWindowHeight(Window window, int height) {
        JFrame frame = windows.get(window);
        if (frame != null) {
            frame.setSize(frame.getWidth(), height);
        } else {
            window.height = height;
        }
    }

    // ==================== show ====================
    public static void show(Window w) {
    SwingUtilities.invokeLater(() -> {
        JFrame f = new JFrame(w.getTitle());
        f.setDefaultCloseOperation(JFrame.EXIT_ON_CLOSE);

        if (w.isFullscreen()) {
            f.setUndecorated(true);
            f.setExtendedState(JFrame.MAXIMIZED_BOTH);
        } else {
            f.setSize(w.getWidth(), w.getHeight());
            initialWindowSizes.put(w, new Dimension(w.getWidth(), w.getHeight()));
        }

        f.addKeyListener(new KeyAdapter() {
            @Override
            public void keyPressed(KeyEvent e) {
                keyStates.put(e.getKeyCode(), true);
            }

            @Override
            public void keyReleased(KeyEvent e) {
                keyStates.put(e.getKeyCode(), false);
            }
        });

        // ✅ ÚNICO LISTENER DE RESIZE (sem aninhamento)
        f.addComponentListener(new java.awt.event.ComponentAdapter() {
            @Override
            public void componentResized(java.awt.event.ComponentEvent e) {
                if (isMaximizing) return;

                int newWidth = f.getContentPane().getWidth();
                int newHeight = f.getContentPane().getHeight();

                w.width = newWidth;
                w.height = newHeight;

                if (!w.isFullscreen() && initialWindowSizes.containsKey(w)) {
                    Dimension baseSize = initialWindowSizes.get(w);
                    double scaleX = (double) newWidth / baseSize.width;
                    double scaleY = (double) newHeight / baseSize.height;
                    scaleComponents(w, scaleX, scaleY);
                }

                w.fireResizeEvent();
            }
        });

        JPanel mainPanel = new JPanel(null) {
            @Override
            protected void paintComponent(Graphics g) {
                super.paintComponent(g);
                Graphics2D g2 = (Graphics2D) g.create();
                if (w.getBackgroundImage() != null) {
                    java.awt.Image img = loadAwtImage(w.getBackgroundImage());
                    if (img != null) {
                        g2.drawImage(img, 0, 0, getWidth(), getHeight(), null);
                    } else {
                        g2.setColor(toAwtColor(w.getBackground()));
                        g2.fillRect(0, 0, getWidth(), getHeight());
                    }
                } else {
                    g2.setColor(toAwtColor(w.getBackground()));
                    g2.fillRect(0, 0, getWidth(), getHeight());
                }
                g2.dispose();
            }
        };
        mainPanel.setOpaque(true);
        f.setContentPane(mainPanel);
        windows.put(w, f);

        if (w.getIcon() != null) {
            BufferedImage img = loadImage(w.getIcon().getPath());
            if (img != null)
                f.setIconImage(img);
        }

        for (Component c : w.getComponents()) {
            JComponent jc = create(c);
            
            // Calcular padding da mesma forma que no applyBounds
            int pad = 0;
            if (c instanceof Button b && b.hasShadow()) pad = 8;
            else if (c instanceof Frame frame && frame.hasShadow()) pad = 8;
            else if (c instanceof TextBox t && t.hasShadow()) pad = 8;
            
            // Aplicar posição com o mesmo cálculo do applyBounds
            jc.setLocation(c.getX() - pad, c.getY() - pad);
            
            // Registra bounds base após criação
            baseBounds.put(c, new BaseBounds(c.getX(), c.getY(), c.getWidth(), c.getHeight()));
            
            mainPanel.add(jc);
        }

        setCursorVisible(w, w.isCursorVisible());
        f.setVisible(true);

        Boolean resizable = pendingResizable.remove(w);
        if (resizable != null)
            f.setResizable(resizable);
    });
}

    // ==================== scaleComponents usando BaseBounds ====================
    private static void scaleComponents(Window parent, double scaleX, double scaleY) {
        for (Component c : parent.getComponents()) {
            BaseBounds base = baseBounds.get(c);
            if (base == null) continue;

            int newX = (int) Math.round(base.x * scaleX);
            int newY = (int) Math.round(base.y * scaleY);
            int newW = (int) Math.round(base.width * scaleX);
            int newH = (int) Math.round(base.height * scaleY);

            c.setPosition(newX, newY);
            c.setSize(newW, newH);

            if (c instanceof Frame) {
                scaleComponents((Frame) c, scaleX, scaleY);
            }

            refresh(c);
        }
    }

    private static void scaleComponents(Frame parent, double scaleX, double scaleY) {
        for (Component c : parent.getComponents()) {
            BaseBounds base = baseBounds.get(c);
            if (base == null) continue;

            int newX = (int) Math.round(base.x * scaleX);
            int newY = (int) Math.round(base.y * scaleY);
            int newW = (int) Math.round(base.width * scaleX);
            int newH = (int) Math.round(base.height * scaleY);

            c.setPosition(newX, newY);
            c.setSize(newW, newH);

            if (c instanceof Frame) {
                scaleComponents((Frame) c, scaleX, scaleY);
            }

            refresh(c);
        }
    }

    // ==================== Outros métodos (setWindowIcon, loadImage, etc.) ====================
    public static void setWindowIcon(Window window, Icon icon) {
        JFrame frame = windows.get(window);
        if (frame != null && icon != null) {
            BufferedImage bimg = loadImage(icon.getPath());
            if (bimg != null) {
                frame.setIconImage(bimg);
                return;
            }
            Image img = Toolkit.getDefaultToolkit().getImage(icon.getPath());
            frame.setIconImage(img);
        } else {
            if (icon != null) {
                pendingIconPaths.put(window, icon.getPath());
            }
        }
    }

    private static BufferedImage loadImage(String path) {
        if (path == null) return null;
        try {
            File f = new File(path);
            if (f.exists()) {
                BufferedImage img = ImageIO.read(f);
                if (img != null) return img;
            }
        } catch (IOException ignored) {}
        try {
            URL res = SwingBackend.class.getResource(path.startsWith("/") ? path : "/" + path);
            if (res != null) {
                BufferedImage img = ImageIO.read(res);
                if (img != null) return img;
            }
        } catch (IOException ignored) {}
        try {
            Image tkImg = Toolkit.getDefaultToolkit().getImage(path);
            if (tkImg != null) {
                MediaTracker tracker = new MediaTracker(new java.awt.Container());
                tracker.addImage(tkImg, 0);
                try { tracker.waitForAll(); } catch (InterruptedException ignored) {}
                int w = tkImg.getWidth(null), h = tkImg.getHeight(null);
                if (w > 0 && h > 0) {
                    BufferedImage buf = new BufferedImage(w, h, BufferedImage.TYPE_INT_ARGB);
                    Graphics2D g2 = buf.createGraphics();
                    g2.drawImage(tkImg, 0, 0, null);
                    g2.dispose();
                    return buf;
                }
            }
        } catch (Throwable ignored) {}
        return null;
    }

    private static Font loadFont(Button b) {
        try {
            if (b.getFontPath() != null) {
                Font base = Font.createFont(Font.TRUETYPE_FONT, new File(b.getFontPath()));
                GraphicsEnvironment.getLocalGraphicsEnvironment().registerFont(base);
                return base.deriveFont(b.getFontWeight(), (float) b.getFontSize());
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return new Font("Arial", b.getFontWeight(), b.getFontSize());
    }

    private static Font textBoxLoadFont(TextBox tf) {
        try {
            if (tf.getFontPath() != null) {
                Font base = Font.createFont(Font.TRUETYPE_FONT, new File(tf.getFontPath()));
                GraphicsEnvironment.getLocalGraphicsEnvironment().registerFont(base);
                return base.deriveFont(tf.getFontWeight(), (float) tf.getFontSize());
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
        return new Font("Arial", tf.getFontWeight(), tf.getFontSize());
    }

    public static JFrame getFrame(Window window) {
        return windows.get(window);
    }

    private static void applyBounds(Component c, JComponent jc) {
        int pad = 0;
        if (c instanceof Button b && b.hasShadow()) pad = 8;
        else if (c instanceof Frame f && f.hasShadow()) pad = 8;
        else if (c instanceof TextBox t && t.hasShadow()) pad = 8;
        jc.setBounds(c.getX() - pad, c.getY() - pad, c.getWidth() + pad * 2, c.getHeight() + pad * 2);
    }

public static void refresh(Component c) {
    JComponent jc = components.get(c);
    if (jc == null) return;
    SwingUtilities.invokeLater(() -> {
        jc.setVisible(c.isVisible());
        applyBounds(c, jc);
        
        if (c instanceof Label l) {
            // NÃO tenta fazer cast para JLabel - apenas repaint
            jc.repaint();

        }
        else if (c instanceof Frame f && jc instanceof JPanel) {
            jc.setBackground(toAwtColor(f.getBackgroundColor()));
        }
        else if (c instanceof Button b && jc instanceof JButton jb) {
            jb.setText(b.getText());
            jb.setFont(loadFont(b));
            jb.setForeground(toAwtColor(b.getColor()));
        }
        else if (c instanceof TextBox t && jc instanceof JTextField tf) {
            tf.setText(t.getText());
            tf.setFont(textBoxLoadFont(t));
            tf.setForeground(toAwtColor(t.getColor()));
        }
        
        jc.revalidate();
        jc.repaint();
    });
}

    public static void refresh(Window w) {
        JFrame frame = windows.get(w);
        if (frame != null) {
            SwingUtilities.invokeLater(frame::repaint);
        }
    }

    public static void repaint(Component c) {
        JComponent jc = components.get(c);
        if (jc == null) return;
        SwingUtilities.invokeLater(() -> {
            applyBounds(c, jc);
            jc.setVisible(c.isVisible());
            if (c instanceof Frame f && jc instanceof JPanel) {
                if (f.getBackgroundColor() != null) {
                    jc.setBackground(toAwtColor(f.getBackgroundColor()));
                    jc.setOpaque(true);
                }
            } else if (c instanceof Label) {
    // Atualiza tamanho baseado no novo texto/fonte
    Dimension newSize = jc.getPreferredSize();
    jc.setSize(newSize);
    applyBounds(c, jc);
    jc.repaint();
}else if (c instanceof Button b && jc instanceof JButton jb) {
                jb.setText(b.getText());
                jb.setForeground(toAwtColor(b.getColor()));
                jb.setFont(loadFont(b));
                if (b.getBackgroundColor() != null) {
                    jb.setBackground(toAwtColor(b.getBackgroundColor()));
                    jb.setOpaque(true);
                }
            } else if (c instanceof TextBox t && jc instanceof JTextField tf) {
                tf.setText(t.getText());
                tf.setForeground(toAwtColor(t.getColor()));
                tf.setFont(textBoxLoadFont(t));
                if (t.getBackgroundColor() != null) {
                    tf.setBackground(toAwtColor(t.getBackgroundColor()));
                    tf.setOpaque(true);
                }
            } else if (c instanceof CheckBox) {
                jc.repaint();
            }
            jc.revalidate();
            jc.repaint();
        });
    }

    public static void labelRefresh(Component c) {
        JComponent jc = components.get(c);
        if (jc == null) return;
        SwingUtilities.invokeLater(() -> {
            jc.setBounds(c.getX(), c.getY(), c.getWidth(), c.getHeight());
            if (c instanceof Frame f && jc instanceof JPanel) {
                jc.setBackground(toAwtColor(f.getBackgroundColor()));
            }
            if (c instanceof Label l && jc instanceof JLabel jl) {
                jl.setText(l.getText());
            }
            jc.revalidate();
            jc.repaint();
        });
    }

    public static boolean isKeyPressed(int keyCode) {
        return keyStates.getOrDefault(keyCode, false);
    }

public static void runLoop(Window w, Runnable action, int intervalMs, int delayMs) {
    SwingUtilities.invokeLater(() -> {
        if (!windows.containsKey(w)) return;

        // Para loop anterior, se existir
        Timer old = loopTimers.remove(w);
        if (old != null) old.stop();

        Timer timer = new Timer(intervalMs, e -> action.run());
        timer.setInitialDelay(Math.max(0, delayMs));
        timer.start();

        loopTimers.put(w, timer);
    });
}

public static void stopLoop(Window w) {
    SwingUtilities.invokeLater(() -> {
        Timer t = loopTimers.remove(w);
        if (t != null) t.stop();
    });
}


    private static String toHtml(String text) {
        if (text == null) return "";
        return "<html>" + text.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;").replace("\n", "<br>").replace("  ", "&nbsp;&nbsp;") + "</html>";
    }

    // ==================== create com registro de BaseBounds ====================
    private static JComponent create(Component c) {
if (c instanceof Label l) {
    // CRIA UM BUFFER TEMPORÁRIO PARA CALCULAR TAMANHO
    BufferedImage tmp = new BufferedImage(1, 1, BufferedImage.TYPE_INT_ARGB);
    Graphics2D g2 = tmp.createGraphics();
    
    Font font;
    if (l.getLoadedFont() != null) {
        font = l.getLoadedFont();
    } else {
        font = new Font("Arial", l.getFontWeight(), l.getFontSize());
    }
    g2.setFont(font);
    FontMetrics fm = g2.getFontMetrics();
    
    int w = 0, h = 0;
    for (String line : l.getText().split("\n")) {
        w = Math.max(w, fm.stringWidth(line));
        h += fm.getHeight();
    }
    g2.dispose();
    
    // SETA O TAMANHO NO COMPONENTE MATTE
    l.setSize(w, h);
    
    JComponent label = new JComponent() {
        @Override
        protected void paintComponent(Graphics g) {
            Graphics2D g2 = (Graphics2D) g.create();
            g2.setRenderingHint(RenderingHints.KEY_TEXT_ANTIALIASING, RenderingHints.VALUE_TEXT_ANTIALIAS_ON);
            g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

            Font currentFont;
            if (l.getLoadedFont() != null) {
                currentFont = l.getLoadedFont();
            } else {
                currentFont = new Font("Arial", l.getFontWeight(), l.getFontSize());
            }
            g2.setFont(currentFont);
            
            g2.setColor(new java.awt.Color(
                l.getColor().r, 
                l.getColor().g, 
                l.getColor().b, 
                l.getOpacity()
            ));

            FontMetrics fm = g2.getFontMetrics();
            int x = 0;
            int y = fm.getAscent();
            
            for (String line : l.getText().split("\n")) {
                g2.drawString(line, x, y);
                y += fm.getHeight();
            }
            g2.dispose();
        }
        
        @Override
        public Dimension getPreferredSize() {
            return new Dimension(l.getWidth(), l.getHeight());
        }
    };
    
    label.setVisible(l.isVisible());
    label.setOpaque(false);
    label.setSize(w, h);
    
    components.put(c, label);
    return label;
}
        if (c instanceof Button b) {
            JButton jb = new JButton() {
                @Override
                protected void paintComponent(Graphics g) {
                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

                    int bw = b.getWidth();
                    int bh = b.getHeight();
                    int r = b.getCornerRadius();
                    int pad = b.hasShadow() ? 8 : 0;
                    int w = getWidth();
                    int h = getHeight();

                    g2.setColor(getParent().getBackground());
                    g2.fillRect(0, 0, w, h);

                    int alpha = Math.max(0, Math.min(255, b.getOpacity()));

                    if (b.hasShadow()) {
                        Shadow s = b.getShadow();
                        int offset = s.getOffset();
                        int sx = pad;
                        int sy = pad;
                        switch (s.getDirection()) {
                            case LEFT -> sx -= offset;
                            case RIGHT -> sx += offset;
                            case UPPER -> sy -= offset;
                            case DOWN -> sy += offset;
                        }
                        g2.setColor(new java.awt.Color(0, 0, 0, s.getOpacity()));
                        g2.fillRoundRect(sx, sy, bw, bh, r, r);
                    }

                    Color bg = b.getBackgroundColor();
                    g2.setColor(new java.awt.Color(bg.r, bg.g, bg.b, alpha));
                    g2.fillRoundRect(pad, pad, bw, bh, r, r);

                    g2.setFont(getFont());
                    FontMetrics fm = g2.getFontMetrics();
                    int textWidth = fm.stringWidth(b.getText());
                    int textHeight = fm.getAscent();
                    int tx = pad + (bw - textWidth) / 2;
                    int ty = pad + (bh + textHeight) / 2 - 2;
                    Color txt = b.getColor();
                    g2.setColor(new java.awt.Color(txt.r, txt.g, txt.b, alpha));
                    g2.drawString(b.getText(), tx, ty);

                    g2.dispose();
                }

                @Override
                protected void paintBorder(Graphics g) {
                    int bs = b.getBorderSize();
                    BorderType type = b.getBorderType();
                    if (bs <= 0 || type == BorderType.NONE) return;

                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
                    int bw = getWidth();
                    int bh = getHeight();
                    int r = b.getCornerRadius();
                    java.awt.Color bc = new java.awt.Color(b.getBorderColor().r, b.getBorderColor().g, b.getBorderColor().b, 255);
                    g2.setColor(bc);
                    g2.setStroke(new BasicStroke(bs));
                    int off = bs / 2;
                    if (r > 0) {
                        g2.drawRoundRect(off, off, bw - bs, bh - bs, r, r);
                    } else {
                        g2.drawRect(off, off, bw - bs, bh - bs);
                    }
                    g2.dispose();
                }
            };

                jb.addMouseListener(new java.awt.event.MouseAdapter() {
        @Override
        public void mouseEntered(java.awt.event.MouseEvent e) {
            b.fireHoverEnter();  // <-- CHAMA TODOS OS LISTENERS
        
            switch (b.getHand()) {
                case POINTER -> jb.setCursor(new Cursor(Cursor.HAND_CURSOR));
                case TEXT    -> jb.setCursor(new Cursor(Cursor.TEXT_CURSOR));
                case WAIT    -> jb.setCursor(new Cursor(Cursor.WAIT_CURSOR));
                case CROSS   -> jb.setCursor(new Cursor(Cursor.CROSSHAIR_CURSOR));
                default      -> jb.setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
            }
        }
    
        @Override
        public void mouseExited(java.awt.event.MouseEvent e) {
            b.fireHoverExit();  // <-- CHAMA TODOS OS LISTENERS
            jb.setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
        }
    });

            jb.setOpaque(false);
            jb.setContentAreaFilled(false);
            jb.setBorderPainted(false);
            jb.setFocusPainted(false);
            jb.setVisible(c.isVisible());

            int shadowPad = b.hasShadow() ? 8 : 0;
            jb.setSize(b.getWidth() + shadowPad * 2, b.getHeight() + shadowPad * 2);
            jb.setFont(loadFont(b));
            jb.setForeground(toAwtColor(b.getColor()));

            if (b.getOnClick() != null)
                jb.addActionListener(e -> b.getOnClick().run());

            components.put(c, jb);
            return jb;
        }

        if (c instanceof Frame frame) {
            JPanel panel = new JPanel(null) {
                @Override
                protected void paintComponent(Graphics g) {
                    super.paintComponent(g);
                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

                    int w = getWidth();
                    int h = getHeight();
                    int r = frame.getCornerRadius();
                    int pad = frame.hasShadow() ? 8 : 0;

                    if (frame.hasShadow()) {
                        Shadow s = frame.getShadow();
                        int sx = pad;
                        int sy = pad;
                        switch (s.getDirection()) {
                            case LEFT -> sx -= s.getOffset();
                            case RIGHT -> sx += s.getOffset();
                            case UPPER -> sy -= s.getOffset();
                            case DOWN -> sy += s.getOffset();
                        }
                        g2.setColor(new java.awt.Color(0, 0, 0, s.getOpacity()));
                        g2.fillRoundRect(sx, sy, w - pad * 2, h - pad * 2, r, r);
                    }

                    int alpha = Math.max(0, Math.min(255, frame.getOpacity()));
                    Color bg = frame.getBackgroundColor();
                    g2.setColor(new java.awt.Color(bg.r, bg.g, bg.b, alpha));

                    if (r > 0)
                        g2.fillRoundRect(pad, pad, w - pad * 2, h - pad * 2, r, r);
                    else
                        g2.fillRect(pad, pad, w - pad * 2, h - pad * 2);

                    if (frame.getImagePath() != null) {
                        java.awt.Image img = loadAwtImage(frame.getImagePath());
                        if (img != null) {
                            Composite old = g2.getComposite();
                            g2.setComposite(AlphaComposite.getInstance(AlphaComposite.SRC_OVER, alpha / 255f));
                            int imgW = img.getWidth(null);
                            int imgH = img.getHeight(null);
                            if (imgW > 0 && imgH > 0) {
                                double scale = Math.min((double) (w - pad * 2) / imgW, (double) (h - pad * 2) / imgH);
                                int dw = (int) (imgW * scale);
                                int dh = (int) (imgH * scale);
                                int x = pad + (w - pad * 2 - dw) / 2;
                                int y = pad + (h - pad * 2 - dh) / 2;
                                g2.drawImage(img, x, y, dw, dh, null);
                            }
                            g2.setComposite(old);
                        }
                    }

                    int bs = frame.getBorderSize();
                    if (bs > 0 && frame.getBorderType() != BorderType.NONE) {
                        java.awt.Color bc = toAwtColor(frame.getBorderColor());
                        bc = new java.awt.Color(bc.getRed(), bc.getGreen(), bc.getBlue(), alpha);
                        g2.setColor(bc);
                        g2.setStroke(new BasicStroke(bs));
                        int off = pad + bs / 2;
                        if (r > 0)
                            g2.drawRoundRect(off, off, w - pad * 2 - bs, h - pad * 2 - bs, r, r);
                        else
                            g2.drawRect(off, off, w - pad * 2 - bs, h - pad * 2 - bs);
                    }

                    g2.dispose();
                }
            };

            panel.setOpaque(false);
            panel.setVisible(frame.isVisible());

            int shadowPad = frame.hasShadow() ? 8 : 0;
            panel.setSize(frame.getWidth() + shadowPad * 2, frame.getHeight() + shadowPad * 2);

            for (Component fc : frame.getComponents()) {
                JComponent jc = create(fc);
                // ✅ Registra base bounds para cada filho do Frame
                baseBounds.put(fc, new BaseBounds(fc.getX(), fc.getY(), fc.getWidth(), fc.getHeight()));
                jc.setLocation(fc.getX() + shadowPad, fc.getY() + shadowPad);
                panel.add(jc);
            }

            panel.addMouseListener(new java.awt.event.MouseAdapter() {
                @Override
                public void mouseEntered(java.awt.event.MouseEvent e) {
                    if (frame.getOnHoverEnter() != null) frame.getOnHoverEnter().run();
                    switch (frame.getHand()) {
                        case POINTER -> panel.setCursor(new Cursor(Cursor.HAND_CURSOR));
                        case TEXT -> panel.setCursor(new Cursor(Cursor.TEXT_CURSOR));
                        case WAIT -> panel.setCursor(new Cursor(Cursor.WAIT_CURSOR));
                        case CROSS -> panel.setCursor(new Cursor(Cursor.CROSSHAIR_CURSOR));
                        default -> panel.setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
                    }
                }

                @Override
                public void mouseExited(java.awt.event.MouseEvent e) {
                    if (frame.getOnHoverExit() != null) frame.getOnHoverExit().run();
                    panel.setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
                }
            });

            components.put(c, panel);
            return panel;
        }

        if (c instanceof TextBox t) {
            JTextField tf = new JTextField(t.getText()) {
                @Override
                protected void paintComponent(Graphics g) {
                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

                    int w = getWidth();
                    int h = getHeight();
                    int r = t.getCornerRadius();
                    int pad = t.hasShadow() ? 8 : 0;

                    g2.setColor(getParent().getBackground());
                    g2.fillRect(0, 0, w, h);

                    if (t.hasShadow()) {
                        Shadow s = t.getShadow();
                        int sx = pad;
                        int sy = pad;
                        switch (s.getDirection()) {
                            case LEFT -> sx -= s.getOffset();
                            case RIGHT -> sx += s.getOffset();
                            case UPPER -> sy -= s.getOffset();
                            case DOWN -> sy += s.getOffset();
                        }
                        g2.setColor(new java.awt.Color(0, 0, 0, s.getOpacity()));
                        g2.fillRoundRect(sx, sy, w - pad * 2, h - pad * 2, r, r);
                    }

                    int alpha = Math.max(0, Math.min(255, t.getOpacity()));
                    Color bg = t.getBackgroundColor();
                    g2.setColor(new java.awt.Color(bg.r, bg.g, bg.b, alpha));

                    if (r > 0)
                        g2.fillRoundRect(pad, pad, w - pad * 2, h - pad * 2, r, r);
                    else
                        g2.fillRect(pad, pad, w - pad * 2, h - pad * 2);

                    g2.dispose();
                    super.paintComponent(g);
                }

                @Override
                protected void paintBorder(Graphics g) {
                    int bs = t.getBorderSize();
                    if (bs <= 0) return;

                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);
                    int pad = t.hasShadow() ? 8 : 0;
                    int r = t.getCornerRadius();
                    int off = pad + bs / 2;
                    g2.setColor(toAwtColor(t.getBorderColor()));
                    g2.setStroke(new BasicStroke(bs));
                    if (r > 0)
                        g2.drawRoundRect(off, off, getWidth() - pad * 2 - bs, getHeight() - pad * 2 - bs, r, r);
                    else
                        g2.drawRect(off, off, getWidth() - pad * 2 - bs, getHeight() - pad * 2 - bs);
                    g2.dispose();
                }
            };

            tf.setOpaque(false);
            tf.setBorder(null);
            tf.setCaretColor(toAwtColor(t.getColor()));
            tf.setForeground(toAwtColor(t.getColor()));
            tf.setFont(textBoxLoadFont(t));
            tf.setVisible(t.isVisible());

            int shadowPad = t.hasShadow() ? 8 : 0;
            tf.setSize(t.getWidth() + shadowPad * 2, t.getHeight() + shadowPad * 2);

            tf.addKeyListener(new KeyAdapter() {
                @Override
                public void keyReleased(KeyEvent e) {
                    t.setText(tf.getText());
                }
            });

            components.put(c, tf);
            return tf;
        }

        if (c instanceof CheckBox cb) {
            JComponent box = new JComponent() {
                @Override
                protected void paintComponent(Graphics g) {
                    super.paintComponent(g);
                    Graphics2D g2 = (Graphics2D) g.create();
                    g2.setRenderingHint(RenderingHints.KEY_ANTIALIASING, RenderingHints.VALUE_ANTIALIAS_ON);

                    int w = getWidth();
                    int h = getHeight();
                    int r = cb.getCornerRadius();

                    Color bg = cb.getBackgroundColor();
                    int alpha = Math.max(0, Math.min(255, cb.getOpacity()));
                    g2.setColor(new java.awt.Color(bg.r, bg.g, bg.b, alpha));

                    if (r > 0)
                        g2.fillRoundRect(0, 0, w, h, r, r);
                    else
                        g2.fillRect(0, 0, w, h);

                    int bs = cb.getBorderSize();
                    if (bs > 0 && cb.getBorderType() != BorderType.NONE) {
                        Color bc = cb.getBorderColor();
                        g2.setColor(new java.awt.Color(bc.r, bc.g, bc.b, alpha));
                        g2.setStroke(new BasicStroke(bs));
                        int off = bs / 2;
                        if (r > 0)
                            g2.drawRoundRect(off, off, w - bs, h - bs, r, r);
                        else
                            g2.drawRect(off, off, w - bs, h - bs);
                    }

                    if (cb.isChecked()) {
                        g2.setStroke(new BasicStroke(2.5f));
                        g2.setColor(java.awt.Color.BLACK);
                        int x1 = w / 4;
                        int y1 = h / 2;
                        int x2 = w / 2;
                        int y2 = h - h / 4;
                        int x3 = w - w / 5;
                        int y3 = h / 4;
                        g2.drawLine(x1, y1, x2, y2);
                        g2.drawLine(x2, y2, x3, y3);
                    }
                    g2.dispose();
                }

                @Override
                public void addNotify() {
                    super.addNotify();
                    addMouseListener(new java.awt.event.MouseAdapter() {
                        @Override
                        public void mouseEntered(java.awt.event.MouseEvent e) {
                            if (cb.getOnHoverEnter() != null) cb.getOnHoverEnter().run();
                            switch (cb.getHand()) {
                                case POINTER -> setCursor(new Cursor(Cursor.HAND_CURSOR));
                                case TEXT -> setCursor(new Cursor(Cursor.TEXT_CURSOR));
                                case WAIT -> setCursor(new Cursor(Cursor.WAIT_CURSOR));
                                case CROSS -> setCursor(new Cursor(Cursor.CROSSHAIR_CURSOR));
                                default -> setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
                            }
                        }

                        @Override
                        public void mouseExited(java.awt.event.MouseEvent e) {
                            if (cb.getOnHoverExit() != null) cb.getOnHoverExit().run();
                            setCursor(new Cursor(Cursor.DEFAULT_CURSOR));
                        }

                        @Override
                        public void mouseClicked(java.awt.event.MouseEvent e) {
                            cb.setChecked(!cb.isChecked());
                            if (cb.getOnChange() != null) cb.getOnChange().accept(cb.isChecked());
                            repaint();
                        }
                    });
                }
            };

            box.setSize(cb.getWidth(), cb.getHeight());
            box.setLocation(cb.getX(), cb.getY());
            box.setVisible(cb.isVisible());
            box.setOpaque(true);

            components.put(c, box);
            return box;
        }

        throw new IllegalArgumentException("Unknown component");
    }

    public static void setResizable(Window w, boolean resizable) {
        JFrame frame = windows.get(w);
        if (frame != null) {
            frame.setResizable(resizable);
        } else {
            pendingResizable.put(w, resizable);
        }
    }

    // ==================== toggleFullscreen ====================
    public static void toggleFullscreen(Window w) {
        JFrame frame = windows.get(w);
        if (frame == null) return;

        isMaximizing = true;

        int state = frame.getExtendedState();
        boolean isFullscreen = (state & JFrame.MAXIMIZED_BOTH) != 0;

        if (isFullscreen) {
            frame.dispose();
            frame.setUndecorated(false);
            frame.setExtendedState(JFrame.NORMAL);
            frame.setSize(w.width, w.height);
            frame.setVisible(true);
            refreshAllComponents(w);
        } else {
            frame.dispose();
            frame.setUndecorated(true);
            frame.setExtendedState(JFrame.MAXIMIZED_BOTH);
            frame.setVisible(true);
        }

        isMaximizing = false;
    }

    private static void refreshAllComponents(Window w) {
        for (Component c : w.getComponents()) {
            refresh(c);
            if (c instanceof Frame) {
                refreshAllComponents((Frame) c);
            }
        }
    }

    public static int getContentWidth(Window window) {
        JFrame f = windows.get(window);
        if (f != null) {
            return f.getContentPane().getWidth();
        }
        return window.width; // fallback antes de show()
    }

    public static int getContentHeight(Window window) {
        JFrame f = windows.get(window);
        if (f != null) {
            return f.getContentPane().getHeight();
        }
        return window.height;
    }

    public static int getVisualWidth(Component c) {
        int pad = 0;
        if (c instanceof Button b && b.hasShadow()) pad = 8;
        else if (c instanceof Frame f && f.hasShadow()) pad = 8;
        else if (c instanceof TextBox t && t.hasShadow()) pad = 8;
        return c.getWidth() + pad * 2;
    }

    public static int getVisualHeight(Component c) {
        int pad = 0;
        if (c instanceof Button b && b.hasShadow()) pad = 8;
        else if (c instanceof Frame f && f.hasShadow()) pad = 8;
        else if (c instanceof TextBox t && t.hasShadow()) pad = 8;
        return c.getHeight() + pad * 2;
    }

    private static void refreshAllComponents(Frame parent) {
        for (Component c : parent.getComponents()) {
            refresh(c);
            if (c instanceof Frame) {
                refreshAllComponents((Frame) c);
            }
        }
    }

    void fireCloseEvent() {
        for (Runnable r : closeListeners) {
            r.run();
        }
    }

    public static void close(Window window) {
        JFrame frame = windows.remove(window);
        if (frame != null) {
            SwingUtilities.invokeLater(frame::dispose);
        }
    }

    private static java.awt.Color toAwtColor(Color c) {
        return new java.awt.Color(c.r, c.g, c.b);
    }

    public static java.awt.Image loadAwtImage(String path) {
        if (path == null) return null;
        try {
            File f = new File(path);
            if (f.exists()) {
                BufferedImage img = ImageIO.read(f);
                if (img != null) return img;
            }
        } catch (Exception ignored) {}
        try {
            URL res = SwingBackend.class.getResource(path.startsWith("/") ? path : "/" + path);
            if (res != null) {
                BufferedImage img = ImageIO.read(res);
                if (img != null) return img;
            }
        } catch (Exception ignored) {}
        try {
            java.awt.Image tkImg = Toolkit.getDefaultToolkit().getImage(path);
            if (tkImg != null) {
                MediaTracker tracker = new MediaTracker(new java.awt.Container());
                tracker.addImage(tkImg, 0);
                try { tracker.waitForAll(); } catch (InterruptedException ignored) {}
                int w = tkImg.getWidth(null), h = tkImg.getHeight(null);
                if (w > 0 && h > 0) {
                    BufferedImage buf = new BufferedImage(w, h, BufferedImage.TYPE_INT_ARGB);
                    Graphics2D g2 = buf.createGraphics();
                    g2.drawImage(tkImg, 0, 0, null);
                    g2.dispose();
                    return buf;
                }
            }
        } catch (Throwable ignored) {}
        return null;
    }

    public void onClose(Runnable action) {
        closeListeners.add(action);
    }

    public static JComponent getComponent(Component c) {
        return components.get(c);
    }

    public static void setCursorVisible(Window w, boolean visible) {
        JFrame frame = windows.get(w);
        if (frame == null) return;

        if (visible) {
            frame.setCursor(Cursor.getDefaultCursor());
        } else {
            BufferedImage cursorImg = new BufferedImage(16, 16, BufferedImage.TYPE_INT_ARGB);
            Cursor blankCursor = Toolkit.getDefaultToolkit().createCustomCursor(cursorImg, new Point(0, 0), "blank cursor");
            frame.setCursor(blankCursor);
        }
    }

    public static void refreshShadow(Component c) {
        refresh(c);
    }
}