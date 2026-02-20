#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <proton/Sprite.h>
#include <proton/Window.h>
#include <proton/Mouse.h>
#include <proton/Input.h>
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>
#include <iostream>

extern Window *currentWindow;

struct SpriteJumpData
{
    std::vector<Key> keys;
    float jumpHeight;
    float gravity = 0.8f;
    float groundY;
    float velocityY = 0;
    bool isJumping = false;
    bool isGrounded = true;
};

static std::unordered_map<Sprite *, SpriteJumpData> spriteJumpMap;

namespace GC2d
{
    unsigned char *LoadImageForIcon(const char *path, int *width, int *height, int *channels)
    {
        return stbi_load(path, width, height, channels, 0);
    }

    void FreeImageData(unsigned char *data)
    {
        stbi_image_free(data);
    }
}

Sprite::Sprite(const std::string &path)
    : x(0), y(0),
      scaleX(1.0f), scaleY(1.0f),
      linkedWindow(nullptr),
      isHovered(false),
      visible(true),
      texturePath(path),
      glReady(false),
      textureID(0),
      VAO(0), VBO(0), EBO(0),
      shaderProgram(0)
{
    Input::RegisterForHover(this);
    Input::RegisterSpriteForMouse(this);
    int w, h, channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(path.c_str(), &w, &h, &channels, 0);
    Input::RegisterForHover(this);
    for (int i = 0; i < 8; i++)
    {
        onClickCallbacks[i].clear();
    }
    Input::RegisterSpriteForMouse(this);
    if (!data)
    {
        std::cerr << "Failed to load texture: " << path << std::endl;
        textureID = 0;
        width = height = 0;
        return;
    }

    width = static_cast<float>(w);
    height = static_cast<float>(h);

    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    GLenum format = channels == 4 ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    const char *vertexShaderSource = "#version 330 core\n"
                                     "layout (location = 0) in vec2 aPos;\n"
                                     "layout (location = 1) in vec2 aTexCoord;\n"
                                     "uniform mat4 projection;\n"
                                     "uniform mat4 model;\n"
                                     "out vec2 TexCoord;\n"
                                     "void main() {\n"
                                     "   gl_Position = projection * model * vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
                                     "   TexCoord = aTexCoord;\n"
                                     "}\0";

    const char *fragmentShaderSource = "#version 330 core\n"
                                       "in vec2 TexCoord;\n"
                                       "out vec4 FragColor;\n"
                                       "uniform sampler2D texture1;\n"
                                       "void main() {\n"
                                       "   FragColor = texture(texture1, TexCoord);\n"
                                       "   if (FragColor.a < 0.1) discard;\n"
                                       "}\0";

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cerr << "Vertex shader compilation failed: " << infoLog << std::endl;
    }

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cerr << "Fragment shader compilation failed: " << infoLog << std::endl;
    }

    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cerr << "Shader program linking failed: " << infoLog << std::endl;
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    float vertices[] = {

        -0.5f, -0.5f, 0.0f, 1.0f,
        0.5f, -0.5f, 1.0f, 1.0f,
        0.5f, 0.5f, 1.0f, 0.0f,
        -0.5f, 0.5f, 0.0f, 0.0f};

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

    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void *)(2 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
}

Sprite::~Sprite()
{
    Input::UnregisterSpriteFromMouse(this);
    if (textureID != 0)
    {
        glDeleteTextures(1, &textureID);
    }
    glDeleteProgram(shaderProgram);
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    Input::UnregisterFromHover(this);
}

void Sprite::SetPosition(float newX, float newY)
{
    x = newX;
    y = newY;
}

void Sprite::SetScale(float sx, float sy)
{
    scaleX = sx;
    scaleY = sy;
}

void Sprite::LinkWindow(Window &window)
{
    linkedWindow = &window;
}

void Sprite::UnlinkWindow()
{
    linkedWindow = nullptr;
}

Window *Sprite::GetLinkedWindow() const
{
    return linkedWindow;
}

void Sprite::Move(float dx, float dy)
{
    x += dx;
    y += dy;
}

