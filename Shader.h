#pragma once
#include <bits/stdc++.h>
#include "glad/glad.h"
#include "glfw/glfw3.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

class Shader {
public:
    Shader(const char* VtShaderFileName, const char* FmShaderFileName);
    string VtShaderString;
    string FmShaderString;
    const char* VtShaderCode;
    const char* FmShaderCode;
    GLuint ShaderProgram;
    void UseProgram();
    void Set1b(string UniformName, bool UniformInfo);
    void Set1i(string UniformName, int UniformInfo);
    void Set1f(string UniformName, GLfloat UniformInfo);
    void Set2fv(string UniformName, glm::vec2 UniformInfo);
    void Set3fv(string UniformName, glm::vec3 UniformInfo);
    void Set4fv(string UniformName, glm::vec4 UniformInfo);
    void SetMatrix4fv(string UniformName, glm::mat4 UniformInfo);
private:
    void CheckCompileError(GLuint ID, string type);
};
