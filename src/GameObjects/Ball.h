#pragma once
#include <raylib.h>
#include <vector>
#include "Paddle.h"
#include "../GameManagers/ScoreManager.h"

using namespace std;

class Ball{
    public:
        Vector2 pos;
        Vector2 speed;
        int radius;
        Color ballColor;


        Ball(Vector2 pos, Vector2 speed, Color color = WHITE, int radius = 20) {
            this->pos = pos;
            this->speed = speed;
            this->radius = radius;
            this->ballColor = color;
        };

        void Draw() {
            DrawCircle(pos.x, pos.y, radius, ballColor);
        };

        void Update(vector<Paddle*>& paddles) {
            for(Paddle* paddle : paddles)
            {
                if(CheckCollisionCircleRec(pos, radius, 
                    Rectangle{paddle->pos.x, paddle->pos.y, paddle->dimensions.x, paddle->dimensions.y})
                )
                {
                    speed.x *= -1;
                }
            }
            pos.x += speed.x;
            pos.y += speed.y;

            if(pos.y + radius >= GetScreenHeight() || pos.y - radius <= 0)
            {
                speed.y *= -1;
            }

            if(pos.x + radius >= GetScreenWidth())
            {
                Reset();
                ScoreManager::getInstance().Score(false);

                Debug::OutputMessage(Debug::MESSAGE, "CPU Scored!");
                Debug::OutputMessage(Debug::MESSAGE, "CPU: " + to_string(ScoreManager::getInstance().getScore(false)));
                
            }
            else if(pos.x - radius <= 0)
            {
                Reset();
                ScoreManager::getInstance().Score(true);
                Debug::OutputMessage(Debug::MESSAGE, "Player Scored!");
                Debug::OutputMessage(Debug::MESSAGE, "Player: " + to_string(ScoreManager::getInstance().getScore(true)));
            }
        }

        void Reset()
        {
            pos = Vector2{static_cast<float>(GetScreenWidth())/2, static_cast<float>(GetScreenHeight()/2)};
            if(GetRandomValue(0,1) == 0) speed.x *= -1;
            if(GetRandomValue(0,1) == 0) speed.y *= -1;
        }
};