#include "BSAI25033-Eval-7-Ball.h"

Ball::Ball(Texture2D _tex) : 
    tex(_tex)
{
    radius = (float)tex.width / 2.0;
    speed = 350.0;
    launched = false;
    velocity = {0, 0};
    pos = {0, 0};
}


void Ball::draw() 
{
    DrawTexturePro(tex, {0, 0, (float)tex.width, (float)tex.height}, 
        {pos.x - radius, pos.y - radius, radius * 2, radius * 2}, {0, 0}, 0.0, WHITE);
}

void Ball::launch()
{
    if (!launched)
    {
        launched = true;
        velocity.x = 0;
        velocity.y = -speed;
    }
}

void Ball::reset(float paddleX, float paddleY, float paddleWidth) 
{
    launched = false;
    velocity = {0, 0};
    pos.x = paddleX + paddleWidth / 2.0;
    pos.y = paddleY - radius - 1.0;
}

void Ball::bounceWalls()
{
    if (pos.x - radius <= 0) 
    {
        pos.x = radius;
        velocity.x *= -1;
    }
    if (pos.x + radius >= GetScreenWidth())
    {
        pos.x = GetScreenWidth() - radius;
        velocity.x *= -1;
    }
    if (pos.y - radius <= 0)
    {
        pos.y = radius;
        velocity.y *= -1;
    }
}

void Ball::setVelocity(float vx, float vy) 
{
    velocity.x = vx;
    velocity.y = vy;
}

Vector2 Ball::getVelocity()
{
    return velocity;
}
Vector2 Ball::getPos()
{
    return pos;
}
void Ball::update() 
{
    if (launched)
    {
        pos.x += velocity.x * GetFrameTime();
        pos.y += velocity.y * GetFrameTime();
        bounceWalls();
    }
}

float Ball::getRadius() 
{
    return radius; 
}
bool Ball::isLaunched()
{
    return launched; 
}

void Ball::setPos(float x, float y) 
{
    pos.x = x;
    pos.y = y;
}