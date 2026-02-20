#include <river.h>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>
#include <vector>
#include <cstring>
#include <cmath>
#include <cfloat>
#include <stdlib.h>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#include <_rv_types.h>

int currentWindowWidth = 800;
int currentWindowHeight = 600;
unsigned int shaderProgram = 0;
extern bool camera_active;
extern float camera_view_matrix[16];
extern float camera_proj_matrix[16];

enum ObjectState
{
    OBJ_STATE_CREATED = 0,
    OBJ_STATE_VERTICES_LINKED,
    OBJ_STATE_TYPE_LINKED,
    OBJ_STATE_COLOR_BOUND,
    OBJ_STATE_FINISHED
};

struct rvShader
{
    unsigned int id;
    int type;
    char *source;
    int useModel;
    int useView;
    int useProjection;
    int colorMode;
    int lightMode;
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
    rvShader *vertexShader;
    rvShader *fragmentShader;
    unsigned int textures[6];
    int textureLoaded[6];
    int imageFilter;
};

static unsigned int defaultShaderProgram = 0;
static int modelLoc = -1, viewLoc = -1, projLoc = -1;
static int lightTypeLoc = -1, lightColorLoc = -1, lightIntensityLoc = -1;
static int lightPosLoc = -1, lightDirLoc = -1, ambientColorLoc = -1, viewPosLoc = -1;
static int overrideColorLoc = -1;

struct LightConfig
{
    int type;
    Vector3 color;
    float intensity;
    Vector3 position;
    Vector3 direction;
    float cutoff;
    float outerCutoff;
};

static LightConfig currentLight = {
    RV_LIGHT_POINT,
    {1.0f, 1.0f, 1.0f},
    1.0f,
    {5.0f, 5.0f, 5.0f},
    {0.0f, -1.0f, 0.0f},
    cosf(12.5f * 3.14159f / 180.0f),
    cosf(17.5f * 3.14159f / 180.0f)};

static float ambientLight[3] = {0.1f, 0.1f, 0.1f};

static const char *defaultVertexShader = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aColor;
layout (location = 2) in vec3 aNormal;

out vec3 Normal;
out vec3 FragPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main() {
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;
}
)";

static const char *defaultFragmentShader = R"(
#version 330 core
out vec4 FragColor;

in vec3 Normal;
in vec3 FragPos;

uniform int lightType;
uniform vec3 lightColor;
uniform float lightIntensity;
uniform vec3 lightPos;
uniform vec3 lightDir;
uniform float lightCutoff;
uniform float lightOuterCutoff;
uniform vec3 ambientColor;
uniform vec3 viewPos;
uniform vec3 overrideColor;

void main() {
    vec3 norm = normalize(Normal);
    vec3 lightDirNormalized;

    if (lightType == 0) {
        lightDirNormalized = normalize(-lightDir);
    } else {
        lightDirNormalized = normalize(lightPos - FragPos);
    }

    vec3 ambient = ambientColor * overrideColor;

    float diff = max(dot(norm, lightDirNormalized), 0.0);
    vec3 diffuse = diff * overrideColor * lightIntensity;

    vec3 viewDir = normalize(viewPos - FragPos);
    vec3 reflectDir = reflect(-lightDirNormalized, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32.0);
    vec3 specular = 0.5 * spec * lightColor * lightIntensity;

    float attenuation = 1.0;
    if (lightType == 1 || lightType == 2) {
        float distance = length(lightPos - FragPos);
        attenuation = 1.0 / (1.0 + 0.09 * distance + 0.032 * distance * distance);
    }

    float spotIntensity = 1.0;
    if (lightType == 2) {
        float theta = dot(lightDirNormalized, normalize(-lightDir));
        float epsilon = lightCutoff - lightOuterCutoff;
        if (theta > lightCutoff) {
            spotIntensity = 1.0;
        } else if (theta > lightOuterCutoff) {
            spotIntensity = (theta - lightOuterCutoff) / epsilon;
        } else {
            spotIntensity = 0.0;
        }
    }

    vec3 result = ambient + (diffuse + specular) * attenuation * spotIntensity;
    result = min(result, vec3(1.0));
    FragColor = vec4(result, 1.0);
}
)";

