#include <river.h>
#include <glad/glad.h>
#include <iostream>
#include <vector>
#include <cmath>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

enum FrameState
{
    FRAME_STATE_CREATED = 0,
    FRAME_STATE_FINISHED = 1
};

struct rvFrame
{
    float width, height;
    float position[3];
    float color[4];
    int visible;
    int is2D;
    float borderThickness;
    float borderColor[4];
    float cornerRadius;
    int state;

    unsigned int VAO, VBO, EBO;
    unsigned int shaderProgram;
};

static std::vector<rvFrame*> frameRenderQueue;
static bool frameRenderingActive = false;

static const char *frameVertexShader = R"(
#version 330 core
layout (location = 0) in vec2 aPos;

uniform mat4 projection;
uniform mat4 model;

void main() {
    gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
}
)";

static const char *frameFragmentShader = R"(
#version 330 core
out vec4 FragColor;

uniform vec4 color;
uniform vec2 size;
uniform float cornerRadius;
uniform float borderThickness;
uniform vec4 borderColor;
uniform bool is2D;

void main() {
    vec2 halfSize = size * 0.5;
    vec2 centerAdjusted = abs(gl_FragCoord.xy - vec2(0.5)) - (halfSize - vec2(cornerRadius));
    
    float distance = length(max(centerAdjusted, 0.0)) + min(max(centerAdjusted.x, centerAdjusted.y), 0.0);
    float smoothness = 1.0;
    
    if (borderThickness > 0.0) {
        float borderInner = cornerRadius - borderThickness;
        vec2 borderCenterAdjusted = abs(gl_FragCoord.xy - vec2(0.5)) - (halfSize - vec2(borderInner));
        float borderDistance = length(max(borderCenterAdjusted, 0.0)) + min(max(borderCenterAdjusted.x, borderCenterAdjusted.y), 0.0);
        
        if (distance <= cornerRadius + smoothness) {
            if (borderDistance <= borderInner + smoothness) {
                float alpha = smoothstep(cornerRadius, cornerRadius - smoothness, distance);
                FragColor = mix(vec4(0.0), color, alpha);
            } else {
                float borderAlpha = smoothstep(borderInner, borderInner + smoothness, borderDistance);
                float edgeAlpha = smoothstep(cornerRadius, cornerRadius - smoothness, distance);
                float alpha = borderAlpha * edgeAlpha;
                FragColor = mix(color, borderColor, alpha);
            }
        } else {
            discard;
        }
    } else {
        if (distance <= cornerRadius + smoothness) {
            float alpha = smoothstep(cornerRadius, cornerRadius - smoothness, distance);
            FragColor = mix(vec4(0.0), color, alpha);
        } else {
            discard;
        }
    }
}
)";

static unsigned int compileShaderProgram(const char *vertexSource, const char *fragmentSource)
{
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

RV_API rvFrame *rvCreateFrame(float width, float height, float x, float y, float z,
                              float r, float g, float b, float a)
{
    rvFrame *frame = new rvFrame();
    frame->width = width;
    frame->height = height;
    frame->position[0] = x;
    frame->position[1] = y;
    frame->position[2] = z;
    frame->color[0] = r;
    frame->color[1] = g;
    frame->color[2] = b;
    frame->color[3] = a;
    frame->visible = 1;
    frame->is2D = 1;
    frame->borderThickness = 0.0f;
    frame->borderColor[0] = 0.0f;
    frame->borderColor[1] = 0.0f;
    frame->borderColor[2] = 0.0f;
    frame->borderColor[3] = 1.0f;
    frame->cornerRadius = 0.0f;
    frame->state = FRAME_STATE_CREATED;
    frame->VAO = 0;
    frame->VBO = 0;
    frame->EBO = 0;
    frame->shaderProgram = 0;

    return frame;
}

RV_API rvFrame *rvNewFrame(float width, float height, Vector3 position,
                           float r, float g, float b, float a)
{
    return rvCreateFrame(width, height, position.x, position.y, position.z, r, g, b, a);
}

RV_API void rvDestroyFrame(rvFrame *frame)
{
    if (!frame)
        return;

    if (frame->VAO)
        glDeleteVertexArrays(1, &frame->VAO);
    if (frame->VBO)
        glDeleteBuffers(1, &frame->VBO);
    if (frame->EBO)
        glDeleteBuffers(1, &frame->EBO);
    if (frame->shaderProgram)
        glDeleteProgram(frame->shaderProgram);

    delete frame;
}

RV_API void rvBindFramePosition(rvFrame *frame, float x, float y, float z)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    frame->position[0] = x;
    frame->position[1] = y;
    frame->position[2] = z;
}

RV_API void rvBindFrameSize(rvFrame *frame, float width, float height)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    if (width <= 0.0f || height <= 0.0f)
        return;
    frame->width = width;
    frame->height = height;
}

RV_API void rvBindFrameColor(rvFrame *frame, float r, float g, float b, float a)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    frame->color[0] = r;
    frame->color[1] = g;
    frame->color[2] = b;
    frame->color[3] = a;
}

RV_API void rvBindFrameVisible(rvFrame *frame, int visible)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    frame->visible = visible ? 1 : 0;
}

RV_API void rvBindFrame2D(rvFrame *frame, int is2D)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    frame->is2D = is2D ? 1 : 0;
}

