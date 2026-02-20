#include <river.h>
#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstring>

/*
 * Made by: htcdevk0 (Horizon)
 * For more information, visit: https://horizondev.io
 * Version: 1.0.0
 * Build for linux - Mingw - C/C++
 * Attention! This is a pre-alpha version
 */

#include "_rv_types.h"

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

typedef struct rvMesh rvMesh;

typedef struct rvShader
{
    unsigned int id;
    int *locs;
    char *vertexShader;
    char *fragmentShader;
} rvShader;

typedef struct
{
    unsigned int id;
    int type;
    char *source;
    char *vertexShader;
    char *fragmentShader;
} InternalShader;

static char *loadFileToString(const char *fileName)
{
    std::ifstream file(fileName);
    if (!file.is_open())
        return NULL;

    std::stringstream buffer;
    buffer << file.rdbuf();

    char *result = new char[buffer.str().length() + 1];
    strcpy(result, buffer.str().c_str());
    return result;
}

static unsigned int compileShader(const char *source, int type)
{
    unsigned int shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);

    int success;
    char infoLog[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, NULL, infoLog);
        return 0;
    }
    return shader;
}

RV_API rvShader *rvLoadShader(const char *vsFileName, const char *fsFileName)
{
    char *vsCode = loadFileToString(vsFileName);
    char *fsCode = loadFileToString(fsFileName);

    if (!vsCode || !fsCode)
    {
        delete[] vsCode;
        delete[] fsCode;
        return NULL;
    }

    rvShader *shader = new rvShader();

    unsigned int vertex = compileShader(vsCode, GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fsCode, GL_FRAGMENT_SHADER);

    if (!vertex || !fragment)
    {
        delete[] vsCode;
        delete[] fsCode;
        delete shader;
        return NULL;
    }

    shader->id = glCreateProgram();
    glAttachShader(shader->id, vertex);
    glAttachShader(shader->id, fragment);
    glLinkProgram(shader->id);

    int success;
    glGetProgramiv(shader->id, GL_LINK_STATUS, &success);
    if (!success)
    {
        char infoLog[512];
        glGetProgramInfoLog(shader->id, 512, NULL, infoLog);
        delete[] vsCode;
        delete[] fsCode;
        delete shader;
        return NULL;
    }

    shader->vertexShader = vsCode;
    shader->fragmentShader = fsCode;
    shader->locs = new int[32];
    for (int i = 0; i < 32; i++)
        shader->locs[i] = -1;

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return shader;
}

RV_API rvShader *rvLoadShaderFromMemory(const char *vsCode, const char *fsCode)
{
    if (!vsCode || !fsCode)
        return NULL;

    rvShader *shader = new rvShader();

    unsigned int vertex = compileShader(vsCode, GL_VERTEX_SHADER);
    unsigned int fragment = compileShader(fsCode, GL_FRAGMENT_SHADER);

    if (!vertex || !fragment)
    {
        delete shader;
        return NULL;
    }

    shader->id = glCreateProgram();
    glAttachShader(shader->id, vertex);
    glAttachShader(shader->id, fragment);
    glLinkProgram(shader->id);

    int success;
    glGetProgramiv(shader->id, GL_LINK_STATUS, &success);
    if (!success)
    {
        delete shader;
        return NULL;
    }

    shader->vertexShader = NULL;
    shader->fragmentShader = NULL;
    shader->locs = new int[32];
    for (int i = 0; i < 32; i++)
        shader->locs[i] = -1;

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return shader;
}

RV_API void rvUnloadShader(rvShader *shader)
{
    if (!shader)
        return;

    if (shader->id)
        glDeleteProgram(shader->id);
    delete[] shader->vertexShader;
    delete[] shader->fragmentShader;
    delete[] shader->locs;
    delete shader;
}

RV_API void rvUseShader(rvShader *shader)
{
    if (shader && shader->id != 0)
    {
        glUseProgram(shader->id);
    }
    else
    {
        glUseProgram(shaderProgram);
    }
}

RV_API int rvGetShaderLocation(rvShader *shader, const char *uniformName)
{
    if (!shader || !uniformName)
        return -1;

    for (int i = 0; i < 32; i++)
    {
        if (shader->locs[i] == -1)
        {
            shader->locs[i] = glGetUniformLocation(shader->id, uniformName);
            return shader->locs[i];
        }
    }

    return glGetUniformLocation(shader->id, uniformName);
}

RV_API void rvSetShaderValue(rvShader *shader, int locIndex, const void *value, int uniformType)
{
    if (!shader || locIndex == -1 || !value)
        return;

    glUseProgram(shader->id);

    switch (uniformType)
    {
    case 0:
        glUniform1f(locIndex, *(float *)value);
        break;
    case 1:
        glUniform2fv(locIndex, 1, (float *)value);
        break;
    case 2:
        glUniform3fv(locIndex, 1, (float *)value);
        break;
    case 3:
        glUniform4fv(locIndex, 1, (float *)value);
        break;
    case 4:
        glUniformMatrix4fv(locIndex, 1, GL_FALSE, (float *)value);
        break;
    case 5:
        glUniform1i(locIndex, *(int *)value);
        break;
    }
}

RV_API rvShader *rvCreateShaderFromSource(int type, const char *source)
{
    if (!source)
        return NULL;

    InternalShader *shader = (InternalShader *)malloc(sizeof(InternalShader));
    if (!shader)
        return NULL;

    shader->type = type;

    shader->source = (char *)malloc(strlen(source) + 1);
    if (!shader->source)
    {
        free(shader);
        return NULL;
    }
    strcpy(shader->source, source);

    GLenum glType;
    if (type == RV_VERTEX_SHADER)
        glType = GL_VERTEX_SHADER;
    else if (type == RV_FRAGMENT_SHADER)
        glType = GL_FRAGMENT_SHADER;
    else
    {
        free(shader->source);
        free(shader);
        return NULL;
    }

    shader->id = glCreateShader(glType);
    glShaderSource(shader->id, 1, &source, NULL);
    glCompileShader(shader->id);

#ifdef DEBUG
    int success;
    char infoLog[512];
    glGetShaderiv(shader->id, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader->id, 512, NULL, infoLog);
    }
#endif

    return (rvShader *)shader;
}