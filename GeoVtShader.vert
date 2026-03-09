#version 460
layout(location = 0)in vec2 aVtCoord;
uniform mat4 ModelMat;
void main(){
    gl_Position = ModelMat*vec4(aVtCoord.x, aVtCoord.y, 0.0, 1.0);
}