RV_API void rvBindFrameBorder(rvFrame *frame, float thickness, float r, float g, float b, float a)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    if (thickness < 0.0f)
        return;
    frame->borderThickness = thickness;
    frame->borderColor[0] = r;
    frame->borderColor[1] = g;
    frame->borderColor[2] = b;
    frame->borderColor[3] = a;
}

RV_API void rvBindFrameCornerRadius(rvFrame *frame, float radius)
{
    if (!frame || frame->state != FRAME_STATE_CREATED)
        return;
    if (radius < 0.0f)
        return;
    frame->cornerRadius = radius;
}

RV_API void rvFinishFrame(rvFrame *frame)
{
    if (!frame)
        return;
    if (frame->state == FRAME_STATE_FINISHED)
        return;

    frame->shaderProgram = compileShaderProgram(frameVertexShader, frameFragmentShader);

    float vertices[] = {
        -0.5f, -0.5f,
        0.5f, -0.5f,
        0.5f, 0.5f,
        -0.5f, 0.5f};

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0};

    glGenVertexArrays(1, &frame->VAO);
    glGenBuffers(1, &frame->VBO);
    glGenBuffers(1, &frame->EBO);

    glBindVertexArray(frame->VAO);

    glBindBuffer(GL_ARRAY_BUFFER, frame->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, frame->EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    frame->state = FRAME_STATE_FINISHED;
}

RV_API void rvBeginf()
{
    frameRenderQueue.clear();
    frameRenderingActive = true;
}

RV_API void rvAddf(rvFrame *frame)
{
    if (!frameRenderingActive)
        return;
    if (!frame)
        return;
    if (frame->state != FRAME_STATE_FINISHED)
        return;
    if (!frame->visible || frame->color[3] <= 0.001f)
        return;
    frameRenderQueue.push_back(frame);
}

RV_API void rvEndf()
{
    if (!frameRenderingActive)
        return;

    if (frameRenderQueue.empty())
    {
        frameRenderingActive = false;
        return;
    }

    GLboolean depthTest = glIsEnabled(GL_DEPTH_TEST);
    GLboolean blendEnabled = glIsEnabled(GL_BLEND);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    float screenWidth = (float)viewport[2];
    float screenHeight = (float)viewport[3];

    for (rvFrame *frame : frameRenderQueue)
    {
        if (!frame)
            continue;

        if (frame->is2D)
        {
            glDisable(GL_DEPTH_TEST);
        }

        glUseProgram(frame->shaderProgram);

        if (frame->is2D)
        {
            float left = 0;
            float right = screenWidth;
            float bottom = screenHeight;
            float top = 0;

            float projection[16] = {
                2.0f/(right-left), 0.0f, 0.0f, 0.0f,
                0.0f, 2.0f/(top-bottom), 0.0f, 0.0f,
                0.0f, 0.0f, -1.0f, 0.0f,
                -(right+left)/(right-left), -(top+bottom)/(top-bottom), 0.0f, 1.0f
            };

            float model[16] = {
                frame->width, 0.0f, 0.0f, 0.0f,
                0.0f, frame->height, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                frame->position[0], 
                screenHeight - frame->position[1],
                0.0f, 1.0f
            };

            glUniformMatrix4fv(glGetUniformLocation(frame->shaderProgram, "projection"), 1, GL_FALSE, projection);
            glUniformMatrix4fv(glGetUniformLocation(frame->shaderProgram, "model"), 1, GL_FALSE, model);
        }
        else
        {
            float fov = 45.0f;
            float aspect = screenWidth / screenHeight;
            float near = 0.1f;
            float far = 100.0f;

            float proj[16] = {0.0f};
            float f = 1.0f / tan(fov * 0.5f * 3.14159f / 180.0f);

            proj[0] = f / aspect;
            proj[5] = f;
            proj[10] = (far + near) / (near - far);
            proj[11] = -1.0f;
            proj[14] = (2.0f * far * near) / (near - far);

            float model[16] = {
                frame->width, 0.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, frame->height, 0.0f,
                frame->position[0], frame->position[1], frame->position[2], 1.0f
            };

            glUniformMatrix4fv(glGetUniformLocation(frame->shaderProgram, "projection"), 1, GL_FALSE, proj);
            glUniformMatrix4fv(glGetUniformLocation(frame->shaderProgram, "model"), 1, GL_FALSE, model);
        }

        glUniform4f(glGetUniformLocation(frame->shaderProgram, "color"),
                    frame->color[0], frame->color[1], frame->color[2], frame->color[3]);
        glUniform2f(glGetUniformLocation(frame->shaderProgram, "size"), frame->width, frame->height);
        glUniform1f(glGetUniformLocation(frame->shaderProgram, "cornerRadius"), frame->cornerRadius);
        glUniform1f(glGetUniformLocation(frame->shaderProgram, "borderThickness"), frame->borderThickness);
        glUniform4f(glGetUniformLocation(frame->shaderProgram, "borderColor"),
                    frame->borderColor[0], frame->borderColor[1],
                    frame->borderColor[2], frame->borderColor[3]);
        glUniform1i(glGetUniformLocation(frame->shaderProgram, "is2D"), frame->is2D);

        glBindVertexArray(frame->VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);

        if (frame->is2D)
        {
            glEnable(GL_DEPTH_TEST);
        }
    }

    if (!blendEnabled)
        glDisable(GL_BLEND);
    if (depthTest)
        glEnable(GL_DEPTH_TEST);

    frameRenderingActive = false;
}