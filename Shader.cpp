#include "Shader.h"
#include <bits/stdc++.h>
#include "glad/glad.h"
#include "glfw/glfw3.h"
#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>

using namespace std;

Shader::Shader(const char* VtShaderFileName, const char* FmShaderFileName){
    ifstream VtShaderFile;
    ifstream FmShaderFile;

    stringstream VtShaderSStream;
    stringstream FmShaderSStream;

    VtShaderFile.exceptions(ifstream::failbit | ifstream::badbit);
    FmShaderFile.exceptions(ifstream::failbit | ifstream::badbit);

    try{
        VtShaderFile.open(VtShaderFileName);
        FmShaderFile.open(FmShaderFileName);

        VtShaderSStream << VtShaderFile.rdbuf(); // read buffer
        FmShaderSStream << FmShaderFile.rdbuf(); // read buffer

        VtShaderFile.close();
        FmShaderFile.close();

        VtShaderString = VtShaderSStream.str();
        FmShaderString = FmShaderSStream.str();

        VtShaderCode = VtShaderString.c_str();
        FmShaderCode = FmShaderString.c_str();

        //生成一個型別為GL unsigned int、名為VtShader的頂點著色器
        GLuint VtShader = glCreateShader(GL_VERTEX_SHADER);
        //向頂點著色器設定一串型別為const char*、名為VtShaderCode的程式碼，第四個參數可以先輸入nullptr
        glShaderSource(VtShader, 1, &VtShaderCode, nullptr);
        //對頂點著色器進行編譯
        glCompileShader(VtShader);
        CheckCompileError(VtShader, "VERTEX");
        //生成一個型別為GL unsigned int、名為FmShader的片段著色器
        GLuint FmShader = glCreateShader(GL_FRAGMENT_SHADER);
        //向片段著色器設定一串型別為const char*、名為FmShaderCode的程式碼，第四個參數可以先輸入nullptr
        glShaderSource(FmShader, 1, &FmShaderCode, nullptr);
        //對片段著色器進行編譯
        glCompileShader(FmShader);
        CheckCompileError(FmShader, "FRAGMENT");

        ShaderProgram = glCreateProgram();//製作一個型別為GL unsigned int、名為ShaderProgram的著色器方案
        glAttachShader(ShaderProgram, VtShader);//將我們的頂點著色器附加到我們的著色器方案上
        glAttachShader(ShaderProgram, FmShader);//將我們的片段著色器附加到我們的著色器方案上
        glLinkProgram(ShaderProgram);//將我們的著色器方案裡的各個著色器進行連結
        glUseProgram(ShaderProgram);//使用我們的著色器方案
        glDeleteShader(VtShader);//刪除我們的頂點著色器以釋放資源
        glDeleteShader(FmShader);//刪除我們的片段著色器以釋放資源
        CheckCompileError(ShaderProgram, "PROGRAM");
    }
    catch(std::ifstream::failure &ex){
        cout << "ERROR::SHADER::FILE_NOT_SUCCESSFULLY_READ" << endl;
    }
}
void Shader::UseProgram(){
    glUseProgram(ShaderProgram);
}

void Shader::CheckCompileError(GLuint ID, string type){
    GLint success;
    GLchar InfoLog[1024];

    if(type != "PROGRAM"){
        glGetShaderiv(ID, GL_COMPILE_STATUS, &success);
        if(!success){
            glGetShaderInfoLog(ID, 1024, NULL, InfoLog);
            cout << "ERROR::SHADER::" << type << "::COMPILATION_FAILED\n" << InfoLog << endl;
        }
    }
    else{
        glGetProgramiv(ID, GL_LINK_STATUS, &success);
        if(!success){
            glGetProgramInfoLog(ID, 1024, NULL, InfoLog);
            cout << "ERROR::PROGRAM::COMPILATION_FAILED\n" << InfoLog << endl;
        }
    }
}

void Shader::Set1b(string UniformName,  bool UniformInfo){
    glUniform1i(glGetUniformLocation(ShaderProgram, UniformName.c_str()), UniformInfo);
}

void Shader::Set1i(string UniformName, int UniformInfo){
    glUniform1i(glGetUniformLocation(ShaderProgram, UniformName.c_str()), UniformInfo);
}

void Shader::Set1f(string UniformName, GLfloat UniformInfo){
    glUniform1f(glGetUniformLocation(ShaderProgram, UniformName.c_str()), UniformInfo);
}

void Shader::Set2fv(std::string UniformName, glm::vec2 UniformInfo) {
    glUniform2fv(glGetUniformLocation(ShaderProgram, UniformName.c_str()), 1, glm::value_ptr(UniformInfo));
}

void Shader::Set3fv(std::string UniformName, glm::vec3 UniformInfo) {
    glUniform3fv(glGetUniformLocation(ShaderProgram, UniformName.c_str()), 1, glm::value_ptr(UniformInfo));
}

void Shader::Set4fv(std::string UniformName, glm::vec4 UniformInfo) {
    glUniform4fv(glGetUniformLocation(ShaderProgram, UniformName.c_str()), 1, glm::value_ptr(UniformInfo));
}

void Shader::SetMatrix4fv(std::string UniformName, glm::mat4 UniformInfo){
    glUniformMatrix4fv(glGetUniformLocation(ShaderProgram, UniformName.c_str()), 1, GL_FALSE, glm::value_ptr(UniformInfo));
}

