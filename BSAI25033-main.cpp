#include <raylib.h>
#include <vector>
#include <cmath>
#include "BSAI25033-Eval-7-Ball.h"
#include "BSAI25033-Eval-7-Brick.h"
#include "BSAI25033-Eval-7-Paddle.h"

using namespace std;

enum GameState { MENU, PLAYING, GAMEOVER, WIN };

void InitGame(vector<Brick>& bricks, Texture2D brickTex, Ball& ball, Paddle& paddle, int& score, int& lives)
{
    for (int i = 0; i < 6; i++) 
    {
        for (int j = 0; j < 10; j++)
        {
            bricks.push_back(Brick({(float)(6 + j * 79), 
                (float)(50 + i * 22)}, (i == 0 || i == 1) ? 2 : 1, brickTex));
        }
    }
    score = 0;
    lives = 3;
    paddle.reset();
    ball.reset(paddle.getX(), paddle.getY(), paddle.getWidth());
}

int main() {
    InitWindow(800, 600, "Brick Breaker");
    SetTargetFPS(60);

    Texture2D bg = LoadTexture("background.png");
    Texture2D paddleTex = LoadTexture("paddle.png");
    Texture2D ballTex = LoadTexture("ball.png");
    Texture2D brickTex = LoadTexture("brick.png");

    Paddle paddle(paddleTex);
    Ball ball(ballTex);
    vector<Brick> bricks;

    GameState state = MENU;
    int score = 0;
    int lives = 3;
    int level = 1;

    while (!WindowShouldClose()) 
    {
        if (state == MENU)
        {
            if (IsKeyPressed(KEY_ENTER) or IsKeyPressed(KEY_ONE)) 
            {
                InitGame(bricks, brickTex, ball, paddle, score, lives);
                state = PLAYING;
            }
            if (IsKeyPressed(KEY_Q))
                break;
        } 
        else if (state == GAMEOVER or state == WIN) 
        {
            if (IsKeyPressed(KEY_R)) 
            {
                InitGame(bricks, brickTex, ball, paddle, score, lives);
                state = PLAYING;
            }
            if (IsKeyPressed(KEY_M)) 
                state = MENU;
            if (IsKeyPressed(KEY_Q))
                break;
        } 
        else if (state == PLAYING) 
        {
            if (IsKeyDown(KEY_A) or IsKeyDown(KEY_LEFT))
                paddle.update(-400.0);
            if (IsKeyDown(KEY_D) or IsKeyDown(KEY_RIGHT)) 
                paddle.update(400.0f);

            if (!ball.isLaunched())
            {
                ball.reset(paddle.getX(), paddle.getY(), paddle.getWidth());
                if (IsKeyPressed(KEY_SPACE)) ball.launch();
            } 
            else 
            {
                ball.update();

                if (ball.getPos().y > GetScreenHeight())
                {
                    lives--;
                    if (lives <= 0) state = GAMEOVER;
                    else ball.reset(paddle.getX(), paddle.getY(), paddle.getWidth());
                }

                if (CheckCollisionCircleRec(ball.getPos(), ball.getRadius(), paddle.getRect())) 
                {
                    float hitPos = (ball.getPos().x - (paddle.getX() + paddle.getWidth() / 2.0f)) / (paddle.getWidth() / 2.0f);
                    float speed = 350.0f;
                    ball.setVelocity(speed * sinf(hitPos * 65.0f * DEG2RAD), -speed * cosf(hitPos * 65.0f * DEG2RAD));
                    ball.setPos(ball.getPos().x, paddle.getY() - ball.getRadius());
                }

                bool allDestroyed = true;
                for (auto& b : bricks)
                {
                    if (b.isAlive())
                    {
                        allDestroyed = false;
                        if (CheckCollisionCircleRec(ball.getPos(), ball.getRadius(), b.getRect())) 
                        {
                            float bLeft = b.getRect().x;
                            float bRight = b.getRect().x + b.getRect().width;
                            float bTop = b.getRect().y;
                            float bBottom = b.getRect().y + b.getRect().height;

                            float overlapLeft = ball.getPos().x + ball.getRadius() - bLeft;
                            float overlapRight = bRight - (ball.getPos().x - ball.getRadius());
                            float overlapTop = ball.getPos().y + ball.getRadius() - bTop;
                            float overlapBottom = bBottom - (ball.getPos().y - ball.getRadius());

                            bool fromLeft = overlapLeft < overlapRight;
                            bool fromTop = overlapTop < overlapBottom;

                            float minOverlapX = fromLeft ? overlapLeft : overlapRight;
                            float minOverlapY = fromTop ? overlapTop : overlapBottom;

                            if (minOverlapX < minOverlapY) 
                            {
                                ball.setVelocity(-ball.getVelocity().x, ball.getVelocity().y);
                            } 
                            else
                            {
                                ball.setVelocity(ball.getVelocity().x, -ball.getVelocity().y);
                            }

                            int oldHP = b.getHP();
                            b.hit();
                            if (oldHP == 1) score += 10;
                            else if (oldHP == 2 && b.getHP() == 0) score += 25;
                            break;
                        }
                    }
                }
                if (allDestroyed) state = WIN;
            }
        }

        BeginDrawing();
        ClearBackground(WHITE);
        DrawTexture(bg, 0, 0, WHITE);

        if (state == MENU) {
            DrawText("BRICK BREAKER", 250, 200, 40, WHITE);
            DrawText("Press ENTER or 1 to Start", 270, 280, 20, LIGHTGRAY);
            DrawText("Press Q to Quit", 320, 320, 20, LIGHTGRAY);
        } 
        else if (state == PLAYING) 
        {
            paddle.draw();
            ball.draw();
            for (int i = 0; i < 6; i++)
            {
                for (int j = 0; j < 10; j++)
                {
                    if (bricks[i * 10 + j].isAlive()) 
                    {
                        int hp = bricks[i * 10 + j].getHP();
                        Color c = BLUE;
                        if (i == 0 || i == 1) c = (hp == 2) ? RED : MAROON;
                        else if (i == 2 || i == 3) c = ORANGE;
                        else if (i == 4) c = GREEN;
                        bricks[i * 10 + j].draw(c);
                    }
                }
            }
            DrawText(TextFormat("Score: %d", score), 20, 10, 20, WHITE);
            DrawText(TextFormat("Lives: %d", lives), 350, 10, 20, WHITE);
            DrawText(TextFormat("Level: %d", level), 700, 10, 20, WHITE);
        } 
        else if (state == GAMEOVER)
        {
            DrawText("GAME OVER", 290, 200, 40, RED);
            DrawText(TextFormat("Final Score: %d", score), 320, 260, 20, WHITE);
            DrawText("Press R to Restart, M for Menu, Q to Quit", 180, 300, 20, LIGHTGRAY);
        } 
        else if (state == WIN) 
        {
            DrawText("YOU WIN!", 310, 200, 40, GREEN);
            DrawText(TextFormat("Final Score: %d", score), 320, 260, 20, WHITE);
            DrawText("Press R to Restart, M for Menu, Q to Quit", 180, 300, 20, LIGHTGRAY);
        }
        EndDrawing();
    }

    UnloadTexture(bg);
    UnloadTexture(paddleTex);
    UnloadTexture(ballTex);
    UnloadTexture(brickTex);
    CloseWindow();
    return 0;
}