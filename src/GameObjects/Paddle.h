#pragma once
#include <raylib.h>
#include <raymath.h>
#include <string>

using namespace std;

class Paddle{
    public:
        Vector2 pos;
        Vector2 dimensions;
        int speed;
        int score = 0;

        Paddle(Vector2 pos, int speed = 20, Vector2 dimensions = Vector2{25, 125})
        {
            this->pos = pos;
            this->speed = speed;
            this->dimensions = dimensions;
        }

        void Draw() {
            DrawRectangleRounded(Rectangle{pos.x, pos.y, dimensions.x, dimensions.y}, 0.8, 0, WHITE);
        }

        void Update() {
            if(IsKeyDown(KEY_W))
                pos.y = MoveVertically(-speed);
        
            if(IsKeyDown(KEY_S))
                pos.y = MoveVertically(speed);
        }

    protected:
        float MoveVertically(float speed)
        {
            return Clamp(pos.y + speed, 5.f, static_cast<float>(GetScreenHeight()) - dimensions.y - 5);
        }
};