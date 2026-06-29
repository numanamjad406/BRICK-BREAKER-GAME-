#pragma once
#include <raylib.h>

class Paddle 
{

    Vector2 pos;
    float width, height;
    Texture2D tex;

public:
    Paddle(Texture2D _tex);
    void update(float val);
    void draw();
    float getX();
    float getY();
    float getWidth();
    Rectangle getRect();
    void reset();
};