void Sprite::Draw(Window *specificWindow)
{
    if (!visible)
        return;

    Window *windowToUse = specificWindow ? specificWindow : linkedWindow;

    if (!windowToUse && Window::currentWindow)
        windowToUse = Window::currentWindow;

    if (!windowToUse)
        return;

    glUseProgram(shaderProgram);

    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);

    int texUniform = glGetUniformLocation(shaderProgram, "texture1");
    glUniform1i(texUniform, 0);

    glm::mat4 model = glm::mat4(1.0f);

    float scaledWidth = width * scaleX;
    float scaledHeight = height * scaleY;

    model = glm::translate(model, glm::vec3(x, y, 0.0f));
    model = glm::scale(model, glm::vec3(scaledWidth, scaledHeight, 1.0f));

    unsigned int modelLoc = glGetUniformLocation(shaderProgram, "model");
    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));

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
        winHeight = currentWindow->GetHeight();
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

void Sprite::OnMouseClick(Mouse button, std::function<void()> callback)
{
    int buttonIndex = static_cast<int>(button);
    if (buttonIndex >= 0 && buttonIndex < 8)
    {
        onClickCallbacks[buttonIndex].push_back(callback);
    }
}

void Sprite::RemoveMouseClick(Mouse button)
{
    int buttonIndex = static_cast<int>(button);
    if (buttonIndex >= 0 && buttonIndex < 8)
    {
        onClickCallbacks[buttonIndex].clear();
    }
}

void Sprite::ClearMouseCallbacks()
{
    for (int i = 0; i < 8; i++)
    {
        onClickCallbacks[i].clear();
    }
}

bool Sprite::IsMouseOver(float mouseX, float mouseY) const
{
    float scaledWidth = width * scaleX;
    float scaledHeight = height * scaleY;

    float tolerance = 20.0f;

    float left = x - (scaledWidth / 2.0f) - tolerance;
    float right = x + (scaledWidth / 2.0f) + tolerance;
    float top = y - (scaledHeight / 2.0f) - tolerance;
    float bottom = y + (scaledHeight / 2.0f) + tolerance;

    return mouseX >= left && mouseX <= right && mouseY >= top && mouseY <= bottom;
}

void Sprite::CheckMouseClick(float mouseX, float mouseY, Mouse button)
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

void Sprite::OnMouseHover(std::function<void()> callback)
{
    onHoverEnterCallbacks.push_back(callback);
}

void Sprite::OnHoverEnter(std::function<void()> callback)
{
    onHoverEnterCallbacks.push_back(callback);
}

void Sprite::OnHoverExit(std::function<void()> callback)
{
    onHoverExitCallbacks.push_back(callback);
}

void Sprite::ClearHoverCallbacks()
{
    onHoverEnterCallbacks.clear();
    onHoverExitCallbacks.clear();
}

bool Sprite::IsHovered() const
{
    return isHovered;
}

void Sprite::SetHovered(bool hovered)
{
    if (isHovered != hovered)
    {
        isHovered = hovered;

        if (hovered)
        {

            for (auto &callback : onHoverEnterCallbacks)
            {
                if (callback)
                    callback();
            }
        }
        else
        {

            for (auto &callback : onHoverExitCallbacks)
            {
                if (callback)
                    callback();
            }
        }
    }

    if (isHovered)
    {
    }
}

void Sprite::SetVisible(bool isVisible)
{
    visible = isVisible;
}

bool Sprite::IsVisible() const
{
    return visible;
}

void Sprite::JumpSupport(std::initializer_list<Key> keys, float jumpHeight)
{
    SpriteJumpData data;
    data.keys = std::vector<Key>(keys);
    data.jumpHeight = jumpHeight;
    data.groundY = GetY();
    spriteJumpMap[this] = data;
}

void Sprite::UpdateJumpSupport()
{
    auto it = spriteJumpMap.find(this);
    if (it == spriteJumpMap.end())
        return;

    SpriteJumpData &data = it->second;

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

bool Sprite::IsJumping() const
{
    auto it = spriteJumpMap.find(const_cast<Sprite *>(this));
    return it != spriteJumpMap.end() ? it->second.isJumping : false;
}

void Sprite::SetTexture(const std::string &newTexturePath)
{

    glDeleteTextures(1, &textureID);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char *data = stbi_load(newTexturePath.c_str(), &width, &height, &nrChannels, 0);

    if (data)
    {

        glGenTextures(1, &textureID);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                     GL_RGBA, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        stbi_image_free(data);
    }
}

float Sprite::GetX() const { return x; }
float Sprite::GetY() const { return y; }
float Sprite::GetWidth() const { return width * scaleX; }
float Sprite::GetHeight() const { return height * scaleY; }