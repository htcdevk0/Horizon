package io.matte;

import java.awt.Font;
import java.awt.GraphicsEnvironment;
import java.io.File;

public class Label extends Component {
    private String text;
    private int fontSize = 12;
    private Color color = Color.BLACK;
    private int fontWeight = Font.PLAIN;
    private boolean visible = true;
    private String fontPath = null;
    private int opacity = 255;
    private Font loadedFont = null;

    public Label(String text) {
        this.text = text;
    }

    public Label setPosition(int x, int y) {
        super.setPosition(x, y);
        return this;
    }

    public Label fontSize(int size) {
        this.fontSize = size;
        return this;
    }

    public Label color(Color color) {
        this.color = color;
        return this;
    }

    public Label setText(String ntext) {
        this.text = ntext;
        return this;
    }

    public Label fontWeight(int weight) {
        this.fontWeight = weight;
        return this;
    }

    public String getText() {
        return text;
    }

    public int getFontSize() {
        return fontSize;
    }

    public Color getColor() {
        return color;
    }

    public int getFontWeight() {
        return fontWeight;
    }

    public Label setVisible(boolean visible) {
        this.visible = visible;
        return this;
    }

    public boolean isVisible() {
        return visible;
    }

    public Label setFont(String path) {
        this.fontPath = path;
        // Tenta carregar a fonte imediatamente
        try {
            if (path != null && !path.isEmpty()) {
                File fontFile = new File(path);
                if (fontFile.exists()) {
                    Font base = Font.createFont(Font.TRUETYPE_FONT, fontFile);
                    GraphicsEnvironment.getLocalGraphicsEnvironment().registerFont(base);
                    this.loadedFont = base.deriveFont(fontWeight, (float) fontSize);
                } else {
                    System.err.println("Arquivo de fonte não encontrado: " + path);
                }
            }
        } catch (Exception e) {
            System.err.println("Erro ao carregar fonte: " + e.getMessage());
        }
        return this;
    }

    public String getFontPath() {
        return fontPath;
    }

    public Font getLoadedFont() {
        return loadedFont;
    }

    public Label setOpacity(int value) {
        if (value < 0) value = 0;
        if (value > 255) value = 255;
        this.opacity = value;
        return this;
    }

    public int getOpacity() {
        return opacity;
    }
}