#define STB_IMAGE_IMPLEMENTATION

#include <bits/stdc++.h>
#include "GLAD/glad.h"
#include "GLFW/glfw3.h"
#include <glm/glm.hpp>
#include <SFML/Audio.hpp>
#include "stb_image.h"
#include "Shader.h"

using namespace std;
using namespace glm;

const float Pi = 3.1415926;

std::string Encrypt(std::string msg, std::string key)
{
    std::string tmp(key);
    while (key.size() < msg.size())
        key += tmp;

    for (std::string::size_type i = 0; i < msg.size(); ++i)
        msg[i] ^= key[i];
    return msg;
}
std::string Decrypt(std::string msg, std::string key)
{
    return Encrypt(msg, key);
}

class Digit {
public:
    vec2 Pos;
    int Number;
    float Height;
    float Opacity;
    vec3 Color;
    string Type;
    float Timer;
    float DeltaTime;

    void Update(){
        DeltaTime = glfwGetTime() - Timer;
        if(Type[2] == '2' || Type[2] == '7' || Type[2] == '8'){
            if(Type == "St2:HighestScore" || Type == "St7:HighestScore" || Type == "St8:HighestScore"){
            }
            else if(Type == "St2:LatestScore" || Type == "St2:Time" || Type == "St7:LatestScore" || Type == "St7:Time" || Type == "St8:LatestScore" || Type == "St8:Time"){
                Opacity = abs(sin(Timer/1.5));
            }
        }
        else if(Type[2] == '9'){
            if(Type == "St9:Tens-digit")Pos.x -= DeltaTime*(-Pos.x + 0.15);
            else if(Type == "St9:Units-digit")Pos.x += DeltaTime*(Pos.x + 0.15);
            Height += DeltaTime*(Height + 0.2);
            Opacity -= DeltaTime*(Opacity);
        }
        Timer = glfwGetTime();
    }
    Digit(float DPosX, float DPosY, int DNumber, float DHeight, float DOpacity, string DType)
    {
        Pos.x = DPosX;
        Pos.y = DPosY;
        Number = DNumber;
        Height = DHeight;
        Opacity = DOpacity;
        Type = DType;
        if(Type[2] == '2' || Type[2] == '7' || Type[2] == '8'){
            if(Type == "St2:HighestScore" || Type == "St7:HighestScore" || Type == "St8:HighestScore"){
                Opacity = 1.0;
                Color = vec3(200.0/255.0, 187.0/255.0, 255.0/255.0);
            }
            else if(Type == "St2:LatestScore" || Type == "St2:Time" || Type == "St7:LatestScore" || Type == "St7:Time" || Type == "St8:LatestScore" || Type == "St8:Time")
                Color = vec3(255.0/255.0, 245.0/255.0, 204.0/255.0);
        }
        else if(Type[2] == '9'){
            Color = vec3(1.0, 1.0, 1.0);
        }
        Timer = glfwGetTime();
    }
};

class CenterBall{
public:
    float Radius;
    float Opacity;

    CenterBall(){
        Radius = 0.2;
        Opacity = 1.0;
    }
};

class BarX {
public:
    vec2 Pos;
    vec2 PosL;
    vec2 PosR;
    float Length;

    void Update(float BrMoveX){
        Pos.x += BrMoveX;
        PosL.x = Pos.x - Length/2.0;
        PosL.y = Pos.y;
        PosR.x = Pos.x + Length/2.0;
        PosR.y = Pos.y;
        if(Pos.x <= -1.0 + Length/2.0 + 0.03)Pos.x = -1.0 + Length/2.0 + 0.03;
        if(Pos.x >= 1.0 - Length/2.0 - 0.03)Pos.x = 1.0 - Length/2.0 - 0.03;
    }
    BarX(vec2 BrPos) {
        Pos = BrPos;
        Length = 0.5;
    }
};

class BarY{
public:
    vec2 Pos;
    vec2 PosT;
    vec2 PosB;
    float Length;

    void Update(float BrMoveY){
        Pos.y += BrMoveY;
        PosT.x = Pos.x;
        PosT.y = Pos.y + Length/2.0;
        PosB.x = Pos.x;
        PosB.y = Pos.y - Length/2.0;
        if(Pos.y >= 1.0 - Length/2.0 - 0.03)Pos.y = 1.0 - Length/2.0 - 0.03;
        if(Pos.y <= -1.0 + Length/2.0 + 0.03)Pos.y = -1.0 + Length/2.0 + 0.03;
    }//更新函式
    BarY(vec2 BrPos){
        Pos = BrPos;
        Length = 0.5;
    }
};

class Ball{
public:
    vector<BarX>* BrX;
    vector<BarY>* BrY;
    vector<CenterBall>* CBl;
    vec2 Pos;
    vec2 Dir;
    bool Score = false;
    float Radius;
    float Speed;
    float Timer;
    float DeltaTime;
    void Update(){
        DeltaTime = glfwGetTime() - Timer;
        Pos += Dir*Speed*DeltaTime*float(50.0);
        for(int i=0; i<1; i++){
            float RadBlToCBl = Radius + (*CBl)[0].Radius;
            float DispBlToCBl = sqrt(pow(Pos.x, 2) + pow(Pos.y, 2));
            float RefAngle;
            if(DispBlToCBl <= RadBlToCBl){
                float Normal = atan2(Pos.y, Pos.x);
                float PosIncAngle = atan2(-Dir.y, -Dir.x);
                RefAngle = Normal*2 - PosIncAngle;
                Pos.x = cos(Normal)*RadBlToCBl;
                Pos.y = sin(Normal)*RadBlToCBl;
                Dir.x = cos(RefAngle);
                Dir.y = sin(RefAngle);
                Score = true;
            }
        }
        for(int i=0; i<BrX->size(); i++){
            bool Bounce = false;
            float RadBlToBr = Radius + 0.03;
            float DispBlXToBrLX = Pos.x - (*BrX)[i].PosL.x;
            float DispBlXToBrRX = Pos.x - (*BrX)[i].PosR.x;
            float DispBlYToBrLY = Pos.y - (*BrX)[i].PosL.y;
            float DispBlYToBrRY = Pos.y - (*BrX)[i].PosR.y;
            float DistBlToBrL = sqrt(pow(DispBlXToBrLX, 2) + pow(DispBlYToBrLY, 2));
            float DistBlToBrR = sqrt(pow(DispBlXToBrRX, 2) + pow(DispBlYToBrRY, 2));
            float RefAngle;

            if(Pos.x >= (*BrX)[i].PosL.x && Pos.x <= (*BrX)[i].PosR.x){
                if(Pos.y <= (*BrX)[i].Pos.y + RadBlToBr && Pos.y >= (*BrX)[i].Pos.y){
                    Bounce = true;
                    RefAngle = atan2(-Dir.y, Dir.x);
                    Pos.y = (*BrX)[i].Pos.y + RadBlToBr;
                }
                if(Pos.y >= (*BrX)[i].Pos.y - RadBlToBr && Pos.y <= (*BrX)[i].Pos.y){
                    Bounce = true;
                    RefAngle = atan2(-Dir.y, Dir.x);
                    Pos.y = (*BrX)[i].Pos.y - RadBlToBr;
                }
            }
            else if(Pos.x < (*BrX)[i].PosL.x){
                if(DistBlToBrL <= RadBlToBr){
                    Bounce = true;
                    float Normal = (atan2(DispBlYToBrLY, DispBlXToBrLX) < 0.0) ? atan2(DispBlYToBrLY, DispBlXToBrLX) + Pi*2 : atan2(DispBlYToBrLY, DispBlXToBrLX);
                    float PosIncAngle = (atan2(Dir.y, Dir.x) < 0.0) ? atan2(Dir.y, Dir.x) + Pi*2 : atan2(Dir.y, Dir.x);
                    float NegIncAngle = (atan2(-Dir.y, -Dir.x) < 0.0) ? atan2(-Dir.y, -Dir.x) + Pi*2 : atan2(-Dir.y, -Dir.x);
                    if (abs(Normal - NegIncAngle) < Pi/2.0)RefAngle = Normal*2 - NegIncAngle;
                    else RefAngle = (Normal + PosIncAngle)/2.0;
                    Pos.x = (*BrX)[i].PosL.x + cos(Normal)*RadBlToBr;
                    Pos.y = (*BrX)[i].PosL.y + sin(Normal)*RadBlToBr;
                }
            }
            else if(Pos.x > (*BrX)[i].PosR.x){
                if(DistBlToBrR <= RadBlToBr){
                    Bounce = true;
                    float Normal = (atan2(DispBlYToBrRY, DispBlXToBrRX) < 0.0) ? atan2(DispBlYToBrRY, DispBlXToBrRX) + Pi*2 : atan2(DispBlYToBrRY, DispBlXToBrRX);
                    float PosIncAngle = (atan2(Dir.y, Dir.x) < 0.0) ? atan2(Dir.y, Dir.x) + Pi*2 : atan2(Dir.y, Dir.x);
                    float NegIncAngle = (atan2(-Dir.y, -Dir.x) < 0.0) ? atan2(-Dir.y, -Dir.x) + Pi*2 : atan2(-Dir.y, -Dir.x);
                    if (abs(Normal - NegIncAngle) < Pi/2.0)RefAngle = Normal*2 - NegIncAngle;
                    else RefAngle = (abs(Normal - PosIncAngle) < Pi) ? (Normal + PosIncAngle)/2.0 : (Normal + PosIncAngle)/2.0 - Pi;
                    Pos.x = (*BrX)[i].PosR.x + cos(Normal)*RadBlToBr;
                    Pos.y = (*BrX)[i].PosR.y + sin(Normal)*RadBlToBr;
                }
            }
            if(Bounce){
                Dir.x = cos(RefAngle);
                Dir.y = sin(RefAngle);
            }
        }
        for(int i=0; i<BrY->size(); i++){
            bool PointBounce = false;
            float RadBlToBr = Radius + 0.03;
            float DispBlXToBrTX = Pos.x - (*BrY)[i].PosT.x;
            float DispBlXToBrBX = Pos.x - (*BrY)[i].PosB.x;
            float DispBlYToBrTY = Pos.y - (*BrY)[i].PosT.y;
            float DispBlYToBrBY = Pos.y - (*BrY)[i].PosB.y;
            float DistBlToBrT = sqrt(pow(DispBlXToBrTX, 2) + pow(DispBlYToBrTY, 2));
            float DistBlToBrB = sqrt(pow(DispBlXToBrBX, 2) + pow(DispBlYToBrBY, 2));
            float RefAngle;

            if(Pos.y >= (*BrY)[i].PosB.y && Pos.y <= (*BrY)[i].PosT.y){
                if(Pos.x <= (*BrY)[i].Pos.x + RadBlToBr && Pos.x >= (*BrY)[i].Pos.x){
                    PointBounce = true;
                    RefAngle = atan2(Dir.y, -Dir.x);
                    Pos.x = (*BrY)[i].Pos.x + RadBlToBr;
                }
                if(Pos.x >= (*BrY)[i].Pos.x - RadBlToBr && Pos.x <= (*BrY)[i].Pos.x){
                    PointBounce = true;
                    RefAngle = atan2(Dir.y, -Dir.x);
                    Pos.x = (*BrY)[i].Pos.x - RadBlToBr;
                }
            }
            else if(Pos.y > (*BrY)[i].PosT.y){
                if(DistBlToBrT <= RadBlToBr) {
                    PointBounce = true;
                    float Normal = (atan2(DispBlYToBrTY, DispBlXToBrTX) < 0.0) ? atan2(DispBlYToBrTY, DispBlXToBrTX) + Pi*2 : atan2(DispBlYToBrTY, DispBlXToBrTX);
                    float PosIncAngle = (atan2(Dir.y, Dir.x) < 0.0) ? atan2(Dir.y, Dir.x) + Pi*2 : atan2(Dir.y, Dir.x);
                    float NegIncAngle = (atan2(-Dir.y, -Dir.x) < 0.0) ? atan2(-Dir.y, -Dir.x) + Pi*2 : atan2(-Dir.y, -Dir.x);
                    if (abs(Normal - NegIncAngle) < Pi/2.0)RefAngle = Normal*2 - NegIncAngle;
                    else RefAngle = (Normal + PosIncAngle)/2.0;
                    Pos.x = (*BrY)[i].PosT.x + cos(Normal)*RadBlToBr;
                    Pos.y = (*BrY)[i].PosT.y + sin(Normal)*RadBlToBr;
                }
            }
            else if(Pos.y < (*BrY)[i].PosB.y){
                if(DistBlToBrB <= RadBlToBr){
                    PointBounce = true;
                    float Normal = (atan2(DispBlYToBrBY, DispBlXToBrBX) < 0.0) ? atan2(DispBlYToBrBY, DispBlXToBrBX) + Pi*2 : atan2(DispBlYToBrBY, DispBlXToBrBX);
                    float PosIncAngle = (atan2(Dir.y, Dir.x) < 0.0) ? atan2(Dir.y, Dir.x) + Pi*2 : atan2(Dir.y, Dir.x);
                    float NegIncAngle = (atan2(-Dir.y, -Dir.x) < 0.0) ? atan2(-Dir.y, -Dir.x) + Pi*2 : atan2(-Dir.y, -Dir.x);
                    if (abs(Normal - NegIncAngle) < Pi/2.0)RefAngle = Normal*2 - NegIncAngle;
                    else RefAngle = (Normal + PosIncAngle)/2.0;
                    Pos.x = (*BrY)[i].PosB.x + cos(Normal)*RadBlToBr;
                    Pos.y = (*BrY)[i].PosB.y + sin(Normal)*RadBlToBr;
                }
            }
            if(PointBounce){
                Dir.x = cos(RefAngle);
                Dir.y = sin(RefAngle);
            }
        }
        Timer = glfwGetTime();
    }
    Ball(vector<BarX>* BlBrX, vector<BarY>* BlBrY, vector<CenterBall>* BlCBl, vec2 BlPos, float BlDir = 0.0){
        BrX = BlBrX;
        BrY = BlBrY;
        CBl = BlCBl;
        Pos = BlPos;
        Dir.x = cos(BlDir);
        Dir.y = sin(BlDir);
        Radius = 0.04;
        Speed = 0.0;
    }
};

