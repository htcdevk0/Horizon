#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <proton/Frame.h>
#include <proton/Window.h>
#include <proton/Mouse.h>
#include <proton/Input.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <unordered_map>

namespace
{
    struct FrameJumpData
    {
        std::vector<Key> keys;
        float jumpHeight;
        float gravity = 0.8f;
        float groundY;
        float velocityY = 0;
        bool isJumping = false;
        bool isGrounded = true;
    };

    static std::unordered_map<Frame *, FrameJumpData> frameJumpMap;
}

Frame::Frame(float w, float h, const Color &col) : x(0), y(0), width(w), height(h), scaleX(1.0f), scaleY(1.0f),
                                                   linkedWindow(nullptr), color(col), wasHoveredLastFrame(false),
                                                   visible(true), cornerRadius(0.0f)
{

    Input::RegisterFrameForMouse(this);
    Input::RegisterForHover(this);

    const char *vertexShaderSource = R"(
    #version 330 core
    layout (location = 0) in vec2 aPos;
    out vec2 uv;
    uniform mat4 model;
    uniform mat4 projection;
    void main() {
        gl_Position = projection * model * vec4(aPos, 0.0, 1.0);
        uv = aPos + 0.5; 
    }
)";

    const char *fragmentShaderSource = R"(
    #version 330 core
    in vec2 uv;
    out vec4 FragColor;
    uniform vec4 color;
    uniform float radius;
    uniform vec2 size;
    
    void main() {
        vec2 coord = uv * size;
        
        
        if (radius <= 0.0) {
            FragColor = color;
            return;
        }
        
        float r = radius;
        vec2 pos = abs(coord - size/2.0);
        vec2 corner = size/2.0 - vec2(r);
        
        if (pos.x <= corner.x || pos.y <= corner.y) {
            FragColor = color;
        } else {
            float dist = length(pos - corner);
            if (dist <= r) {
                FragColor = color;
            } else {
                discard;
            }
        }
    }
)";
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    float vertices[] = {
        -0.5f, -0.5f,
        0.5f, -0.5f,
        0.5f, 0.5f,
        -0.5f, 0.5f};

    unsigned int indices[] = {
        0, 1, 2,
        2, 3, 0};

    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Frame::~Frame()
{

    Input::UnregisterFrameFromMouse(this);

    glDeleteProgram(shaderProgram);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

void Frame::SetPosition(float newX, float newY)
{
    x = newX;
    y = newY;
}

void Frame::SetScale(float sx, float sy)
{
    scaleX = sx;
    scaleY = sy;
}

void Frame::SetSize(float w, float h)
{
    width = w;
    height = h;
}

void Frame::SetColor(const Color &col)
{
    color = col;
}

void Frame::Move(float dx, float dy)
{
    x += dx;
    y += dy;
}

void Frame::Draw(Window *specificWindow)
{
    if (!visible)
        return;
    glUseProgram(shaderProgram);

    int radiusLoc = glGetUniformLocation(shaderProgram, "radius");
    glUniform1f(radiusLoc, cornerRadius);

    int sizeLoc = glGetUniformLocation(shaderProgram, "size");
    float scaledWidth = width * scaleX;
    float scaledHeight = height * scaleY;
    glUniform2f(sizeLoc, scaledWidth, scaledHeight);

    int colorUniform = glGetUniformLocation(shaderProgram, "color");
    glUniform4f(colorUniform, color.r, color.g, color.b, color.a);

    glm::mat4 model = glm::mat4(1.0f);

    model = glm::translate(model, glm::vec3(x, y, 0.0f));
    model = glm::scale(model, glm::vec3(scaledWidth, scaledHeight, 1.0f));

    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

    Window *windowToUse = specificWindow ? specificWindow : linkedWindow;
    int winWidth = 800;
    int winHeight = 600;

    if (windowToUse)
    {
        winWidth = windowToUse->GetWidth();
        winHeight = windowToUse->GetHeight();
    }
    else if (Window::currentWindow)
    {
        winWidth = Window::currentWindow->GetWidth();
        winHeight = Window::currentWindow->GetHeight();
    }

    if (winWidth <= 0)
        winWidth = 800;
    if (winHeight <= 0)
        winHeight = 600;

    glm::mat4 projection = glm::ortho(0.0f, (float)winWidth, (float)winHeight, 0.0f, -1.0f, 1.0f);
    unsigned int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glBindVertexArray(VAO);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}

void Frame::LinkWindow(Window &window)
{
    linkedWindow = &window;
}

void Frame::UnlinkWindow()
{
    linkedWindow = nullptr;
}

Window *Frame::GetLinkedWindow() const
{
    return linkedWindow;
}

void Frame::OnMouseClick(Mouse button, std::function<void()> callback)
{
    int buttonIndex = static_cast<int>(button);
    if (buttonIndex >= 0 && buttonIndex < 8)
    {
        onClickCallbacks[buttonIndex].push_back(callback);
    }
}

bool Frame::IsMouseOver(float mouseX, float mouseY) const
{
    float scaledWidth = width * scaleX;
    float scaledHeight = height * scaleY;

    float left = x - (scaledWidth / 2.0f);
    float right = x + (scaledWidth / 2.0f);
    float top = y - (scaledHeight / 2.0f);
    float bottom = y + (scaledHeight / 2.0f);

    return mouseX >= left && mouseX <= right && mouseY >= top && mouseY <= bottom;
}

bool Frame::CheckHoverAndNotify(float mouseX, float mouseY)
{
    bool isHoveredNow = IsMouseOver(mouseX, mouseY);

    if (isHoveredNow && !wasHoveredLastFrame)
    {

        if (onHoverEnterCallback)
            onHoverEnterCallback();
        wasHoveredLastFrame = true;
        return true;
    }
    else if (!isHoveredNow && wasHoveredLastFrame)
    {

        if (onHoverExitCallback)
            onHoverExitCallback();
        wasHoveredLastFrame = false;
        return true;
    }

    wasHoveredLastFrame = isHoveredNow;
    return false;
}

void Frame::CheckMouseClick(float mouseX, float mouseY, Mouse button)
{
    if (IsMouseOver(mouseX, mouseY))
    {
        int buttonIndex = static_cast<int>(button);
        if (buttonIndex >= 0 && buttonIndex < 8)
        {
            for (auto &callback : onClickCallbacks[buttonIndex])
            {
                if (callback)
                    callback();
            }
        }
    }
}

bool Frame::IsHovered() const
{
    return isHovered;
}

void Frame::OnHoverEnter(std::function<void()> callback)
{
    onHoverEnterCallback = callback;
}

void Frame::OnHoverExit(std::function<void()> callback)
{
    onHoverExitCallback = callback;
}

void Frame::SetVisible(bool isVisible)
{
    visible = isVisible;
}

bool Frame::IsVisible() const
{
    return visible;
}

void Frame::SetCornerRadius(float radius)
{

    if (radius < 0.0f)
        radius = 0.0f;
    if (radius > 100.0f)
        radius = 100.0f;
    cornerRadius = radius;
}

float Frame::GetCornerRadius() const
{
    return cornerRadius;
}

void Frame::JumpSupport(std::initializer_list<Key> keys, float jumpHeight)
{
    FrameJumpData data;
    data.keys = std::vector<Key>(keys);
    data.jumpHeight = jumpHeight;
    data.groundY = GetY();
    frameJumpMap[this] = data;
}

void Frame::UpdateJumpSupport()
{
    auto it = frameJumpMap.find(this);
    if (it == frameJumpMap.end())
        return;

    FrameJumpData &data = it->second;

    bool jumpPressed = false;
    for (Key key : data.keys)
    {
        if (Input::KeyPressed(key))
        {
            jumpPressed = true;
            break;
        }
    }

    if (jumpPressed && data.isGrounded)
    {
        data.isJumping = true;
        data.isGrounded = false;
        data.velocityY = -data.jumpHeight;
    }

    if (data.isJumping || !data.isGrounded)
    {
        data.velocityY += data.gravity;

        float newY = GetY() + data.velocityY;

        if (newY >= data.groundY)
        {
            newY = data.groundY;
            data.velocityY = 0;
            data.isJumping = false;
            data.isGrounded = true;
        }

        SetPosition(GetX(), newY);
    }
}

bool Frame::IsJumping() const
{
    auto it = frameJumpMap.find(const_cast<Frame *>(this));
    return it != frameJumpMap.end() ? it->second.isJumping : false;
}

float Frame::GetX() const { return x; }
float Frame::GetY() const { return y; }
float Frame::GetWidth() const { return width * scaleX; }
float Frame::GetHeight() const { return height * scaleY; }
const Color &Frame::GetColor() const { return color; }