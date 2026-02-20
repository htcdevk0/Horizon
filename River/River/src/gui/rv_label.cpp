#include <river.h>
#include <glad/glad.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ft2build.h>
#include FT_FREETYPE_H

#ifdef _WIN32
#define RIVER_BUILD_DLL
#endif

typedef struct Character
{
    unsigned int TextureID;
    int Width;
    int Height;
    int BearingX;
    int BearingY;
    unsigned int Advance;
} Character;

enum LabelState
{
    LABEL_STATE_CREATED = 0,
    LABEL_STATE_FINISHED
};

struct rvLabel
{
    char *text;
    char *fontPath;
    int fontSize;
    float position[3];
    float color[3];
    Character characters[128];
    unsigned int VAO;
    unsigned int VBO;
    FT_Library ft;
    FT_Face face;
    int fontLoaded;
    int state;
};

static Character emptyChar = {0, 0, 0, 0, 0, 0};

static rvLabel **labelRenderQueue = NULL;
static int labelQueueCapacity = 0;
static int labelQueueSize = 0;
static int labelRenderingActive = 0;

static unsigned int textShaderProgram = 0;
static int textProjectionLoc = -1;
static int textTextLoc = -1;
static int textColorLoc = -1;

static const char *textVertexShader =
    "#version 330 core\n"
    "layout (location = 0) in vec4 vertex;\n"
    "out vec2 TexCoords;\n"
    "uniform mat4 projection;\n"
    "void main() {\n"
    "    gl_Position = projection * vec4(vertex.xy, 0.0, 1.0);\n"
    "    TexCoords = vertex.zw;\n"
    "}\n";

static const char *textFragmentShader =
    "#version 330 core\n"
    "in vec2 TexCoords;\n"
    "out vec4 color;\n"
    "uniform sampler2D text;\n"
    "uniform vec3 textColor;\n"
    "void main() {\n"
    "    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(text, TexCoords).r);\n"
    "    color = vec4(textColor, 1.0) * sampled;\n"
    "}\n";

static void initTextShader()
{
    if (textShaderProgram != 0)
        return;

    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &textVertexShader, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &textFragmentShader, NULL);
    glCompileShader(fragmentShader);

    textShaderProgram = glCreateProgram();
    glAttachShader(textShaderProgram, vertexShader);
    glAttachShader(textShaderProgram, fragmentShader);
    glLinkProgram(textShaderProgram);

    textProjectionLoc = glGetUniformLocation(textShaderProgram, "projection");
    textTextLoc = glGetUniformLocation(textShaderProgram, "text");
    textColorLoc = glGetUniformLocation(textShaderProgram, "textColor");

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);
}

RV_API rvLabel *rvCreateLabel(rvRenderContext *ctx, const char *fontPath)
{
    (void)ctx;
    if (!fontPath)
        return NULL;

    rvLabel *label = (rvLabel *)malloc(sizeof(rvLabel));
    if (!label)
        return NULL;

    label->text = NULL;
    label->fontPath = strdup(fontPath);
    label->fontSize = 16;
    label->position[0] = 0.0f;
    label->position[1] = 0.0f;
    label->position[2] = 0.0f;
    label->color[0] = 1.0f;
    label->color[1] = 1.0f;
    label->color[2] = 1.0f;
    label->fontLoaded = 0;
    label->state = LABEL_STATE_CREATED;

    for (int i = 0; i < 128; i++)
        label->characters[i] = emptyChar;

    if (FT_Init_FreeType(&label->ft))
    {
        fprintf(stderr, "ERROR: Failed to initialize FreeType\n");
        free(label->fontPath);
        free(label);
        return NULL;
    }

    if (FT_New_Face(label->ft, fontPath, 0, &label->face))
    {
        fprintf(stderr, "ERROR: Failed to load font: %s\n", fontPath);
        FT_Done_FreeType(label->ft);
        free(label->fontPath);
        free(label);
        return NULL;
    }

    FT_Set_Pixel_Sizes(label->face, 0, label->fontSize);

    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (unsigned char c = 0; c < 128; c++)
    {
        if (FT_Load_Char(label->face, c, FT_LOAD_RENDER))
            continue;

        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            label->face->glyph->bitmap.width,
            label->face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            label->face->glyph->bitmap.buffer);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        label->characters[c].TextureID = texture;
        label->characters[c].Width = label->face->glyph->bitmap.width;
        label->characters[c].Height = label->face->glyph->bitmap.rows;
        label->characters[c].BearingX = label->face->glyph->bitmap_left;
        label->characters[c].BearingY = label->face->glyph->bitmap_top;
        label->characters[c].Advance = (unsigned int)label->face->glyph->advance.x;
    }

    glGenVertexArrays(1, &label->VAO);
    glGenBuffers(1, &label->VBO);
    glBindVertexArray(label->VAO);
    glBindBuffer(GL_ARRAY_BUFFER, label->VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6 * 4, NULL, GL_DYNAMIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(float), 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    label->fontLoaded = 1;
    return label;
}