class Particle{
public:
    vec2 Pos;
    float Radius;
    float Opacity;
    string Type;
    float Timer;
    float DeltaTime;

    void Update(){
        DeltaTime = glfwGetTime() - Timer;
        if(Type == "Wave"){
            Radius += DeltaTime*(3.0 - Radius*2);
            Opacity -= DeltaTime*(Opacity + 0.2);
        }
        else if(Type == "Ripple"){
            Radius -= DeltaTime*(Radius + 0.2);
            Opacity -= DeltaTime*(Opacity + 0.4);
        }
        Timer = glfwGetTime();
    }
    Particle(vec2 PPos, string PType){
        Pos = PPos;
        Type = PType;
        if(Type == "Wave"){
            Radius = 0.2;
            Opacity = 0.6;
        }
        else if(Type == "Ripple"){
            Radius = 0.04;
            Opacity = 0.6;
        }
        Timer = glfwGetTime();
    }
};

class Game{
public:
    int Section = 0;//0:Center; 1:Left; 2:Right; 3:Top; 4:Bottom; 5:Upper Left; 6:Lower Left; 7:Upper Right; 8:Lower Right; 9:Playing; 10:CenterToPlaying; 11:PlayingToCenter 12:Termination
    int Reset = 0;

    //Initial
    int WindowWidth;
    int WindowHeight;
    fstream File;
    string FileName;
    string FilePlaintext;
    int KernelEffect;
    int ColorEffect;
    int HardHighestScore;
    int HardLatestScore;
    int HardLatestTime;
    int EasyHighestScore;
    int EasyLatestScore;
    int EasyLatestTime;
    int MediumHighestScore;
    int MediumLatestScore;
    int MediumLatestTime;
    int TotalScore;
    int PeriodScore;
    vec2 MousePos;
    vec2 MouseDeltaPos;
    float Timer;
    float DeltaTime;

    //Section0
    bool St023478ToSt9 = false;
    string St0234789Difficulty;
    vec2 St012345678Disp;
    float St012345678MapOpacity;
    float St0123456789TextureOpacity;
    float St0123456789TextureRadius;
    float St0349CBlRadius;
    float St0349CBlOpacity;
    float St0349BlOpacity;
    float St0349BlVertices[148]{0.0, -0.7};
    float St0349BrOpacity;
    float St0349BrDisp;
    float St0349BrXVerticesC[12]{
        -1.0, 0.03, -1.0, -0.03, 1.0, 0.03,
        1.0, 0.03, -1.0, -0.03, 1.0, -0.03
    };
    float St0349BrXVerticesL[76]{-1.0, 0.0};
    float St0349BrXVerticesR[76]{1.0, 0.0};
    float St0349BrYVerticesC[12]{
        -0.03, 1.0, -0.03, -1.0, 0.03, 1.0,
        0.03, 1.0, -0.03, -1.0, 0.03, -1.0
    };
    float St0349BrYVerticesT[76]{0.0, 1.0};
    float St0349BrYVerticesB[76]{0.0, -1.0};
    float St034SpaceVertices[522]{
        //Bottom
            -0.2, -0.95, 0.2, -0.95, -0.2, -0.97,
            0.2, -0.95, -0.2, -0.97, 0.2, -0.97,
            -0.2, -0.95, -0.2, -0.955, -0.208, -0.955,
            -0.208, -0.955, -0.2, -0.955, -0.208, -0.965,
            -0.2, -0.955, -0.208, -0.965, -0.2, -0.965,
            -0.208, -0.965, -0.2, -0.965, -0.2, -0.97,
            0.2, -0.95, 0.2, -0.955, 0.208, -0.955,
            0.2, -0.955, 0.208, -0.955, 0.2, -0.965,
            0.208, -0.955, 0.2, -0.965, 0.208, -0.965,
            0.2, -0.965, 0.208, -0.965, 0.2, -0.97,
        //Lower Left
            -0.97, -0.9, -0.95, -0.9, -0.97, -0.97,
            -0.95, -0.9, -0.97, -0.97, -0.95, -0.97,
            -0.97, -0.95, -0.9, -0.95, -0.97, -0.97,
            -0.9, -0.95, -0.97, -0.97, -0.9, -0.97,
            -0.97, -0.9, -0.965, -0.9, -0.965, -0.892,
            -0.965, -0.892, -0.955, -0.892, -0.965, -0.9,
            -0.955, -0.892, -0.965, -0.9, -0.955, -0.9,
            -0.955, -0.892, -0.955, -0.9, -0.95, -0.9,
            -0.9, -0.95, -0.9, -0.955, -0.892, -0.955,
            -0.9, -0.955, -0.892, -0.955, -0.9, -0.95,
            -0.892, -0.955, -0.9, -0.95, -0.892, -0.965,
            -0.9, -0.95, -0.892, -0.965, -0.9, -0.97,
        //Lower Right
            0.97, -0.9, 0.95, -0.9, 0.97, -0.97,
            0.95, -0.9, 0.97, -0.97, 0.95, -0.97,
            0.97, -0.95, 0.9, -0.95, 0.97, -0.97,
            0.9, -0.95, 0.97, -0.97, 0.9, -0.97,
            0.97, -0.9, 0.965, -0.9, 0.965, -0.892,
            0.965, -0.892, 0.955, -0.892, 0.965, -0.9,
            0.955, -0.892, 0.965, -0.9, 0.955, -0.9,
            0.955, -0.892, 0.955, -0.9, 0.95, -0.9,
            0.9, -0.95, 0.9, -0.955, 0.892, -0.955,
            0.9, -0.955, 0.892, -0.955, 0.9, -0.95,
            0.892, -0.955, 0.9, -0.95, 0.892, -0.965,
            0.9, -0.95, 0.892, -0.965, 0.9, -0.97,
        //Upper Left
            -0.97, 0.9, -0.95, 0.9, -0.97, 0.97,
            -0.95, 0.9, -0.97, 0.97, -0.95, 0.97,
            -0.97, 0.95, -0.9, 0.95, -0.97, 0.97,
            -0.9, 0.95, -0.97, 0.97, -0.9, 0.97,
            -0.97, 0.9, -0.965, 0.9, -0.965, 0.892,
            -0.965, 0.892, -0.955, 0.892, -0.965, 0.9,
            -0.955, 0.892, -0.965, 0.9, -0.955, 0.9,
            -0.955, 0.892, -0.955, 0.9, -0.95, 0.9,
            -0.9, 0.95, -0.9, 0.955, -0.892, 0.955,
            -0.9, 0.955, -0.892, 0.955, -0.9, 0.95,
            -0.892, 0.955, -0.9, 0.95, -0.892, 0.965,
            -0.9, 0.95, -0.892, 0.965, -0.9, 0.97,
        //Upper Right
            0.97, 0.9, 0.95, 0.9, 0.97, 0.97,
            0.95, 0.9, 0.97, 0.97, 0.95, 0.97,
            0.97, 0.95, 0.9, 0.95, 0.97, 0.97,
            0.9, 0.95, 0.97, 0.97, 0.9, 0.97,
            0.97, 0.9, 0.965, 0.9, 0.965, 0.892,
            0.965, 0.892, 0.955, 0.892, 0.965, 0.9,
            0.955, 0.892, 0.965, 0.9, 0.955, 0.9,
            0.955, 0.892, 0.955, 0.9, 0.95, 0.9,
            0.9, 0.95, 0.9, 0.955, 0.892, 0.955,
            0.9, 0.955, 0.892, 0.955, 0.9, 0.95,
            0.892, 0.955, 0.9, 0.95, 0.892, 0.965,
            0.9, 0.95, 0.892, 0.965, 0.9, 0.97
    };
    float St012345678TextureVertices[24]{
            -1.0, 1.0, 0.0, 1.0,
            -1.0, -1.0, 0.0, 0.0,
            1.0, 1.0, 1.0, 1.0,
            1.0, 1.0, 1.0, 1.0,
            -1.0, -1.0, 0.0, 0.0,
            1.0, -1.0, 1.0, 0.0
    };