static void initDefaultShader()
{
    if (defaultShaderProgram != 0)
    {
        glDeleteProgram(defaultShaderProgram);
    }

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &defaultVertexShader, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &defaultFragmentShader, NULL);
    glCompileShader(fragmentShader);

    defaultShaderProgram = glCreateProgram();
    glAttachShader(defaultShaderProgram, vertexShader);
    glAttachShader(defaultShaderProgram, fragmentShader);
    glLinkProgram(defaultShaderProgram);

    modelLoc = glGetUniformLocation(defaultShaderProgram, "model");
    viewLoc = glGetUniformLocation(defaultShaderProgram, "view");
    projLoc = glGetUniformLocation(defaultShaderProgram, "projection");
    overrideColorLoc = glGetUniformLocation(defaultShaderProgram, "overrideColor");
    lightTypeLoc = glGetUniformLocation(defaultShaderProgram, "lightType");
    lightColorLoc = glGetUniformLocation(defaultShaderProgram, "lightColor");
    lightIntensityLoc = glGetUniformLocation(defaultShaderProgram, "lightIntensity");
    lightPosLoc = glGetUniformLocation(defaultShaderProgram, "lightPos");
    lightDirLoc = glGetUniformLocation(defaultShaderProgram, "lightDir");
    ambientColorLoc = glGetUniformLocation(defaultShaderProgram, "ambientColor");
    viewPosLoc = glGetUniformLocation(defaultShaderProgram, "viewPos");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

static std::vector<rvObject *> renderQueue;
static bool renderingActive = false;

RV_API rvObject *rvCreateObject(rvRenderContext *ctx)
{
    (void)ctx;
    rvObject *obj = new rvObject();
    memset(obj, 0, sizeof(rvObject));
    obj->color[0] = 1.0f;
    obj->color[1] = 1.0f;
    obj->color[2] = 1.0f;
    obj->color[3] = 1.0f;
    obj->size = 1.0f;
    obj->type = RV_OBJECT_3D;
    obj->state = OBJ_STATE_CREATED;

    for (int i = 0; i < 6; i++)
    {
        obj->textures[i] = 0;
        obj->textureLoaded[i] = 0;
    }
    obj->imageFilter = RV_FILTER_LINEAR;

    return obj;
}

RV_API void rvLinkVertices(rvObject *obj, float *vertices, int vertexCount)
{
    if (!obj || !vertices || vertexCount <= 0)
        return;
    if (obj->state != OBJ_STATE_CREATED)
        return;

    if (obj->VAO != 0)
        glDeleteVertexArrays(1, &obj->VAO);
    if (obj->VBO != 0)
        glDeleteBuffers(1, &obj->VBO);

    glGenVertexArrays(1, &obj->VAO);
    glGenBuffers(1, &obj->VBO);

    glBindVertexArray(obj->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, obj->VBO);

    glBufferData(GL_ARRAY_BUFFER, vertexCount * 9 * sizeof(float), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void *)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 9 * sizeof(float), (void *)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    obj->vertexCount = vertexCount;
    obj->verticesLinked = true;
    obj->state = OBJ_STATE_VERTICES_LINKED;
}

RV_API void rvLinkType(rvObject *obj, int type)
{
    if (!obj)
        return;
    if (obj->state < OBJ_STATE_VERTICES_LINKED)
        return;
    if (obj->typeLinked)
        return;

    obj->type = type;
    obj->typeLinked = true;
    obj->state = OBJ_STATE_TYPE_LINKED;
}

RV_API void rvBindColor(rvObject *obj, Vector4f color)
{
    if (!obj)
        return;
    if (obj->colorBound)
        return;

    obj->color[0] = color.r;
    obj->color[1] = color.g;
    obj->color[2] = color.b;
    obj->color[3] = color.a;
    obj->colorBound = true;
    obj->state = OBJ_STATE_COLOR_BOUND;
}

RV_API void rvBindScale(rvObject *obj, float size)
{
    if (!obj)
        return;
    if (size <= 0.0f)
        return;
    obj->size = size;
}