RV_API void rvBindLabelText(rvLabel *label, const char *text)
{
    if (!label || label->state != LABEL_STATE_CREATED)
        return;
    if (label->text)
        free(label->text);
    label->text = text ? strdup(text) : NULL;
}

RV_API void rvBindLabelPosition(rvLabel *label, float x, float y, float z)
{
    if (!label || label->state != LABEL_STATE_CREATED)
        return;
    label->position[0] = x;
    label->position[1] = y;
    label->position[2] = z;
}

RV_API void rvBindLabelColor(rvLabel *label, float r, float g, float b)
{
    if (!label || label->state != LABEL_STATE_CREATED)
        return;
    label->color[0] = r;
    label->color[1] = g;
    label->color[2] = b;
}

static void reloadCharacters(rvLabel *label)
{
    if (!label->fontLoaded)
        return;

    for (int i = 0; i < 128; i++)
    {
        if (label->characters[i].TextureID)
            glDeleteTextures(1, &label->characters[i].TextureID);
        label->characters[i] = emptyChar;
    }

    FT_Set_Pixel_Sizes(label->face, 0, label->fontSize);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    for (unsigned char c = 0; c < 128; c++)
    {
        if (FT_Load_Char(label->face, c, FT_LOAD_RENDER))
            continue;

        unsigned int texture;
        glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RED,
            label->face->glyph->bitmap.width,
            label->face->glyph->bitmap.rows,
            0,
            GL_RED,
            GL_UNSIGNED_BYTE,
            label->face->glyph->bitmap.buffer);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        label->characters[c].TextureID = texture;
        label->characters[c].Width = label->face->glyph->bitmap.width;
        label->characters[c].Height = label->face->glyph->bitmap.rows;
        label->characters[c].BearingX = label->face->glyph->bitmap_left;
        label->characters[c].BearingY = label->face->glyph->bitmap_top;
        label->characters[c].Advance = (unsigned int)label->face->glyph->advance.x;
    }
}

RV_API void rvBindLabelFontSize(rvLabel *label, int fontSize)
{
    if (!label || label->state != LABEL_STATE_CREATED)
        return;
    if (fontSize <= 0)
        return;
    label->fontSize = fontSize;
    reloadCharacters(label);
}

RV_API void rvFinishLabel(rvLabel *label)
{
    if (!label)
        return;
    if (label->state != LABEL_STATE_CREATED)
        return;
    label->state = LABEL_STATE_FINISHED;
}

