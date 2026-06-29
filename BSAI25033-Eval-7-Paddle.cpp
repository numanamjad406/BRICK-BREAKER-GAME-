#include "BSAI25033-Eval-7-Paddle.h"

Paddle::Paddle(Texture2D _tex) : tex(_tex) 
{
    width = 130.0f;
    height = 20.0f;
    reset();
}

void Paddle::update(float val)
{
    pos.x += val * GetFrameTime();
    if (pos.x < 0)
    {
        pos.x = 0;
    }
    if (pos.x + width > GetScreenWidth())
    {
        pos.x = GetScreenWidth() - width;
    }
}

void Paddle::draw()
{
    DrawTexturePro(tex, {0, 0, (float)tex.width, (float)tex.height}, 
        {pos.x, pos.y, width, height}, {0, 0}, 0.0f, WHITE);
}

float Paddle::getX()
{
    return pos.x; 
}
float Paddle::getY() 
{
    return pos.y; 
}
float Paddle::getWidth() 
{ 
    return width; 
}

Rectangle Paddle::getRect() 
{
    return {pos.x, pos.y, width, height};
}

void Paddle::reset() 
{
    pos = {
        (float)(GetScreenWidth() / 2 - width / 2),
        (float)(GetScreenHeight() - 50)
    };
}