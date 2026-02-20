package io.matte;

public class Shadow {

    public enum Direction {
        LEFT,
        RIGHT,
        UPPER,
        DOWN
    }

    private final Direction direction;
    private int offset = 6;
    private int opacity = 80;

    public Shadow(Direction direction) {
        this.direction = direction;
    }

    public Direction getDirection() {
        return direction;
    }

    public int getOffset() {
        return offset;
    }

    public Shadow setOffset(int offset) {
        this.offset = offset;
        return this;
    }

    public int getOpacity() {
        return opacity;
    }

    public Shadow setOpacity(int opacity) {
        this.opacity = opacity;
        return this;
    }
}