    //Section1
    float St1MouseClickTimer;
    float St1LeftArrow1Timer;
    float St1LeftArrow2Timer;
    float St1RightArrow1Timer;
    float St1RightArrow2Timer;
    float St1LeftArrow1Opacity;
    float St1LeftArrow2Opacity;
    float St1RightArrow1Opacity;
    float St1RightArrow2Opacity;

    //Section2
    float St278Opacity = 0.8;
    vector<Digit> St278Dg;

    //Section9
    bool St9FirstLoadMouseMove;
    bool St9ToSt2;
    bool St9ToSt7;
    bool St9ToSt8;
    vec3 St9BackgroundColor;
    float St0349BrLength;
    float St9BrXDisp;
    float St9BrYDisp;
    vector<Digit> St9Dg;
    float St9PtTimer;
    vector<Particle> St9Pt;
    vector<CenterBall> St9CBl;
    vector<BarX> St9BrX;
    vector<BarY> St9BrY;
    int St9BlInitialDir;
    float St9BlSpeed;
    vector<Ball> St9Bl;
    float St9BackgroundVertices[12]{
            -1.0, 1.0, -1.0, -1.0, 1.0, 1.0,
            1.0, 1.0, -1.0, -1.0, 1.0, -1.0
    };

    void Update(GLFWwindow* GWindow){
        DeltaTime = glfwGetTime() - Timer;
        switch(Reset){
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                glfwSetInputMode(GWindow, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
                St012345678MapOpacity = 1.0;
                St023478ToSt9 = false;
                St0123456789TextureOpacity = 0.1;
                St0123456789TextureRadius = 1.0;
                St1LeftArrow1Opacity = 0.2;
                St1LeftArrow2Opacity = 0.2;
                St1RightArrow1Opacity = 0.2;
                St1RightArrow2Opacity = 0.2;
                St0349CBlRadius = 1.5;
                St0349CBlOpacity = 1.0;
                St0349BlOpacity = 0.0;
                St0349BrDisp = 2.0;
                St0349BrOpacity = 0.0;
                St0349BrLength = 0.5;
                if(St278Dg[0].Number != HardHighestScore/10)St278Dg[0].Number = HardHighestScore/10;
                if(St278Dg[1].Number != HardHighestScore%10)St278Dg[1].Number = HardHighestScore%10;
                if(St278Dg[2].Number != HardLatestScore/10)St278Dg[2].Number = HardLatestScore/10;
                if(St278Dg[3].Number != HardLatestScore%10)St278Dg[3].Number = HardLatestScore%10;
                if(St278Dg[4].Number != (HardLatestTime/60)/10)St278Dg[4].Number = (HardLatestTime/60)/10;
                if(St278Dg[5].Number != HardLatestTime/60)St278Dg[5].Number = HardLatestTime/60;
                if(St278Dg[6].Number != (HardLatestTime%60)/10)St278Dg[6].Number = (HardLatestTime%60)/10;
                if(St278Dg[7].Number != (HardLatestTime%60)%10)St278Dg[7].Number = (HardLatestTime%60)%10;
                if(St278Dg[8].Number != EasyHighestScore/10)St278Dg[8].Number = EasyHighestScore/10;
                if(St278Dg[9].Number != EasyHighestScore%10)St278Dg[9].Number = EasyHighestScore%10;
                if(St278Dg[10].Number != EasyLatestScore/10)St278Dg[10].Number = EasyLatestScore/10;
                if(St278Dg[11].Number != EasyLatestScore%10)St278Dg[11].Number = EasyLatestScore%10;
                if(St278Dg[12].Number != (EasyLatestTime/60)/10)St278Dg[12].Number = (EasyLatestTime/60)/10;
                if(St278Dg[13].Number != EasyLatestTime/60)St278Dg[13].Number = EasyLatestTime/60;
                if(St278Dg[14].Number != (EasyLatestTime%60)/10)St278Dg[14].Number = (EasyLatestTime%60)/10;
                if(St278Dg[15].Number != (EasyLatestTime%60)%10)St278Dg[15].Number = (EasyLatestTime%60)%10;
                if(St278Dg[16].Number != MediumHighestScore/10)St278Dg[16].Number = MediumHighestScore/10;
                if(St278Dg[17].Number != MediumHighestScore%10)St278Dg[17].Number = MediumHighestScore%10;
                if(St278Dg[18].Number != MediumLatestScore/10)St278Dg[18].Number = MediumLatestScore/10;
                if(St278Dg[19].Number != MediumLatestScore%10)St278Dg[19].Number = MediumLatestScore%10;
                if(St278Dg[20].Number != (MediumLatestTime/60)/10)St278Dg[20].Number = (MediumLatestTime/60)/10;
                if(St278Dg[21].Number != MediumLatestTime/60)St278Dg[21].Number = MediumLatestTime/60;
                if(St278Dg[22].Number != (MediumLatestTime%60)/10)St278Dg[22].Number = (MediumLatestTime%60)/10;
                if(St278Dg[23].Number != (MediumLatestTime%60)%10)St278Dg[23].Number = (MediumLatestTime%60)%10;
                if(Reset == 2 && St9ToSt2){
                    St012345678Disp.x = -2.0;
                    Reset = 11;
                    break;
                }
                if(Reset == 7 && St9ToSt7){
                    St012345678Disp.x = -2.0;
                    St012345678Disp.y = -2.0;
                    Reset = 11;
                    break;
                }
                if(Reset == 8 && St9ToSt8){
                    St012345678Disp.x = -2.0;
                    St012345678Disp.y = 2.0;
                    Reset = 11;
                    break;
                }
                Reset = 12;
                break;
            case 9:
                glfwSetInputMode(GWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                St9BackgroundColor.r = 255;
                St9BackgroundColor.g = 255;
                St9BackgroundColor.b = 255;
                St9FirstLoadMouseMove = true;
                St9ToSt2 = false;
                St9ToSt7 = false;
                St9ToSt8 = false;
                TotalScore = 0;
                PeriodScore = 0;
                St012345678MapOpacity = 0.0;
                St0123456789TextureOpacity = 1.0;
                St0123456789TextureRadius = 2.0;
                St0349CBlRadius = 0.2;
                St0349CBlOpacity = 0.6;
                St0349BlOpacity = 1.0;
                St0349BrDisp = 0.8;
                St0349BrOpacity = 0.0;
                St9PtTimer = glfwGetTime();
                St0349BrLength = 0.5;
                St9BrXDisp = 0.0;
                St9BrYDisp = 0.0;
                St9BlSpeed = 0.0;
                St9BlInitialDir = rand()%31+75;
                St9Dg.clear();
                St9BrX.clear();
                St9BrY.clear();
                St9Pt.clear();
                St9Bl.clear();
                St9CBl.clear();
                St9BrX.push_back(BarX(vec2(0.0, -0.8)));
                St9BrX.push_back(BarX(vec2(0.0, 0.8)));
                St9BrX[0].Update(0.0);
                St9BrX[1].Update(0.0);
                St9BrY.push_back(BarY(vec2(-0.8, 0.0)));
                St9BrY.push_back(BarY(vec2(0.8, 0.0)));
                St9BrY[0].Update(0.0);
                St9BrY[1].Update(0.0);
                St9Bl.push_back(Ball(&St9BrX, &St9BrY, &St9CBl, vec2(0.0, -0.7), radians(float(St9BlInitialDir))));
                St9CBl.push_back(CenterBall());
                Reset = 10;
                break;
        }

        switch(Section){
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
                if(glfwGetMouseButton(GWindow, GLFW_MOUSE_BUTTON_RIGHT) == GLFW_PRESS == GLFW_PRESS && (St012345678Disp.x == 0 || St012345678Disp.x == -2.0)&& (St012345678Disp.y == 0 || St012345678Disp.y == -2.0 || St012345678Disp.y == 2.0)){
                    St023478ToSt9 = true;
                    if(St012345678Disp.y == 0.0)St0234789Difficulty = "Hard";
                    else if(St012345678Disp.y == -2.0)St0234789Difficulty = "Easy";
                    else St0234789Difficulty = "Medium";
                }
                if(St023478ToSt9){
                    glfwSetInputMode(GWindow, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
                    St012345678MapOpacity += DeltaTime*(-St012345678MapOpacity)*3.0;
                    St0123456789TextureRadius += DeltaTime*(2.05 - St0123456789TextureRadius)*3.0;
                    St0123456789TextureOpacity += DeltaTime*(1.01 - St0123456789TextureOpacity)*3.0;
                    St0349CBlRadius -= DeltaTime*(St0349CBlRadius - 0.19)*3.0;
                    St0349CBlOpacity -= DeltaTime*(St0349CBlOpacity - 0.59)*2.0;
                    St0349BlOpacity += DeltaTime*(1.01 - St0349BlOpacity)*2.5;
                    St0349BrDisp -= DeltaTime*(St0349BrDisp - 0.8)*5.0;
                    St0349BrOpacity += DeltaTime*(1.01 - St0349BrOpacity)*1.5;
                    St278Opacity -= DeltaTime*(St278Opacity + 0.2);

                    if(Reset == 10){
                        Section = 9;
                        St023478ToSt9 = false;
                        break;
                    }
                    if(St0349CBlRadius <= 0.2){
                        St0349CBlRadius = 0.2;
                        St0349CBlOpacity = 0.6;
                        St0349BrDisp = 0.8;
                        St0349BrOpacity = 1.0;
                        Reset = 9;
                        break;
                    }
                }
                else{
                    for(int i=0; i<St278Dg.size(); i++)St278Dg[i].Update();
                    if(glfwGetMouseButton(GWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS){
                        St012345678Disp.x += MouseDeltaPos.x*0.006;
                        St012345678Disp.y += MouseDeltaPos.y*(-0.006);
                        if(Section == 1)St1MouseClickTimer = Timer;
                    }
                    else if(glfwGetMouseButton(GWindow, GLFW_MOUSE_BUTTON_LEFT) == GLFW_RELEASE){
                        if(St012345678Disp.x > 1.0 && abs(St012345678Disp.y) <= 1.0){
                            Section = 1;
                            Reset = 1;
                        }
                        else if(St012345678Disp.x < -1.0 && abs(St012345678Disp.y) <= 1.0){
                            Section = 2;
                            Reset = 2;
                        }
                        else if(abs(St012345678Disp.x) <= 1.0 && St012345678Disp.y < -1.0){
                            Section = 3;
                            Reset = 3;
                        }
                        else if(abs(St012345678Disp.x) <= 1.0 && St012345678Disp.y > 1.0){
                            Section = 4;
                            Reset = 4;
                        }
                        else if(St012345678Disp.x > 1.0 && St012345678Disp.y < -1.0){
                            Section = 5;
                            Reset = 5;
                        }
                        else if(St012345678Disp.x > 1.0 && St012345678Disp.y > 1.0){
                            Section = 6;
                            Reset = 6;
                        }
                        else if(St012345678Disp.x < -1.0 && St012345678Disp.y < -1.0){
                            Section = 7;
                            Reset = 7;
                        }
                        else if(St012345678Disp.x < -1.0 && St012345678Disp.y > 1.0){
                            Section = 8;
                            Reset = 8;
                        }
                        else{
                            Section = 0;
                            Reset = 0;
                        }

                        if(Section == 1){
                            St012345678Disp.x += DeltaTime*(2.0 - St012345678Disp.x)*5.0;
                            St012345678Disp.y += DeltaTime*(-St012345678Disp.y)*4.0;
                            if(MousePos.x/WindowWidth >= St012345678Disp.x - 2.0 + 0.5 && MousePos.x/WindowWidth <= St012345678Disp.x - 2.0 + 0.6 && MousePos.y/WindowHeight >= -St012345678Disp.y + 0.35 && MousePos.y/WindowHeight <= -St012345678Disp.y + 0.45){
                                St1LeftArrow1Opacity = 0.5;
                                if(Timer - St1MouseClickTimer <= 0.1 && Timer - St1LeftArrow1Timer >= 0.1){
                                    if(KernelEffect == 0)KernelEffect = 8;
                                    else KernelEffect--;
                                    St1LeftArrow1Timer = Timer;
                                }
                            }
                            else St1LeftArrow1Opacity = 0.2;
                            if(MousePos.x/WindowWidth >= St012345678Disp.x - 2.0 + 0.5 && MousePos.x/WindowWidth <= St012345678Disp.x - 2.0 + 0.6 && MousePos.y/WindowHeight >= -St012345678Disp.y + 0.45 && MousePos.y/WindowHeight <= -St012345678Disp.y + 0.55){
                                St1LeftArrow2Opacity = 0.5;
                                if(Timer - St1MouseClickTimer <= 0.1 && Timer - St1LeftArrow2Timer >= 0.1){
                                    if(ColorEffect == 0)ColorEffect = 8;
                                    else ColorEffect--;
                                    St1LeftArrow2Timer = Timer;
                                }
                            }
                            else St1LeftArrow2Opacity = 0.2;
                            if(MousePos.x/WindowWidth >= St012345678Disp.x - 2.0 + 0.8 && MousePos.x/WindowWidth <= St012345678Disp.x - 2.0 + 0.9 && MousePos.y/WindowHeight >= -St012345678Disp.y + 0.35 && MousePos.y/WindowHeight <= -St012345678Disp.y + 0.45){
                                St1RightArrow1Opacity = 0.5;
                                if(Timer - St1MouseClickTimer <= 0.1 && Timer - St1RightArrow1Timer >= 0.1){
                                    if(KernelEffect == 8)KernelEffect = 0;
                                    else KernelEffect++;
                                    St1RightArrow1Timer = Timer;
                                }
                            }
                            else St1RightArrow1Opacity = 0.2;
                            if(MousePos.x/WindowWidth >= St012345678Disp.x - 2.0 + 0.8 && MousePos.x/WindowWidth <= St012345678Disp.x - 2.0 + 0.9 && MousePos.y/WindowHeight >= -St012345678Disp.y + 0.45 && MousePos.y/WindowHeight <= -St012345678Disp.y + 0.55){
                                St1RightArrow2Opacity = 0.5;
                                if(Timer - St1MouseClickTimer <= 0.1 && Timer - St1RightArrow2Timer >= 0.1){
                                    if(ColorEffect == 8)ColorEffect = 0;
                                    else ColorEffect++;
                                    St1RightArrow2Timer = Timer;
                                }
                            }
                            else St1RightArrow2Opacity = 0.2;
                        }
                        else if(Section == 2){
                            if(St278Opacity < 0.6)St278Opacity += DeltaTime*(St278Opacity + 0.5);
                            if(abs(St012345678Disp.x + 2.0) > 0.001)
                                St012345678Disp.x += DeltaTime*(-2.0 - St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y) > 0.001)
                                St012345678Disp.y += DeltaTime*(-St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x + 2.0) <= 0.001 && abs(St012345678Disp.y) <= 0.001){
                                St012345678Disp.x = -2.0;
                                St012345678Disp.y = 0.0;
                            }
                        }
                        else if(Section == 3){
                            if(abs(St012345678Disp.x) > 0.001)
                                St012345678Disp.x += DeltaTime*(-St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y + 2.0) > 0.001)
                                St012345678Disp.y += DeltaTime*(-2.0 - St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x) <= 0.001 && abs(St012345678Disp.y + 2.0) <= 0.001){
                                St012345678Disp.x = 0.0;
                                St012345678Disp.y = -2.0;
                            }
                        }
                        else if(Section == 4){
                            if(abs(St012345678Disp.x) > 0.001)
                                St012345678Disp.x += DeltaTime*(-St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y - 2.0) > 0.001)
                                St012345678Disp.y += DeltaTime*(2.0 - St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x) <= 0.001 && abs(St012345678Disp.y - 2.0) <= 0.001){
                                St012345678Disp.x = 0.0;
                                St012345678Disp.y = 2.0;
                            }
                        }
                        else if(Section == 5){
                            St012345678Disp.x += DeltaTime*(2.0 - St012345678Disp.x)*5.0;
                            St012345678Disp.y += DeltaTime*(-2.0 - St012345678Disp.y)*5.0;
                        }
                        else if(Section == 6){
                            St012345678Disp.x += DeltaTime*(2.0 - St012345678Disp.x)*5.0;
                            St012345678Disp.y += DeltaTime*(2.0 - St012345678Disp.y)*5.0;
                        }
                        else if(Section == 7){
                            if(St278Opacity < 0.6)St278Opacity += DeltaTime*(St278Opacity + 0.5);
                            if(abs(St012345678Disp.x + 2.0) > 0.001)
                                St012345678Disp.x += DeltaTime*(-2.0 - St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y + 2.0) > 0.001)
                                St012345678Disp.y += DeltaTime*(-2.0 - St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x + 2.0) <= 0.001 && abs(St012345678Disp.y + 2.0) <= 0.001){
                                St012345678Disp.x = -2.0;
                                St012345678Disp.y = -2.0;
                            }
                        }
                        else if(Section == 8){
                            if(St278Opacity < 0.6)St278Opacity += DeltaTime*(St278Opacity + 0.5);
                            if(abs(St012345678Disp.x + 2.0) > 0.001)
                                St012345678Disp.x += DeltaTime*(-2.0 - St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y - 2.0) > 0.001)
                                St012345678Disp.y += DeltaTime*(2.0 - St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x + 2.0) <= 0.001 && abs(St012345678Disp.y - 2.0) <= 0.001){
                                St012345678Disp.x = -2.0;
                                St012345678Disp.y = 2.0;
                            }
                        }
                        else{
                            if(abs(St012345678Disp.x) > 0.001)
                                St012345678Disp.x += DeltaTime*(-St012345678Disp.x)*5.0;
                            if(abs(St012345678Disp.y) > 0.001)
                                St012345678Disp.y += DeltaTime*(-St012345678Disp.y)*5.0;
                            if(abs(St012345678Disp.x) <= 0.001 && abs(St012345678Disp.y) <= 0.001)
                                St012345678Disp.x = St012345678Disp.y = 0.0;
                        }
                    }
                }
                break;
            case 9:
                if(St0234789Difficulty == "Hard"){
                    St9BrXDisp += (MouseDeltaPos.x*0.005 + (-St9BrXDisp*5.0))*DeltaTime;
                    St9BrYDisp += (MouseDeltaPos.y*0.005 + (-St9BrYDisp*5.0))*DeltaTime;
                    for(int i=0; i<St9BrX.size(); i++)
                        St9BrX[i].Update(St9BrXDisp);
                    for(int i=0; i<St9BrY.size(); i++)
                        St9BrY[i].Update(-St9BrYDisp);
                }
                else if(St0234789Difficulty == "Easy"){
                    St9BrXDisp += (MouseDeltaPos.x*0.005 + (-St9BrXDisp*5.0))*DeltaTime;
                    St9BrX[0].Update(St9BrXDisp);
                    for(int i=1; i<St9BrX.size(); i++)
                        St9BrX[i].Update((St9Bl[0].Pos.x - St9BrX[i].Pos.x)*DeltaTime*16.0);
                    for(int i=0; i<St9BrY.size(); i++)
                        St9BrY[i].Update((St9Bl[0].Pos.y - St9BrY[i].Pos.y)*DeltaTime*16.0);
                }
                else{
                    St9BrXDisp += (MouseDeltaPos.x*0.005 + (-St9BrXDisp*5.0))*DeltaTime;
                    St9BrX[0].Update(St9BrXDisp);
                    St9BrX[1].Update(St9BrXDisp);
                    for(int i=0; i<St9BrY.size(); i++)
                        St9BrY[i].Update((St9Bl[0].Pos.y - St9BrY[i].Pos.y)*DeltaTime*16.0);
                }

                if(St9ToSt2 || St9ToSt7 || St9ToSt8){
                    St012345678MapOpacity += DeltaTime*(St012345678MapOpacity)*2.0;
                    St0123456789TextureRadius += DeltaTime*(-St0123456789TextureRadius + 1.0)*4.0;
                    St0123456789TextureOpacity += DeltaTime*(-St0123456789TextureOpacity + 0.099)*6.0;
                    St0349CBlRadius += DeltaTime*(1.51 - St0349CBlRadius)*3.0;
                    St0349CBlOpacity += DeltaTime*(-St0349CBlOpacity)*1.4;
                    St0349BrDisp += DeltaTime*(1.04 - St0349BrDisp)*5.0;
                    St0349BrOpacity += DeltaTime*(-St0349BrOpacity)*1.5;

                    if(Reset == 11){
                        if(St0234789Difficulty == "Hard"){
                            Section = 2;
                            St9ToSt2 = false;
                        }
                        else if(St0234789Difficulty == "Easy"){
                            Section = 7;
                            St9ToSt7 = false;
                        }
                        else{
                            Section = 8;
                            St9ToSt8 = false;
                        }
                        break;
                    }
                    if(St0349CBlRadius >= 1.5){
                        FilePlaintext = "";
                        stringstream SStream;
                        SStream << rand()%9000+1000;
                        string Key = SStream.str();
                        SStream.str("");
                        SStream << HardHighestScore;
                        if(HardHighestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << HardLatestScore;
                        if(HardLatestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << HardLatestTime;
                        if(HardLatestTime/600 == 0)FilePlaintext += '0';
                        if(HardLatestTime/60 == 0)FilePlaintext += '0';
                        if(HardLatestTime/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << EasyHighestScore;
                        if(EasyHighestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << EasyLatestScore;
                        if(EasyLatestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << EasyLatestTime;
                        if(EasyLatestTime/600 == 0)FilePlaintext += '0';
                        if(EasyLatestTime/60 == 0)FilePlaintext += '0';
                        if(EasyLatestTime/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << MediumHighestScore;
                        if(MediumHighestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << MediumLatestScore;
                        if(MediumLatestScore/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        SStream.str("");
                        SStream << MediumLatestTime;
                        if(MediumLatestTime/600 == 0)FilePlaintext += '0';
                        if(MediumLatestTime/60 == 0)FilePlaintext += '0';
                        if(MediumLatestTime/10 == 0)FilePlaintext += '0';
                        FilePlaintext += SStream.str();
                        File.open(FileName, ios::out);
                        File << Key + Encrypt(FilePlaintext, Key);
                        File.close();
                        St278Opacity = 0.0;
                        St9BrX.clear();
                        St9BrY.clear();
                        St9Bl.clear();
                        St9CBl.clear();
                        if(St0234789Difficulty == "Hard")Reset = 2;
                        else if(St0234789Difficulty == "Easy")Reset = 7;
                        else Reset = 8;
                        break;
                    }
                }
                else{
                    if(St9FirstLoadMouseMove && (MouseDeltaPos.x != 0 || MouseDeltaPos.y != 0)){
                        if(St0234789Difficulty == "Hard")HardLatestTime = Timer;
                        else if(St0234789Difficulty == "Easy")EasyLatestTime = Timer;
                        else MediumLatestTime = Timer;
                        St9BlSpeed = 0.02;
                        St9FirstLoadMouseMove = false;
                    }
                    //Dg
                    for(int i=0; i<St9Dg.size(); i++){
                        St9Dg[i].Update();
                        if(St9Dg[i].Opacity <= 0.0){
                            St9Dg.erase(St9Dg.begin() + i);
                            i--;
                            continue;
                        }
                    }
                    //Pt
                    if(Timer - St9PtTimer >= 0.075){
                        St9Pt.push_back(Particle(St9Bl[0].Pos, "Ripple"));
                        St9PtTimer = Timer;
                    }
                    for(int i=0; i<St9Pt.size(); i++){
                        St9Pt[i].Update();
                        if(St9Pt[i].Opacity <= 0.0){
                            St9Pt.erase(St9Pt.begin() + i);
                            i--;
                            continue;
                        }
                    }
                    //CBl
                    if(St9CBl[0].Radius > St0349CBlRadius)St9CBl[0].Radius -= DeltaTime*0.01;
                    for(int i=0; i<St9CBl.size(); i++){
                        if(St9CBl[i].Opacity <= 0.0){
                            St9CBl.erase(St9CBl.begin() + i);
                            i--;
                            continue;
                        }
                    }
                    //BrX
                    for(int i=0; i<St9BrX.size(); i++)
                        if(St9BrX[i].Length > St0349BrLength)St9BrX[i].Length -=0.0001;
                    //BrY
                    for(int i=0; i<St9BrY.size(); i++)
                        if(St9BrY[i].Length > St0349BrLength)St9BrY[i].Length -=0.0001;
                    //Bl
                    for(int i=0; i<St9Bl.size(); i++){
                        St9Bl[i].Update();
                        St9Bl[i].Speed = St9BlSpeed;
                        if(St9Bl[i].Pos.x >= 1.05 || St9Bl[i].Pos.x <= -1.05 || St9Bl[i].Pos.y >= 1.05 || St9Bl[i].Pos.y <= -1.05){
                            St9Bl.erase(St9Bl.begin() + i);
                            i--;
                            continue;
                        }
                        if(St9Bl[i].Score){
                            TotalScore++;
                            PeriodScore++;
                            St9Dg.push_back(Digit(-0.01, 0.0, TotalScore/10, 0.0001, 0.2, "St9:Tens-digit"));
                            St9Dg.push_back(Digit(0.01, 0.0, TotalScore%10, 0.0001, 0.2, "St9:Units-digit"));
                            St9Pt.push_back(Particle(vec2(0.0, 0.0), "Wave"));
                            //if(PeriodScore == 1)GSoundEngine->play2D("Guitar1.mp3", false);
                            //else if(PeriodScore == 2)GSoundEngine->play2D("Guitar2.mp3", false);
                            //else if(PeriodScore == 3)GSoundEngine->play2D("Guitar3.mp3", false);
                            //else if(PeriodScore == 4)GSoundEngine->play2D("Guitar4.mp3", false);
                            //else if(PeriodScore == 5)GSoundEngine->play2D("Guitar5.mp3", false);
                            St9Bl[i].Score = false;
                        }
                    }
                    //Game
                    if(PeriodScore%5 == 0 && PeriodScore != 0){
                        St9BackgroundColor.r = rand()%101 + 155;
                        St9BackgroundColor.g = rand()%101 + 155;
                        St9BackgroundColor.b = rand()%101 + 155;
                        St0349CBlRadius -= 0.01;
                        St0349BrLength -= 0.01;
                        St9BlSpeed += 0.002;
                        PeriodScore = 0;
                    }
                    if(St9Bl.size() == 0 || TotalScore == 99){
                        if(St0234789Difficulty == "Hard"){
                            if(TotalScore > HardHighestScore)HardHighestScore = TotalScore;
                            HardLatestScore = TotalScore;
                            HardLatestTime = Timer - HardLatestTime;
                        }
                        else if(St0234789Difficulty == "Easy"){
                            if(TotalScore > EasyHighestScore)EasyHighestScore = TotalScore;
                            EasyLatestScore = TotalScore;
                            EasyLatestTime = Timer - EasyLatestTime;
                        }
                        else{
                            if(TotalScore > MediumHighestScore)MediumHighestScore = TotalScore;
                            MediumLatestScore = TotalScore;
                            MediumLatestTime = Timer - MediumLatestTime;
                        }
                        if(St0234789Difficulty == "Hard")St9ToSt2 = true;
                        else if(St0234789Difficulty == "Easy")St9ToSt7 = true;
                        else St9ToSt8 = true;
                    }
                }
                break;
        }
        Timer = glfwGetTime();
    }
    Game(string GFileName = ".txt"){//.txt:KKKKHSLSLTLTHSLSLTLTHSLSLTLT; K:Key, HS:HighestScore, LS:LatestScore, LT:LatestTime; Hard->Easy->Medium
        FileName = GFileName;
        stringstream FileSStream;
        string FileString;
        File.exceptions(ifstream::failbit | ifstream::badbit);
        try{
            File.open(FileName, ios::in);
            FileSStream << File.rdbuf();
            File.close();
            FileString = FileSStream.str();

            string Key = "", Cipher = "", Plaintext = "";
            for(int i=0; i<4; i++)Key += FileString[i];
            for(int i=4; i<28; i++)Cipher += FileString[i];
            Plaintext = Decrypt(Cipher, Key);

            bool FileError = false;
            if(Plaintext.length() != 24)FileError = true;
            for(int i=0; i<24; i++){
                if(!isdigit(Plaintext[i])){
                    FileError = true;
                    break;
                }
            }
            if(FileError)Plaintext = "000000000000000000000000";
            FilePlaintext = Plaintext;

            string HardHS = "", HardLS = "", HardLTM = "", HardLTS = "", EasyHS = "", EasyLS = "", EasyLTM = "", EasyLTS = "", MediumHS = "", MediumLS = "", MediumLTM = "", MediumLTS = "";
            for(int i=0; i<2; i++)HardHS += Plaintext[i];
            for(int i=2; i<4; i++)HardLS += Plaintext[i];
            for(int i=4; i<6; i++)HardLTM += Plaintext[i];
            for(int i=6; i<8; i++)HardLTS += Plaintext[i];
            for(int i=8; i<10; i++)EasyHS += Plaintext[i];
            for(int i=10; i<12; i++)EasyLS += Plaintext[i];
            for(int i=12; i<14; i++)EasyLTM += Plaintext[i];
            for(int i=14; i<16; i++)EasyLTS += Plaintext[i];
            for(int i=16; i<18; i++)MediumHS += Plaintext[i];
            for(int i=18; i<20; i++)MediumLS += Plaintext[i];
            for(int i=20; i<22; i++)MediumLTM += Plaintext[i];
            for(int i=22; i<24; i++)MediumLTS += Plaintext[i];
            HardHighestScore = stoi(HardHS);
            HardLatestScore = stoi(HardLS);
            HardLatestTime = stoi(HardLTM)*60 + stoi(HardLTS);
            EasyHighestScore = stoi(EasyHS);
            EasyLatestScore = stoi(EasyLS);
            EasyLatestTime = stoi(EasyLTM)*60 + stoi(EasyLTS);
            MediumHighestScore = stoi(MediumHS);
            MediumLatestScore = stoi(MediumLS);
            MediumLatestTime = stoi(MediumLTM)*60 + stoi(MediumLTS);
            KernelEffect = 0;
            ColorEffect = 0;
        }
        catch(std::ifstream::failure &ex){
            cout << "ERROR::GAME::FILE_NOT_SUCCESSFULLY_READ" << endl;
        }
        St278Dg.push_back(Digit(-0.2 + 2.0, 0.2, 0, 0.25, 0.5, "St2:HighestScore"));
        St278Dg.push_back(Digit(0.2 + 2.0, 0.2, 0, 0.25, 0.5, "St2:HighestScore"));
        St278Dg.push_back(Digit(-0.35 + 2.0, -0.58, 0, 0.07, 0.5, "St2:LatestScore"));
        St278Dg.push_back(Digit(-0.23 + 2.0, -0.58, 0, 0.07, 0.5, "St2:LatestScore"));
        St278Dg.push_back(Digit(0.15 + 2.0, -0.58, 0, 0.07, 0.5, "St2:Time"));
        St278Dg.push_back(Digit(0.265 + 2.0, -0.58, 0, 0.07, 0.5, "St2:Time"));
        St278Dg.push_back(Digit(0.465 + 2.0, -0.58, 0 , 0.07, 0.5, "St2:Time"));
        St278Dg.push_back(Digit(0.58 + 2.0, -0.58, 0, 0.07, 0.5, "St2:Time"));
        St278Dg.push_back(Digit(-0.2 + 2.0, 0.2 + 2.0, 0, 0.25, 0.5, "St7:HighestScore"));
        St278Dg.push_back(Digit(0.2 + 2.0, 0.2 + 2.0, 0, 0.25, 0.5, "St7:HighestScore"));
        St278Dg.push_back(Digit(-0.35 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:LatestScore"));
        St278Dg.push_back(Digit(-0.23 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:LatestScore"));
        St278Dg.push_back(Digit(0.15 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:Time"));
        St278Dg.push_back(Digit(0.265 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:Time"));
        St278Dg.push_back(Digit(0.465 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:Time"));
        St278Dg.push_back(Digit(0.58 + 2.0, -0.58 + 2.0, 0, 0.07, 0.5, "St7:Time"));
        St278Dg.push_back(Digit(-0.2 + 2.0, 0.2 - 2.0, 0, 0.25, 0.5, "St8:HighestScore"));
        St278Dg.push_back(Digit(0.2 + 2.0, 0.2 - 2.0, 0, 0.25, 0.5, "St8:HighestScore"));
        St278Dg.push_back(Digit(-0.35 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:LatestScore"));
        St278Dg.push_back(Digit(-0.23 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:LatestScore"));
        St278Dg.push_back(Digit(0.15 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:Time"));
        St278Dg.push_back(Digit(0.265 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:Time"));
        St278Dg.push_back(Digit(0.465 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:Time"));
        St278Dg.push_back(Digit(0.58 + 2.0, -0.58 - 2.0, 0, 0.07, 0.5, "St8:Time"));
        for(int i=1; i<=73; i++){
            St0349BlVertices[i*2] = cos(radians(float(i*5)));
            St0349BlVertices[i*2+1] = sin(radians(float(i*5)));
        }
        for(int i=1; i<=37; i++){
            St0349BrXVerticesL[i*2] = -1.0 + 0.03*cos(radians(float(i*5+85)));
            St0349BrXVerticesL[i*2+1] = 0.03*sin(radians(float(i*5+85)));
            St0349BrXVerticesR[i*2] = 1.0 + 0.03*cos(radians(float(i*5-95)));
            St0349BrXVerticesR[i*2+1] = 0.03*sin(radians(float(i*5-95)));
            St0349BrYVerticesT[i*2] = 0.03*cos(radians(float(i*5-5)));
            St0349BrYVerticesT[i*2+1] = 1.0 + 0.03*sin(radians(float(i*5-5)));
            St0349BrYVerticesB[i*2] = 0.03*cos(radians(float(i*5+175)));
            St0349BrYVerticesB[i*2+1] = -1.0 + 0.03*sin(radians(float(i*5+175)));
        }
    }
};
Game G;

bool FirstLoadMousePos = true;
vec2 MousePreviousPos;
void UpdateMousePosition(GLFWwindow* Window, double MousePosX, double MousePosY){
    if(FirstLoadMousePos){
        MousePreviousPos.x = (float)MousePosX;
        MousePreviousPos.y = (float)MousePosY;
        FirstLoadMousePos = false;
    }
    vec2 MouseDeltaPos;
    MouseDeltaPos.x = (float)MousePosX - MousePreviousPos.x;
    MouseDeltaPos.y = (float)MousePosY - MousePreviousPos.y;
    MousePreviousPos.x = (float)MousePosX;
    MousePreviousPos.y = (float)MousePosY;

    G.MousePos.x = MousePosX;
    G.MousePos.y = MousePosY;
    G.MouseDeltaPos.x = MouseDeltaPos.x;
    G.MouseDeltaPos.y = MouseDeltaPos.y;
}

double ProcessInputEscapeTimer = 0.0;
void ProcessInput(GLFWwindow* Window) {
    if (glfwGetKey(Window, GLFW_KEY_ESCAPE) == GLFW_PRESS && glfwGetTime() - ProcessInputEscapeTimer >= 0.2){
        ProcessInputEscapeTimer = glfwGetTime();
        if(glfwGetInputMode(Window, GLFW_CURSOR) == GLFW_CURSOR_DISABLED)glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        else glfwSetInputMode(Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    }
}

unsigned int LoadImageToGPU(const char * TexFileName, GLint InternalFormat, GLenum Format, int TexUnits)
{
    unsigned int TexBuffer;
    glGenTextures(1, &TexBuffer);
    glActiveTexture(GL_TEXTURE0 + TexUnits);
    glBindTexture(GL_TEXTURE_2D, TexBuffer);

    int TexWidth;
    int TexHeight;
    int NumberOfColorChannel;
    unsigned char* data = stbi_load(TexFileName, &TexWidth, &TexHeight, &NumberOfColorChannel, 0);
    if(data)
    {
        glTexImage2D(GL_TEXTURE_2D, 0, InternalFormat, TexWidth, TexHeight, 0, Format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        cout << "ERROR::TEXTURE::" << TexFileName << "::NOT_SUCCESSFULLY_READED" << endl;
    }
    stbi_image_free(data);
    return TexBuffer;
}

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWmonitor* Monitor = glfwGetPrimaryMonitor();
    const GLFWvidmode* Information = glfwGetVideoMode(Monitor);
    G.WindowWidth = Information->height*0.8;
    G.WindowHeight = Information->height*0.8;
    GLFWwindow* Window = glfwCreateWindow(G.WindowWidth, G.WindowHeight, "Bars And Ball.exe", NULL, NULL);
    glfwSetWindowPos(Window, Information->width*0.5 - Information->height*0.4, Information->height*0.1);
    G.Update(Window);

    if (!Window)
    {
        cout << "ERROR::GLFWWINDOW::NOT_SUCCESSFULLY_CREATED" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(Window);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        cout << "ERROR::GLAD::NOT_SUCCESSFULLY_INITIALIZED" << endl;
        return -1;
    }
    glfwSetCursorPosCallback(Window, UpdateMousePosition);
    stbi_set_flip_vertically_on_load(true);
    glViewport(0, 0, G.WindowWidth, G.WindowHeight);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_MULTISAMPLE);

    //SoundBuffer SBO;
    //if(!SBO.loadFromFile("Guitar1.mp3"))cout << "ERROR::SOUND::" << "Guitar1.mp3" << "NOT_SUCCESSFULLY_READED" << endl;

    srand(time(NULL));

    Shader GeoShader = Shader("GeoVtShader.vert", "GeoFmShader.frag");
    Shader TexShader = Shader("TexVtShader.vert", "TexFmShader.frag");
    Shader FBOShader = Shader("FBOVtShader.vert", "FBOFmShader.frag");

    unsigned int GeoVBO[9];//0:St034SpaceVertices; 1:St5:BackgroundVertices; 2:St0349BlVertices; 3:St0349BrXVerticesC; 4:St0349BrXVerticesL; 5:St0349BrXVerticesR; 6:St0349BrYVerticesC; 7:St0349BrYVerticesT; 8:St0349BrYVerticesB
    glGenBuffers(9, GeoVBO);
    unsigned int GeoVAO[9];
    glGenVertexArrays(9, GeoVAO);

    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[0]);
    glBindVertexArray(GeoVAO[0]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St034SpaceVertices), G.St034SpaceVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[1]);
    glBindVertexArray(GeoVAO[1]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St9BackgroundVertices), G.St9BackgroundVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[2]);
    glBindVertexArray(GeoVAO[2]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BlVertices), G.St0349BlVertices, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[3]);
    glBindVertexArray(GeoVAO[3]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrXVerticesC), G.St0349BrXVerticesC, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[4]);
    glBindVertexArray(GeoVAO[4]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrXVerticesL), G.St0349BrXVerticesL, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[5]);
    glBindVertexArray(GeoVAO[5]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrXVerticesR), G.St0349BrXVerticesR, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[6]);
    glBindVertexArray(GeoVAO[6]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrYVerticesC), G.St0349BrYVerticesC, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[7]);
    glBindVertexArray(GeoVAO[7]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrYVerticesT), G.St0349BrYVerticesT, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, GeoVBO[8]);
    glBindVertexArray(GeoVAO[8]);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*2, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St0349BrYVerticesB), G.St0349BrYVerticesB, GL_STATIC_DRAW);

    unsigned int TexVBO;
    glGenBuffers(1, &TexVBO);
    unsigned int TexVAO;
    glGenVertexArrays(1, &TexVAO);
    glBindBuffer(GL_ARRAY_BUFFER, TexVBO);
    glBindVertexArray(TexVAO);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, (void*)nullptr);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(float)*4, (void*)(sizeof(float)*2));
    glEnableVertexAttribArray(1);
    glBufferData(GL_ARRAY_BUFFER, sizeof(G.St012345678TextureVertices), G.St012345678TextureVertices, GL_STATIC_DRAW);

    unsigned int FBO[2];
    glGenFramebuffers(2, FBO);
    glBindFramebuffer(GL_FRAMEBUFFER, FBO[0]);
    unsigned int FBOTexture[2];
    glGenTextures(2, FBOTexture);
    glBindTexture(GL_TEXTURE_2D_MULTISAMPLE, FBOTexture[0]);
    glTexImage2DMultisample(GL_TEXTURE_2D_MULTISAMPLE, 4, GL_RGBA, G.WindowWidth, G.WindowHeight, GL_TRUE);
    glGenerateMipmap(GL_TEXTURE_2D);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D_MULTISAMPLE, FBOTexture[0], 0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        cout << "ERROR::FRAMEBUFFER::NOT_SUCCESSFULLY_COMPLETED" << endl;

    glBindFramebuffer(GL_FRAMEBUFFER, FBO[1]);
    glActiveTexture(GL_TEXTURE0 + 100);
    glBindTexture(GL_TEXTURE_2D, FBOTexture[1]);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, G.WindowWidth, G.WindowHeight, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glGenerateMipmap(GL_TEXTURE_2D);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, FBOTexture[1], 0);
    if(glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        cout << "ERROR::FRAMEBUFFER::NOT_SUCCESSFULLY_COMPLETED" << endl;

    unsigned int DigitTexture[10]{
            LoadImageToGPU("Number0Texture.png", GL_RGBA, GL_RGBA, 0),
            LoadImageToGPU("Number1Texture.png", GL_RGBA, GL_RGBA, 1),
            LoadImageToGPU("Number2Texture.png", GL_RGBA, GL_RGBA, 2),
            LoadImageToGPU("Number3Texture.png", GL_RGBA, GL_RGBA, 3),
            LoadImageToGPU("Number4Texture.png", GL_RGBA, GL_RGBA, 4),
            LoadImageToGPU("Number5Texture.png", GL_RGBA, GL_RGBA, 5),
            LoadImageToGPU("Number6Texture.png", GL_RGBA, GL_RGBA, 6),
            LoadImageToGPU("Number7Texture.png", GL_RGBA, GL_RGBA, 7),
            LoadImageToGPU("Number8Texture.png", GL_RGBA, GL_RGBA, 8),
            LoadImageToGPU("Number9Texture.png", GL_RGBA, GL_RGBA, 9)
    };
    unsigned int SectionTexture[6]{
            LoadImageToGPU("Section012345678Texture.png", GL_RGBA, GL_RGBA, 10),
            LoadImageToGPU("Section034Texture.png", GL_RGBA, GL_RGBA, 11),
            LoadImageToGPU("Section1Texture.png", GL_RGBA, GL_RGBA, 12),
            LoadImageToGPU("Section278Texture.png", GL_RGBA, GL_RGBA, 13),
            LoadImageToGPU("Section5Texture.png", GL_RGBA, GL_RGBA, 14),
            LoadImageToGPU("Section6Texture.png", GL_RGBA, GL_RGBA, 15)
    };
    unsigned int HintTexture[26]{
            LoadImageToGPU("HintHardTexture.png", GL_RGBA, GL_RGBA, 16),
            LoadImageToGPU("HintEasyTexture.png", GL_RGBA, GL_RGBA, 17),
            LoadImageToGPU("HintMediumTexture.png", GL_RGBA, GL_RGBA, 18),
            LoadImageToGPU("HintStartTexture.png", GL_RGBA, GL_RGBA, 19),
            LoadImageToGPU("HintKernelTexture.png", GL_RGBA, GL_RGBA, 20),
            LoadImageToGPU("HintColorTexture.png", GL_RGBA, GL_RGBA, 21),
            LoadImageToGPU("HintCustomTexture.png", GL_RGBA, GL_RGBA, 22),
            LoadImageToGPU("HintBlurTexture.png", GL_RGBA, GL_RGBA, 23),
            LoadImageToGPU("HintEmbossTexture.png", GL_RGBA, GL_RGBA, 24),
            LoadImageToGPU("HintOutlineTexture.png", GL_RGBA, GL_RGBA, 25),
            LoadImageToGPU("HintSharpenTexture.png", GL_RGBA, GL_RGBA, 26),
            LoadImageToGPU("HintLSobelTexture.png", GL_RGBA, GL_RGBA, 27),
            LoadImageToGPU("HintRSobelTexture.png", GL_RGBA, GL_RGBA, 28),
            LoadImageToGPU("HintTSobelTexture.png", GL_RGBA, GL_RGBA, 29),
            LoadImageToGPU("HintBSobelTexture.png", GL_RGBA, GL_RGBA, 30),
            LoadImageToGPU("HintCustomTexture.png", GL_RGBA, GL_RGBA, 31),
            LoadImageToGPU("HintMonoTexture.png", GL_RGBA, GL_RGBA, 32),
            LoadImageToGPU("HintInversionTexture.png", GL_RGBA, GL_RGBA, 33),
            LoadImageToGPU("HintRTintTexture.png", GL_RGBA, GL_RGBA, 34),
            LoadImageToGPU("HintGTintTexture.png", GL_RGBA, GL_RGBA, 35),
            LoadImageToGPU("HintBTintTexture.png", GL_RGBA, GL_RGBA, 36),
            LoadImageToGPU("HintRGTintTexture.png", GL_RGBA, GL_RGBA, 37),
            LoadImageToGPU("HintBGTintTexture.png", GL_RGBA, GL_RGBA, 38),
            LoadImageToGPU("HintRBTintTexture.png", GL_RGBA, GL_RGBA, 39),
            LoadImageToGPU("HintLeftTexture.png", GL_RGBA, GL_RGBA, 40),
            LoadImageToGPU("HintRightTexture.png", GL_RGBA, GL_RGBA, 41),
    };

    mat4 ModelMat;

    while(!glfwWindowShouldClose(Window)){
        G.MouseDeltaPos.x = 0.0;
        G.MouseDeltaPos.y = 0.0;

        glBindFramebuffer(GL_FRAMEBUFFER, FBO[0]);
        glClear(GL_COLOR_BUFFER_BIT);

        ProcessInput(Window);
        glfwPollEvents();

        G.Update(Window);

        switch(G.Section){
            case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8:
                //Space
                GeoShader.UseProgram();
                GeoShader.Set4fv("Color", vec4(0.5, 0.5, 0.5, 1.0));
                glBindVertexArray(GeoVAO[0]);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y+G.St0349BrDisp*0.06-0.1, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 30);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 30, 36);
                ModelMat = translate(mat4(1.0),vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 66, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 102, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 138, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 + 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 30);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 + 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 30, 36);
                ModelMat = translate(mat4(1.0),vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 + 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 66, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1 + 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 102, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1 + 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 138, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 - 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 30);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 - 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 30, 36);
                ModelMat = translate(mat4(1.0),vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y+G.St0349BrDisp*0.06 - 0.1 - 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 66, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x+G.St0349BrDisp*0.06 - 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1 - 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 102, 36);
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x-G.St0349BrDisp*0.06 + 0.1, G.St012345678Disp.y-G.St0349BrDisp*0.06 + 0.1 - 2.0, 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 138, 36);
                //Effect
                TexShader.UseProgram();
                glBindVertexArray(TexVAO);
                TexShader.Set1i("Texture", 20);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.8));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 - 0.4, G.St012345678Disp.y + 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.35, 0.07, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 21);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.8));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 - 0.4, G.St012345678Disp.y, 0.0));
                ModelMat = scale(ModelMat, vec3(0.35, 0.07, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 22 + G.KernelEffect);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.5));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4, G.St012345678Disp.y + 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.21, 0.07, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 31 + G.ColorEffect);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.5));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4, G.St012345678Disp.y, 0.0));
                ModelMat = scale(ModelMat, vec3(0.21, 0.07, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 40);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St1LeftArrow1Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4 - 0.3, G.St012345678Disp.y + 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.05, 0.05, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 40);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St1LeftArrow2Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4 - 0.3, G.St012345678Disp.y, 0.0));
                ModelMat = scale(ModelMat, vec3(0.05, 0.05, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 41);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St1RightArrow1Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4 + 0.3, G.St012345678Disp.y + 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.05, 0.05, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 41);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St1RightArrow2Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0 + 0.4 + 0.3, G.St012345678Disp.y, 0.0));
                ModelMat = scale(ModelMat, vec3(0.05, 0.05, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                //StTexture
                TexShader.UseProgram();
                glBindVertexArray(TexVAO);
                TexShader.Set1i("Texture", 10);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0123456789TextureOpacity));
                ModelMat = scale(mat4(1.0), vec3(G.St0123456789TextureRadius, G.St0123456789TextureRadius, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 11);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*2.5 - 1.6));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 11);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*2.5 - 1.6));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y + 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 11);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*2.5 - 1.5));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y - 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 12);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.8));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0, G.St012345678Disp.y, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 13);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 13);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y + 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 13);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y - 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 14);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.8));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0, G.St012345678Disp.y + 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 15);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, 0.5));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x - 2.0, G.St012345678Disp.y - 2.0, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 16);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*0.75 - 0.45));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y - 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.2, 0.1, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 16);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity*0.05));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y, 0.0));
                ModelMat = scale(ModelMat, vec3(1.0, 0.5, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 17);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*0.75 - 0.45));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y + 2.0 - 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.2, 0.1, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 17);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity*0.05));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y + 2.0, 0.0));
                ModelMat = scale(ModelMat, vec3(1.0, 0.5, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 18);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0349CBlOpacity*0.75 - 0.45));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x, G.St012345678Disp.y - 2.0 - 0.2, 0.0));
                ModelMat = scale(ModelMat, vec3(0.2, 0.1, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                TexShader.Set1i("Texture", 18);
                TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St278Opacity*0.05));
                ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + 2.0, G.St012345678Disp.y - 2.0, 0.0));
                ModelMat = scale(ModelMat, vec3(1.0, 0.5, 0.0));
                TexShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLES, 0, 6);
                //DigitTexture
                for(int i=0; i<G.St278Dg.size(); i++){
                    TexShader.Set1i("Texture", G.St278Dg[i].Number);
                    TexShader.Set4fv("Color", vec4(G.St278Dg[i].Color, G.St278Opacity*G.St278Dg[i].Opacity));
                    ModelMat = translate(mat4(1.0), vec3(G.St012345678Disp.x + G.St278Dg[i].Pos.x, G.St012345678Disp.y + G.St278Dg[i].Pos.y, 0.0));
                    ModelMat = scale(ModelMat, vec3(G.St278Dg[i].Height*0.75, G.St278Dg[i].Height, 0.0));
                    TexShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(TexVAO);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                }
                //Map
                GeoShader.UseProgram();
                glBindVertexArray(GeoVAO[2]);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x) + 2.0))*float(2.0/(abs(G.St012345678Disp.y) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.8, -0.8, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), (0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x - 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.75, -0.8, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), (0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x + 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.85, -0.8, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), (0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x) + 2.0))*float(2.0/(abs(G.St012345678Disp.y + 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.8, -0.75, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), (0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x) + 2.0))*float(2.0/(abs(G.St012345678Disp.y - 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.8, -0.85, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0)), (0.13/(abs(G.St012345678Disp.x) + 1.0))*(0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x - 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y + 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.75, -0.75, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), (0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x - 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y - 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.75, -0.85, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0), (0.13/(abs(G.St012345678Disp.x - 2.0) + 1.0))*0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x + 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y + 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.85, -0.75, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), (0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y + 2.0) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                GeoShader.Set4fv("Color", vec4(vec3(1.0) - vec3(135.0/255.0, 69.0/255.0, 65.0/255.0)*float(2.0/(abs(G.St012345678Disp.x + 2.0) + 2.0))*float(2.0/(abs(G.St012345678Disp.y - 2.0) + 2.0)), G.St012345678MapOpacity));
                ModelMat = translate(mat4(1.0), vec3(0.85, -0.85, 0.0));
                ModelMat = scale(ModelMat, vec3((0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0)), (0.13/(abs(G.St012345678Disp.x + 2.0) + 1.0))*(0.13/(abs(G.St012345678Disp.y - 2.0) + 1.0)), 0.0));
                GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                //St023478ToSt9
                if(G.St023478ToSt9){
                    GeoShader.UseProgram();
                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349CBlOpacity));
                    ModelMat = scale(mat4(1.0), vec3(G.St0349CBlRadius, G.St0349CBlRadius, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[2]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 74);

                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349BlOpacity));
                    ModelMat = translate(mat4(1.0), vec3(0.0, -0.7, 0.0));
                    ModelMat = scale(ModelMat, vec3(0.04, 0.04, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[2]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 74);

                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349BrOpacity));
                    ModelMat = translate(mat4(1.0), vec3(0.0, G.St0349BrDisp, 0.0));
                    ModelMat = scale(ModelMat, vec3(G.St0349BrLength/2, 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[3]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrLength/2 + 1.0, G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[4]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrLength/2 - 1.0, G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[5]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349BrOpacity));
                    ModelMat = translate(mat4(1.0), vec3(0.0, -G.St0349BrDisp, 0.0));
                    ModelMat = scale(ModelMat, vec3(G.St0349BrLength/2, 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[3]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrLength/2 + 1.0, -G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[4]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrLength/2 - 1.0, -G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[5]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349BrOpacity));
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, 0.0, 0.0));
                    ModelMat = scale(ModelMat, vec3(1.0, G.St0349BrLength/2, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[6]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, G.St0349BrLength/2 - 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[7]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, -G.St0349BrLength/2 + 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[8]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349BrOpacity));
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, 0.0, 0.0));
                    ModelMat = scale(ModelMat, vec3(1.0, G.St0349BrLength/2, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[6]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, G.St0349BrLength/2 - 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[7]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, -G.St0349BrLength/2 + 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[8]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                }
                else if(G.St012345678Disp.x == 0 && (G.St012345678Disp.y == 0 || G.St012345678Disp.y == -2.0 || G.St012345678Disp.y == 2.0)){
                    TexShader.UseProgram();
                    TexShader.Set1i("Texture", 19);
                    TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, abs(sin(G.Timer*2))*0.3));
                    ModelMat = translate(mat4(1.0), vec3(0.0, -0.85, 0.0));
                    ModelMat = scale(ModelMat, vec3(0.3, 0.05, 0.0));
                    TexShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(TexVAO);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                }

                break;
            case 9:
                //St9ToSt278
                if(G.St9ToSt2 || G.St9ToSt7 || G.St9ToSt8){
                    TexShader.UseProgram();
                    TexShader.Set1i("Texture", 10);
                    TexShader.Set4fv("Color", vec4(1.0, 1.0, 1.0, G.St0123456789TextureOpacity));
                    ModelMat = scale(mat4(1.0), vec3(G.St0123456789TextureRadius, G.St0123456789TextureRadius, 0.0));
                    TexShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(TexVAO);
                    glDrawArrays(GL_TRIANGLES, 0, 6);

                    GeoShader.UseProgram();
                    GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, G.St0349CBlOpacity));
                    ModelMat = scale(mat4(1.0), vec3(G.St0349CBlRadius, G.St0349CBlRadius, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[2]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 74);

                    ModelMat = translate(mat4(1.0), vec3(G.St9BrX[0].Pos.x, G.St0349BrDisp, 0.0));
                    ModelMat = scale(ModelMat, vec3(G.St0349BrLength/2, 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[3]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrLength/2 + 1.0 + G.St9BrX[0].Pos.x, G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[4]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrLength/2 - 1.0 + G.St9BrX[0].Pos.x, G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[5]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    ModelMat = translate(mat4(1.0), vec3(G.St9BrX[0].Pos.x, -G.St0349BrDisp, 0.0));
                    ModelMat = scale(ModelMat, vec3(G.St0349BrLength/2, 1.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[3]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrLength/2 + 1.0 + G.St9BrX[0].Pos.x, -G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[4]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrLength/2 - 1.0 + G.St9BrX[0].Pos.x, -G.St0349BrDisp, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[5]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, G.St9BrY[0].Pos.y, 0.0));
                    ModelMat = scale(ModelMat, vec3(1.0, G.St0349BrLength/2, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[6]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, G.St0349BrLength/2 - 1.0 + G.St9BrY[0].Pos.y, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[7]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(-G.St0349BrDisp, -G.St0349BrLength/2 + 1.0 + G.St9BrY[0].Pos.y, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[8]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);

                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, G.St9BrY[0].Pos.y, 0.0));
                    ModelMat = scale(ModelMat, vec3(1.0, G.St0349BrLength/2, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[6]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, G.St0349BrLength/2 - 1.0 + G.St9BrY[0].Pos.y, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[7]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    ModelMat = translate(mat4(1.0), vec3(G.St0349BrDisp, -G.St0349BrLength/2 + 1.0 + G.St9BrY[0].Pos.y, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[8]);
                    glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                }
                else{
                    GeoShader.UseProgram();
                    GeoShader.Set4fv("Color", vec4(G.St9BackgroundColor.r/255.0, G.St9BackgroundColor.g/255.0, G.St9BackgroundColor.b/255.0, 1.0));
                    ModelMat = translate(mat4(1.0), vec3(0.0, 0.0, 0.0));
                    GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                    glBindVertexArray(GeoVAO[1]);
                    glDrawArrays(GL_TRIANGLES, 0, 6);

                    for(int i=0; i<G.St9Pt.size(); i++){
                        GeoShader.Set4fv("Color", vec4((G.St9BackgroundColor.r-155)/255.0, (G.St9BackgroundColor.g-155)/255.0, (G.St9BackgroundColor.b-155)/255.0, G.St9Pt[i].Opacity));
                        ModelMat = translate(mat4(1.0), vec3(G.St9Pt[i].Pos, 0.0));
                        ModelMat = scale(ModelMat, vec3(G.St9Pt[i].Radius, G.St9Pt[i].Radius, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[2]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                    }
                    for(int i=0; i<G.St9CBl.size(); i++){
                        GeoShader.Set4fv("Color", vec4((G.St9BackgroundColor.r-155)/255.0, (G.St9BackgroundColor.g-155)/255.0, (G.St9BackgroundColor.b-155)/255.0, G.St9CBl[i].Opacity));
                        ModelMat = scale(mat4(1.0), vec3(G.St9CBl[i].Radius, G.St9CBl[i].Radius, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[2]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                    }
                    for(int i=0; i<G.St9BrX.size(); i++){
                        GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, 1.0));
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrX[i].Pos.x, G.St9BrX[i].Pos.y, 0.0));
                        ModelMat = scale(ModelMat, vec3(G.St9BrX[i].Length/2, 1.0, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[3]);
                        glDrawArrays(GL_TRIANGLES, 0, 6);
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrX[i].Pos.x - G.St9BrX[i].Length/2 + 1.0, G.St9BrX[i].Pos.y, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[4]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrX[i].Pos.x + G.St9BrX[i].Length/2 - 1.0, G.St9BrX[i].Pos.y, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[5]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    }
                    for(int i=0; i<G.St9BrY.size(); i++){
                        GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, 1.0));
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrY[i].Pos.x, G.St9BrY[i].Pos.y, 0.0));
                        ModelMat = scale(ModelMat, vec3(1.0, G.St9BrY[i].Length/2, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[6]);
                        glDrawArrays(GL_TRIANGLES, 0, 6);
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrY[i].Pos.x, G.St9BrY[i].Pos.y + G.St9BrY[i].Length/2 - 1.0, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[7]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                        ModelMat = translate(mat4(1.0), vec3(G.St9BrY[i].Pos.x, G.St9BrY[i].Pos.y - G.St9BrY[i].Length/2 + 1.0, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[8]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 38);
                    }
                    for(int i=0; i<G.St9Bl.size(); i++){GeoShader.Set4fv("Color", vec4(0.0, 0.0, 0.0, 1.0));
                        ModelMat = translate(mat4(1.0), vec3(G.St9Bl[i].Pos.x, G.St9Bl[i].Pos.y, 0.0));
                        ModelMat = scale(ModelMat, vec3(G.St9Bl[i].Radius, G.St9Bl[i].Radius, 0.0));
                        GeoShader.SetMatrix4fv("ModelMat", ModelMat);
                        glBindVertexArray(GeoVAO[2]);
                        glDrawArrays(GL_TRIANGLE_FAN, 0, 74);
                    }

                    TexShader.UseProgram();
                    glBindVertexArray(TexVAO);
                    for(int i=0; i<G.St9Dg.size(); i++){
                        TexShader.Set1i("Texture", G.St9Dg[i].Number);
                        TexShader.Set4fv("Color", vec4(G.St9Dg[i].Color, G.St9Dg[i].Opacity));
                        ModelMat = translate(mat4(1.0), vec3(G.St9Dg[i].Pos.x, 0.0, 0.0));
                        ModelMat = scale(ModelMat, vec3(G.St9Dg[i].Height*0.75, G.St9Dg[i].Height, 0.0));
                        TexShader.SetMatrix4fv("ModelMat", ModelMat);
                        glDrawArrays(GL_TRIANGLES, 0, 6);
                    }
                }
                break;
        }
        glBindFramebuffer(GL_READ_FRAMEBUFFER, FBO[0]);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, FBO[1]);
        glBlitFramebuffer(0, 0, G.WindowWidth, G.WindowHeight, 0, 0, G.WindowWidth, G.WindowHeight, GL_COLOR_BUFFER_BIT, GL_NEAREST);

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glClear(GL_COLOR_BUFFER_BIT);
        FBOShader.UseProgram();
        FBOShader.Set1i("Texture", 100);
        FBOShader.Set1i("KernelEffect", G.KernelEffect);
        FBOShader.Set1i("ColorEffect", G.ColorEffect);
        ModelMat = mat4(1.0);
        FBOShader.SetMatrix4fv("ModelMat", ModelMat);
        glBindVertexArray(TexVAO);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glfwSwapBuffers(Window);
    }
    glDeleteBuffers(9, GeoVBO);
    glDeleteBuffers(1, &TexVBO);
    glDeleteVertexArrays(9, GeoVAO);
    glDeleteVertexArrays(1, &TexVAO);
    glDeleteFramebuffers(2, FBO);
    glfwTerminate();
    return 0;
}
