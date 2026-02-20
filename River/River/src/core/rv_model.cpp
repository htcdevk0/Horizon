#include <river.h>
#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cstring>
#include <algorithm>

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

struct ObjData
{
    std::vector<float> positions;
    std::vector<float> normals;
    std::vector<float> texcoords;
    std::vector<int> posIndices;
    std::vector<int> normalIndices;
    std::vector<int> texcoordIndices;
};

static bool loadObjFile(const char *filepath, ObjData &outData)
{
    std::ifstream file(filepath);
    if (!file.is_open())
        return false;

    std::string line;
    while (std::getline(file, line))
    {
        std::istringstream iss(line);
        std::string prefix;
        iss >> prefix;

        if (prefix == "v")
        {
            float x, y, z;
            iss >> x >> y >> z;
            outData.positions.push_back(x);
            outData.positions.push_back(y);
            outData.positions.push_back(z);
        }
        else if (prefix == "vn")
        {
            float nx, ny, nz;
            iss >> nx >> ny >> nz;
            outData.normals.push_back(nx);
            outData.normals.push_back(ny);
            outData.normals.push_back(nz);
        }
        else if (prefix == "vt")
        {
            float u, v;
            iss >> u >> v;
            outData.texcoords.push_back(u);
            outData.texcoords.push_back(v);
        }
        else if (prefix == "f")
        {

            for (int i = 0; i < 3; ++i)
            {
                std::string token;
                iss >> token;
                if (token.empty())
                    continue;

                std::replace(token.begin(), token.end(), '/', ' ');
                std::istringstream tss(token);

                int vi = 0, ti = 0, ni = 0;
                tss >> vi;
                if (tss.peek() == ' ')
                    tss.get();
                if (!tss.eof())
                    tss >> ti;
                if (tss.peek() == ' ')
                    tss.get();
                if (!tss.eof())
                    tss >> ni;

                outData.posIndices.push_back(vi - 1);
                outData.texcoordIndices.push_back(ti - 1);
                outData.normalIndices.push_back(ni - 1);
            }
        }
    }
    file.close();
    return true;
}

RV_API rvObject *rvCreateModel(rvRenderContext *ctx, const char *filepath)
{
    if (!ctx || !filepath)
        return nullptr;

    ObjData obj;
    if (!loadObjFile(filepath, obj))
        return nullptr;

    if (obj.positions.empty() || obj.posIndices.empty())
        return nullptr;

    std::vector<float> vertexData;
    int faceCount = obj.posIndices.size() / 3;
    for (int i = 0; i < faceCount; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            int idx = i * 3 + j;
            int posIdx = obj.posIndices[idx];
            int normIdx = obj.normalIndices[idx];

            if (posIdx >= 0 && posIdx * 3 + 2 < (int)obj.positions.size())
            {
                vertexData.push_back(obj.positions[posIdx * 3]);
                vertexData.push_back(obj.positions[posIdx * 3 + 1]);
                vertexData.push_back(obj.positions[posIdx * 3 + 2]);
            }
            else
            {
                vertexData.push_back(0.0f);
                vertexData.push_back(0.0f);
                vertexData.push_back(0.0f);
            }

            vertexData.push_back(1.0f);
            vertexData.push_back(1.0f);
            vertexData.push_back(1.0f);

            if (normIdx >= 0 && normIdx * 3 + 2 < (int)obj.normals.size())
            {
                vertexData.push_back(obj.normals[normIdx * 3]);
                vertexData.push_back(obj.normals[normIdx * 3 + 1]);
                vertexData.push_back(obj.normals[normIdx * 3 + 2]);
            }
            else
            {
                vertexData.push_back(0.0f);
                vertexData.push_back(1.0f);
                vertexData.push_back(0.0f);
            }
        }
    }

    int vertexCount = vertexData.size() / 9;

    rvObject *objRiver = rvCreateObject(ctx);
    if (!objRiver)
        return nullptr;

    rvLinkVertices(objRiver, vertexData.data(), vertexCount);
    rvLinkType(objRiver, RV_OBJECT_3D);

    rvFinishObject(objRiver);

    return objRiver;
}

RV_API rvModel *rvLoadModel(const char *filepath)
{

    return (rvModel *)rvCreateModel(nullptr, filepath);
}
