#version 460
in vec2 TexCoord;
uniform sampler2D Texture;
uniform float Opacity;
uniform vec4 Color;
out vec4 FmColor;
void main(){
    FmColor = texture(Texture, TexCoord)*Color;
}