#include "BSAI25033-Eval-7-Brick.h"

Brick::Brick(Vector2 _p, int mhp, Texture2D _tex)
    : pos(_p), maxHP(mhp),alive(true), HP(mhp), tex(_tex) 
{
    width = 77.5;
    height = 20.5;
}

bool Brick::isAlive() 
{
    return alive;
}

void Brick::draw(Color clr) 
{
    DrawTexturePro(tex, {0, 0, (float)tex.width, 
        (float)tex.height}, {pos.x, pos.y, width, height},
        {0, 0}, 0.0f, clr);
}

void Brick::hit()
{
    if (HP > 0) 
    {
        HP--;
        if (HP <= 0) 
        {
            alive = false;
        }
    }
}

Rectangle Brick::getRect()
{
    return {pos.x, pos.y, width, height};
}

int Brick::getHP() 
{
    return HP;
}