RV_API void rvLinkShader(rvObject *obj, int shaderType, const char *source)
{
    if (!obj || !source)
        return;

    auto hasExtension = [](const char *str, const char *ext) -> bool
    {
        size_t len = strlen(str);
        size_t extLen = strlen(ext);
        if (len < extLen)
            return false;
        return strcmp(str + len - extLen, ext) == 0;
    };

    const char *finalSource = source;
    char *fileContent = nullptr;

    if (hasExtension(source, ".vs") || hasExtension(source, ".fs"))
    {
        FILE *file = fopen(source, "rb");
        if (file)
        {
            fseek(file, 0, SEEK_END);
            long size = ftell(file);
            fseek(file, 0, SEEK_SET);
            fileContent = (char *)malloc(size + 1);
            if (fileContent)
            {
                fread(fileContent, 1, size, file);
                fileContent[size] = '\0';
                finalSource = fileContent;
            }
            fclose(file);
        }
    }

    if (shaderType == RV_VERTEX_SHADER)
    {
        if (obj->vertexShaderSource)
            free(obj->vertexShaderSource);
        obj->vertexShaderSource = strdup(finalSource);
    }
    else if (shaderType == RV_FRAGMENT_SHADER)
    {
        if (obj->fragmentShaderSource)
            free(obj->fragmentShaderSource);
        obj->fragmentShaderSource = strdup(finalSource);
    }

    if (fileContent)
        free(fileContent);
}

RV_API void rvFinishObject(rvObject *obj)
{
    if (!obj)
        return;
    if (obj->state >= OBJ_STATE_FINISHED)
        return;
    if (!obj->verticesLinked || !obj->typeLinked)
        return;

    if (!obj->colorBound)
    {
        obj->color[0] = 1.0f;
        obj->color[1] = 1.0f;
        obj->color[2] = 1.0f;
        obj->color[3] = 1.0f;
        obj->colorBound = true;
    }

    if (obj->vertexShader && obj->fragmentShader &&
        obj->vertexShader->source && obj->fragmentShader->source)
    {
        unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, (const char **)&obj->vertexShader->source, NULL);
        glCompileShader(vertexShader);

        unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, (const char **)&obj->fragmentShader->source, NULL);
        glCompileShader(fragmentShader);

        obj->shaderProgram = glCreateProgram();
        glAttachShader(obj->shaderProgram, vertexShader);
        glAttachShader(obj->shaderProgram, fragmentShader);
        glLinkProgram(obj->shaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
    }

    else if (obj->vertexShaderSource && obj->fragmentShaderSource)
    {
        unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
        glShaderSource(vertexShader, 1, (const char **)&obj->vertexShaderSource, NULL);
        glCompileShader(vertexShader);

        unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
        glShaderSource(fragmentShader, 1, (const char **)&obj->fragmentShaderSource, NULL);
        glCompileShader(fragmentShader);

        obj->shaderProgram = glCreateProgram();
        glAttachShader(obj->shaderProgram, vertexShader);
        glAttachShader(obj->shaderProgram, fragmentShader);
        glLinkProgram(obj->shaderProgram);

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        free(obj->vertexShaderSource);
        obj->vertexShaderSource = nullptr;
        free(obj->fragmentShaderSource);
        obj->fragmentShaderSource = nullptr;
    }

    else
    {
        int hasTexture = 0;
        for (int i = 0; i < 6; i++)
        {
            if (obj->textureLoaded[i])
            {
                hasTexture = 1;
                break;
            }
        }

        if (hasTexture)
        {

            extern unsigned int rvGetTextureShader();
            obj->shaderProgram = rvGetTextureShader();
        }
        else
        {
            obj->shaderProgram = 0;
        }
    }

    obj->state = OBJ_STATE_FINISHED;
}

RV_API void rvBindObjectPosition(rvObject *obj, Vector3 pos)
{
    if (!obj)
        return;
    obj->position[0] = pos.x;
    obj->position[1] = pos.y;
    obj->position[2] = pos.z;
}

RV_API void rvBindObjectRotation(rvObject *obj, float rot)
{
    if (!obj)
        return;
    obj->rotation = rot;
}

RV_API void rvBindObjectTilt(rvObject *obj, float tilt)
{
    if (!obj)
        return;
    obj->tilt = tilt;
}

RV_API void rvDestroyObject(rvObject *obj)
{
    if (!obj)
        return;
    if (obj->VAO)
        glDeleteVertexArrays(1, &obj->VAO);
    if (obj->VBO)
        glDeleteBuffers(1, &obj->VBO);
    if (obj->shaderProgram)
        glDeleteProgram(obj->shaderProgram);
    if (obj->vertexShaderSource)
        free(obj->vertexShaderSource);
    if (obj->fragmentShaderSource)
        free(obj->fragmentShaderSource);
    for (int i = 0; i < 6; i++)
    {
        if (obj->textures[i])
            glDeleteTextures(1, &obj->textures[i]);
    }
    delete obj;
}

