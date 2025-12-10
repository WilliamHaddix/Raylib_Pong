#pragma once
#include "Paddle.h"

class CPUPaddle : public Paddle{
    public:
        using Paddle::Paddle;

        void Update(Ball* ball) {
            if(pos.y + dimensions.y/2 > ball->pos.y)
                pos.y = MoveVertically(-speed);
            
            if(pos.y + dimensions.y/2 < ball->pos.y)
                pos.y = MoveVertically(speed);
            
        }
};