#version 460
layout (location = 0) in vec2 aVtCoord;
layout (location = 1) in vec2 aTexCoord;
uniform mat4 ModelMat;
out vec2 TexCoord;
void main()
{
    gl_Position = ModelMat*vec4(aVtCoord.x, aVtCoord.y, 0.0, 1.0);
    TexCoord = aTexCoord;
}