RV_API void rvBegin()
{
    renderQueue.clear();
    renderingActive = true;
}

RV_API void rvAdd(int type, rvObject *obj)
{
    if (!renderingActive)
        return;
    if (!obj)
        return;
    if (obj->state != OBJ_STATE_FINISHED)
        return;
    if (obj->type != type)
        return;
    renderQueue.push_back(obj);
}

static void multiplyMatrix(float *a, float *b, float *out)
{
    float temp[16];
    for (int i = 0; i < 4; ++i)
    {
        for (int j = 0; j < 4; ++j)
        {
            temp[i * 4 + j] = 0;
            for (int k = 0; k < 4; ++k)
            {
                temp[i * 4 + j] += a[i * 4 + k] * b[k * 4 + j];
            }
        }
    }
    memcpy(out, temp, 16 * sizeof(float));
}

RV_API void rvEnd()
{
    if (!renderingActive)
        return;

    if (renderQueue.empty())
    {
        renderingActive = false;
        return;
    }

    if (defaultShaderProgram == 0)
    {
        initDefaultShader();
    }

    for (rvObject *obj : renderQueue)
    {
        if (!obj || obj->vertexCount == 0)
            continue;

        unsigned int shader = obj->shaderProgram ? obj->shaderProgram : defaultShaderProgram;
        glUseProgram(shader);

        float model[16];
        memset(model, 0, sizeof(model));
        model[0] = obj->size;
        model[5] = obj->size;
        model[10] = obj->size;
        model[15] = 1.0f;

        float rotY[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        if (obj->rotation != 0.0f)
        {
            float angle = obj->rotation * 3.14159265358979323846f / 180.0f;
            float c = cosf(angle);
            float s = sinf(angle);
            rotY[0] = c;
            rotY[2] = s;
            rotY[8] = -s;
            rotY[10] = c;
        }

        float rotX[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1};
        if (obj->tilt != 0.0f)
        {
            float angle = obj->tilt * 3.14159265358979323846f / 180.0f;
            float c = cosf(angle);
            float s = sinf(angle);
            rotX[5] = c;
            rotX[6] = -s;
            rotX[9] = s;
            rotX[10] = c;
        }

        float temp[16];
        multiplyMatrix(rotX, rotY, temp);
        multiplyMatrix(temp, model, model);

        model[12] = obj->position[0];
        model[13] = obj->position[1];
        model[14] = obj->position[2];

        float view[16], proj[16];
        if (camera_active && !std::isnan(camera_view_matrix[0]) && camera_view_matrix[0] != 0)
        {
            memcpy(view, camera_view_matrix, sizeof(view));
            memcpy(proj, camera_proj_matrix, sizeof(proj));
        }
        else
        {
            float view_fixed[16] = {
                1.0f, 0.0f, 0.0f, 0.0f,
                0.0f, 1.0f, 0.0f, 0.0f,
                0.0f, 0.0f, 1.0f, 0.0f,
                0.0f, 0.0f, -10.0f, 1.0f};
            memcpy(view, view_fixed, sizeof(view));

            float fov = 60.0f;
            float aspect = (float)currentWindowWidth / (float)currentWindowHeight;
            if (aspect <= 0.0f)
                aspect = 1.0f;
            float near = 0.1f;
            float far = 1000.0f;
            memset(proj, 0, sizeof(proj));
            float f = 1.0f / tanf(fov * 0.5f * 3.14159265358979323846f / 180.0f);
            proj[0] = f / aspect;
            proj[5] = f;
            proj[10] = (far + near) / (near - far);
            proj[11] = -1.0f;
            proj[14] = (2.0f * far * near) / (near - far);
        }

        if (shader == defaultShaderProgram)
        {
            glUniformMatrix4fv(modelLoc, 1, GL_FALSE, model);
            glUniformMatrix4fv(viewLoc, 1, GL_FALSE, view);
            glUniformMatrix4fv(projLoc, 1, GL_FALSE, proj);
            glUniform3f(overrideColorLoc, obj->color[0], obj->color[1], obj->color[2]);

            glUniform1i(lightTypeLoc, currentLight.type);
            glUniform3f(lightColorLoc, currentLight.color.x, currentLight.color.y, currentLight.color.z);
            glUniform1f(lightIntensityLoc, currentLight.intensity);
            glUniform3f(lightPosLoc, currentLight.position.x, currentLight.position.y, currentLight.position.z);
            glUniform3f(lightDirLoc, currentLight.direction.x, currentLight.direction.y, currentLight.direction.z);
            glUniform3f(ambientColorLoc, ambientLight[0], ambientLight[1], ambientLight[2]);
            glUniform3f(viewPosLoc, 0.0f, 0.0f, 8.0f);
        }
        else
        {
            int loc = glGetUniformLocation(shader, "model");
            if (loc != -1)
                glUniformMatrix4fv(loc, 1, GL_FALSE, model);

            loc = glGetUniformLocation(shader, "view");
            if (loc != -1)
                glUniformMatrix4fv(loc, 1, GL_FALSE, view);

            loc = glGetUniformLocation(shader, "projection");
            if (loc != -1)
                glUniformMatrix4fv(loc, 1, GL_FALSE, proj);

            for (int i = 0; i < 6; i++)
            {
                char texName[32];
                sprintf(texName, "texture%d", i);
                loc = glGetUniformLocation(shader, texName);
                if (loc != -1 && obj->textureLoaded[i])
                {
                    glActiveTexture(GL_TEXTURE0 + i);
                    glBindTexture(GL_TEXTURE_2D, obj->textures[i]);
                    glUniform1i(loc, i);
                }

                char hasTexName[32];
                sprintf(hasTexName, "hasTexture[%d]", i);
                loc = glGetUniformLocation(shader, hasTexName);
                if (loc != -1)
                {
                    glUniform1i(loc, obj->textureLoaded[i] ? 1 : 0);
                }
            }
        }

        glBindVertexArray(obj->VAO);
        glDrawArrays(GL_TRIANGLES, 0, obj->vertexCount);
    }

    renderingActive = false;
}

RV_API void rvSetupLighting(int type, float r, float g, float b, float intensity, float x, float y, float z)
{
    currentLight.type = type;
    currentLight.color = {r, g, b};
    currentLight.intensity = intensity;

    if (type == RV_LIGHT_DIRECTIONAL)
    {
        currentLight.direction = {x, y, z};
    }
    else
    {
        currentLight.position = {x, y, z};
        if (type == RV_LIGHT_SPOT)
        {
            currentLight.direction = {0.0f, -1.0f, 0.0f};
        }
    }
}

RV_API void rvBindAmbientLight(Vector3f color)
{
    ambientLight[0] = color.r;
    ambientLight[1] = color.g;
    ambientLight[2] = color.b;
}

RV_API void rvBindShaderUseModel(rvShader *shader, int use)
{
    if (!shader)
        return;
    shader->useModel = use;
}

RV_API void rvBindShaderUseView(rvShader *shader, int use)
{
    if (!shader)
        return;
    shader->useView = use;
}

RV_API void rvBindShaderUseProjection(rvShader *shader, int use)
{
    if (!shader)
        return;
    shader->useProjection = use;
}

RV_API void rvBindShaderColorMode(rvShader *shader, int mode)
{
    if (!shader)
        return;
    shader->colorMode = mode;
}

RV_API void rvBindShaderLighting(rvShader *shader, int mode)
{
    if (!shader)
        return;
    shader->lightMode = mode;
}

RV_API void rvLinkShaderToObject(rvObject *obj, rvShader *shader)
{
    if (!obj || !shader)
        return;
    if (shader->type == RV_VERTEX_SHADER)
        obj->vertexShader = shader;
    else if (shader->type == RV_FRAGMENT_SHADER)
        obj->fragmentShader = shader;
}

RV_API void rvDestroyShader(rvShader *shader)
{
    if (!shader)
        return;
    if (shader->source)
        free(shader->source);
    delete shader;
}

RV_API void rvLinkMaterialShader(rvMesh *mesh, rvShader *shader)
{
    (void)mesh;
    (void)shader;
}

RV_API void rvUpdateWindowSize(int width, int height)
{
    currentWindowWidth = width;
    currentWindowHeight = height;
}