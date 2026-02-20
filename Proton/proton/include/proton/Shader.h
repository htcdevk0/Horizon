#ifndef PROTON_SHADER_H
#define PROTON_SHADER_H

/*
 * Proton Engine
 * Author: htcdevk0 (Horizon)
 * Repository: https://github.com/htcdevk0/horizon
 * License: MIT (see LICENSE file for details)
 */

#include "PROTONExport.h"
#include <string>

class PROTON_API Shader
{
private:
    unsigned int ID;

public:
    Shader(const char* vertexPath, const char* fragmentPath);
    ~Shader();

    void Use();
    unsigned int GetID() const;
};

#endif
