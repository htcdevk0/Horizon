#include <river.h>
#include <cstring>
#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#define RV_TYPES
#include <_rv_types.h>

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

#include <stb_image.h>

struct rvTexture
{
    unsigned int id;
    int width, height;
};

enum ObjectState
{
    OBJ_STATE_CREATED = 0,
    OBJ_STATE_VERTICES_LINKED,
    OBJ_STATE_TYPE_LINKED,
    OBJ_STATE_COLOR_BOUND,
    OBJ_STATE_FINISHED
};

struct rvObject
{
    unsigned int VAO, VBO;
    int vertexCount;
    unsigned int shaderProgram;
    float color[4];
    float size;
    int type;
    float position[3];
    float rotation;
    float tilt;
    int state;
    bool verticesLinked;
    bool typeLinked;
    bool colorBound;
    char *vertexShaderSource;
    char *fragmentShaderSource;
    rvShader* vertexShader;
    rvShader* fragmentShader; 
    unsigned int textures[6];      // IDs das texturas para cada face
    int textureLoaded[6];           // Flags indicando se a face tem textura
    int imageFilter;  
};

static unsigned int textureShader = 0;

static unsigned int createMultiTextureShader()
{
    const char* vertShader = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;
layout(location = 2) in vec3 aNormal;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
out vec3 ourColor;
out vec2 TexCoord;
out vec3 Normal;
void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    ourColor = aColor;
    Normal = normalize(mat3(transpose(inverse(model))) * aNormal);
    
    vec3 absNorm = abs(aNormal);
    vec2 uv;
    
    if (absNorm.x > absNorm.y && absNorm.x > absNorm.z) {
        uv = vec2(aPos.z + 0.5, aPos.y + 0.5);
        if (aNormal.x > 0) uv.x = 1.0 - uv.x;
    } else if (absNorm.y > absNorm.x && absNorm.y > absNorm.z) {
        uv = vec2(aPos.x + 0.5, aPos.z + 0.5);
        if (aNormal.y < 0) uv.x = 1.0 - uv.x;
    } else {
        uv = vec2(aPos.x + 0.5, aPos.y + 0.5);
        if (aNormal.z > 0) uv.x = 1.0 - uv.x;
    }
    TexCoord = vec2(uv.x, 1.0 - uv.y);
}
)";

    const char* fragShader = R"(
#version 330 core
out vec4 FragColor;
in vec3 ourColor;
in vec2 TexCoord;
in vec3 Normal;
uniform sampler2D texture0;
uniform sampler2D texture1;
uniform sampler2D texture2;
uniform sampler2D texture3;
uniform sampler2D texture4;
uniform sampler2D texture5;
uniform int hasTexture[6];

vec4 getFaceTexture(vec3 norm) {
    if (abs(norm.z - 1.0) < 0.1 && hasTexture[0] == 1) return texture(texture0, TexCoord);
    if (abs(norm.z + 1.0) < 0.1 && hasTexture[1] == 1) return texture(texture1, TexCoord);
    if (abs(norm.x + 1.0) < 0.1 && hasTexture[2] == 1) return texture(texture2, TexCoord);
    if (abs(norm.x - 1.0) < 0.1 && hasTexture[3] == 1) return texture(texture3, TexCoord);
    if (abs(norm.y - 1.0) < 0.1 && hasTexture[4] == 1) return texture(texture4, TexCoord);
    if (abs(norm.y + 1.0) < 0.1 && hasTexture[5] == 1) return texture(texture5, TexCoord);
    return vec4(ourColor, 1.0);
}

void main() {
    FragColor = getFaceTexture(normalize(Normal));
}
)";

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertShader, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragShader, NULL);
    glCompileShader(fragmentShader);

    unsigned int program = glCreateProgram();
    glAttachShader(program, vertexShader);
    glAttachShader(program, fragmentShader);
    glLinkProgram(program);

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return program;
}

static rvTexture* loadTextureFile(const char* path)
{
    int width, height, channels;
    unsigned char* data = stbi_load(path, &width, &height, &channels, 0);
    if (!data) return NULL;

    rvTexture* tex = new rvTexture();
    tex->width = width;
    tex->height = height;

    glGenTextures(1, &tex->id);
    glBindTexture(GL_TEXTURE_2D, tex->id);
    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    // Parâmetros padrão (serão sobrescritos pelo filtro depois)
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    stbi_image_free(data);
    return tex;
}

RV_API void rvLinkObjectImage(rvObject* obj, int face, const char* imagePath)
{
    if (!obj || !imagePath) return;

    // Pode linkar textura em QUALQUER momento antes do finish
    if (obj->state >= OBJ_STATE_FINISHED) return;

    int width, height, channels;
    unsigned char* data = stbi_load(imagePath, &width, &height, &channels, 0);
    if (!data) {
        printf("stb_image failed: %s | reason: %s\n", imagePath, stbi_failure_reason());
        return;
    }

    unsigned int texID = 0;
    glGenTextures(1, &texID);
    glBindTexture(GL_TEXTURE_2D, texID);

    GLenum format = (channels == 4) ? GL_RGBA : GL_RGB;
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);

    GLint filter = (obj->imageFilter == RV_FILTER_PIXEL) ? GL_NEAREST : GL_LINEAR;
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filter);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filter);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);

    // Aplica na(s) face(s)
    if (face == RV_OBJECT_FACE_ALL) {
        for (int i = 0; i < 6; i++) {
            if (obj->textures[i]) glDeleteTextures(1, &obj->textures[i]);
            obj->textures[i] = texID;
            obj->textureLoaded[i] = 1;
        }
    } else if (face >= 0 && face < 6) {
        if (obj->textures[face]) glDeleteTextures(1, &obj->textures[face]);
        obj->textures[face] = texID;
        obj->textureLoaded[face] = 1;
    } else {
        glDeleteTextures(1, &texID);
        return;
    }
}


RV_API void rvBindImageFilter(rvObject* obj, int filter)
{
    if (!obj) return;
    // Permitir alterar o filtro mesmo depois de finalizado, mas reaplicar nas texturas
    obj->imageFilter = filter;

    GLint filterMode = (filter == RV_FILTER_PIXEL) ? GL_NEAREST : GL_LINEAR;
    for (int i = 0; i < 6; i++) {
        if (obj->textureLoaded[i]) {
            glBindTexture(GL_TEXTURE_2D, obj->textures[i]);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filterMode);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filterMode);
        }
    }
}

RV_API unsigned int rvGetTextureShader()
{
    if (textureShader == 0) {
        textureShader = createMultiTextureShader();
    }
    return textureShader;
}