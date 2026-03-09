#version 460
in vec2 TexCoord;
uniform sampler2D Texture;
uniform int KernelEffect;
uniform int ColorEffect;
uniform bool Alpha;
out vec4 FmColor;

const float offset = 1.0/300.0;
void main(){
    vec2 offsets[9] = vec2[](
        vec2(-offset, offset), vec2(0.0, offset), vec2(offset, offset),
        vec2(-offset, 0.0), vec2(0.0, 0.0), vec2(offset, 0.0),
        vec2(-offset, -offset), vec2(0.0, -offset), vec2(offset, -offset)
    );
    vec3 SampleTexture[9];
    for(int i=0; i<9; i++){
        SampleTexture[i] = vec3(texture(Texture, TexCoord.st + offsets[i]));
    }
    vec3 SampleColor = vec3(0.0);
    if(KernelEffect == 0){//Custom
        float kernel[9] = float[](
            0, 0, 0,
            0, 1, 0,
            0, 0, 0
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 1){//Blur
        float kernel[9] = float[](
            1.0/16.0, 2.0/16.0, 1.0/16.0,
            2.0/16.0, 4.0/16.0, 2.0/16.0,
            1.0/16.0, 2.0/16.0, 1.0/16.0
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 2){//Emboss
        float kernel[9] = float[](
            -2, -1, 0,
            -1, 1, 1,
            0, 1, 2
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 3){//Outline
        float kernel[9] = float[](
            -1, -1, -1,
            -1, 8, -1,
            -1, -1, -1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 4){//Sharpen
        float kernel[9] = float[](
            -1, -2, -1,
            -2, 13, -2,
            -1, -2, -1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 5){//LeftSobel
        float kernel[9] = float[](
            1, 0 ,-1,
            2, 0, -2,
            1, 0, -1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 6){//RightSobel
        float kernel[9] = float[](
            -1, 0, 1,
            -2, 0, 2,
            -1, 0, 1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 7){//TopSobel
        float kernel[9] = float[](
            1, 2, 1,
            0, 0, 0,
            -1, -2, -1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }
    else if(KernelEffect == 8){//BottomSobel
        float kernel[9] = float[](
            -1, -2, -1,
            0, 0, 0,
            1, 2, 1
        );
        for(int i=0; i<9; i++){
            SampleColor += SampleTexture[i]*kernel[i];
        }
    }

    if(ColorEffect == 0){// Custom
        FmColor = vec4(SampleColor, 1.0);
    }
    else if(ColorEffect == 1){//Mono
        float Average = (SampleColor.r + SampleColor.g + SampleColor.b)/3;
        FmColor = vec4(Average, Average, Average, 1.0);
    }
    else if(ColorEffect == 2){//Inversion
        FmColor = vec4(1.0 - SampleColor, 1.0);
    }
    else if(ColorEffect == 3){//Red
        FmColor = vec4(SampleColor.r , SampleColor.g*0.8, SampleColor.b*0.8, 1.0);
    }
    else if(ColorEffect == 4){//Green
        FmColor = vec4(SampleColor.r*0.8 , SampleColor.g, SampleColor.b*0.8, 1.0);
    }
    else if(ColorEffect == 5){//Blue
        FmColor = vec4(SampleColor.r*0.8 , SampleColor.g*0.8, SampleColor.b, 1.0);
    }
    else if(ColorEffect == 6){//Red-Green
        FmColor = vec4(SampleColor.r , SampleColor.g, SampleColor.b*0.8, 1.0);
    }
    else if(ColorEffect == 7){//Green-Blue
        FmColor = vec4(SampleColor.r*0.8 , SampleColor.g, SampleColor.b, 1.0);
    }
    else if(ColorEffect == 8){//Red-Blue
        FmColor = vec4(SampleColor.r , SampleColor.g*0.8, SampleColor.b, 1.0);
    }
}