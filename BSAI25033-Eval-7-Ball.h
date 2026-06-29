#pragma once
#include <raylib.h>

class Ball 
{
    Vector2 pos;
    Vector2 velocity;
    float radius, speed;
    Texture2D tex;
    bool launched;

public:
    Ball(Texture2D _tex);
    void update();
    void draw();
    void launch();
    void reset(float paddleX, float paddleY, float paddleWidth);
    void bounceWalls();
    void setVelocity(float vx, float vy);
    Vector2 getVelocity();
    Vector2 getPos(); 
    float getRadius();
    bool isLaunched();
    void setPos(float x, float y);
};