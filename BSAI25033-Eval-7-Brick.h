#pragma once
#include <raylib.h>

class Brick 
{
    Vector2 pos;
    float width, height;
    int HP, maxHP;
    bool alive;
    Texture2D tex;
public:
    Brick(Vector2 _p, int mhp, Texture2D _tex);
    bool isAlive();
    void draw(Color clr);
    void hit();
    Rectangle getRect();
    int getHP();
};