RV_API void rvDestroyLabel(rvLabel *label)
{
    if (!label)
        return;

    for (int i = 0; i < 128; i++)
    {
        if (label->characters[i].TextureID)
            glDeleteTextures(1, &label->characters[i].TextureID);
    }

    if (label->VAO)
        glDeleteVertexArrays(1, &label->VAO);
    if (label->VBO)
        glDeleteBuffers(1, &label->VBO);

    if (label->face)
        FT_Done_Face(label->face);
    if (label->ft)
        FT_Done_FreeType(label->ft);

    if (label->text)
        free(label->text);
    if (label->fontPath)
        free(label->fontPath);
    free(label);
}

RV_API void rvBeginl()
{
    labelQueueSize = 0;
    labelRenderingActive = 1;
}

RV_API void rvAddl(rvLabel *label)
{
    if (!labelRenderingActive)
        return;
    if (!label)
        return;
    if (label->state != LABEL_STATE_FINISHED)
        return;

    if (labelQueueSize >= labelQueueCapacity)
    {
        int newCapacity = labelQueueCapacity == 0 ? 8 : labelQueueCapacity * 2;
        rvLabel **newQueue = (rvLabel **)realloc(labelRenderQueue, newCapacity * sizeof(rvLabel *));
        if (!newQueue)
            return;
        labelRenderQueue = newQueue;
        labelQueueCapacity = newCapacity;
    }
    labelRenderQueue[labelQueueSize++] = label;
}

RV_API void rvEndl()
{
    if (!labelRenderingActive)
        return;

    if (labelQueueSize == 0)
    {
        labelRenderingActive = 0;
        return;
    }

    initTextShader();

    GLboolean blendEnabled = glIsEnabled(GL_BLEND);
    GLboolean depthTest = glIsEnabled(GL_DEPTH_TEST);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDisable(GL_DEPTH_TEST);

    glUseProgram(textShaderProgram);

    int viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    float screenWidth = (float)viewport[2];
    float screenHeight = (float)viewport[3];

    float projection[16] = {
        2.0f / screenWidth, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f / screenHeight, 0.0f, 0.0f,
        0.0f, 0.0f, -1.0f, 0.0f,
        -1.0f, -1.0f, 0.0f, 1.0f};
    glUniformMatrix4fv(textProjectionLoc, 1, GL_FALSE, projection);

    for (int i = 0; i < labelQueueSize; i++)
    {
        rvLabel *label = labelRenderQueue[i];
        if (!label || !label->text || label->text[0] == '\0')
            continue;

        glUniform3f(textColorLoc, label->color[0], label->color[1], label->color[2]);

        float x = label->position[0];
        float y = label->position[1];

        glBindVertexArray(label->VAO);

        for (const char *p = label->text; *p; p++)
        {
            unsigned char c = (unsigned char)*p;
            if (c >= 128)
                continue;
            Character ch = label->characters[c];
            if (ch.TextureID == 0)
                continue;

            float xpos = x + ch.BearingX;
            float ypos = screenHeight - y - (ch.Height - ch.BearingY);

            float w = (float)ch.Width;
            float h = (float)ch.Height;

            float vertices[6][4] = {
                {xpos, ypos + h, 0.0f, 0.0f},
                {xpos, ypos, 0.0f, 1.0f},
                {xpos + w, ypos, 1.0f, 1.0f},

                {xpos, ypos + h, 0.0f, 0.0f},
                {xpos + w, ypos, 1.0f, 1.0f},
                {xpos + w, ypos + h, 1.0f, 0.0f}};

            glBindTexture(GL_TEXTURE_2D, ch.TextureID);
            glBindBuffer(GL_ARRAY_BUFFER, label->VBO);
            glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(vertices), vertices);
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glDrawArrays(GL_TRIANGLES, 0, 6);

            x += (float)(ch.Advance >> 6);
        }

        glBindVertexArray(0);
    }

    glBindTexture(GL_TEXTURE_2D, 0);

    if (!blendEnabled)
        glDisable(GL_BLEND);
    if (depthTest)
        glEnable(GL_DEPTH_TEST);

    labelRenderingActive = 0;
}