#include <raylib.h>
#include <vector>
#include "Utils/DebugUtils.h"
#include "GameManagers/ScoreManager.h"
#include "GameObjects/Ball.h"
#include "GameObjects/Paddle.h"
#include "GameObjects/CpuPaddle.h"

using namespace std;

const Color C_GREEN = Color{38,185,154,255};
const Color C_DARKGREEN = Color{20,160,133,255};
const Color C_LIGHTGREEN = Color{139,204,184,255};
const Color C_YELLOW = Color{243,213,91,255};

int main() 
{
    Debug::OutputMessage(Debug::MESSAGE, "Initializing Window");
    constexpr int screenWidth = 1280;
    constexpr int screenHeight = 800;
    InitWindow(screenWidth, screenHeight, "Pong");
    SetTargetFPS(60);

    Debug::OutputMessage(Debug::MESSAGE, "Initializing Objects");
    Ball ball(Vector2{screenWidth/2, screenHeight/2}, Vector2{8, 8}, C_YELLOW);
    CPUPaddle compPaddle(Vector2{10, screenHeight/2 - 60}, 5);
    Paddle playerPaddle(Vector2{screenWidth - 35, screenHeight/2 - 60});
    vector<Paddle*> paddles;
    paddles.push_back(&playerPaddle);
    paddles.push_back(&compPaddle);

    Debug::OutputMessage(Debug::MESSAGE, "Entering Game Loop");
    while (!WindowShouldClose())
    {
        BeginDrawing();

        //Updates
        ball.Update(paddles);
        playerPaddle.Update();
        compPaddle.Update(&ball);
        ClearBackground(C_DARKGREEN);
        DrawRectangle(screenWidth/2, 0, screenWidth/2, screenHeight, C_GREEN);
        DrawCircle(screenWidth/2, screenHeight/2, 200, C_LIGHTGREEN);

        //Drawing
        DrawLineV(Vector2{screenWidth/2, 0}, Vector2{screenWidth/2, screenHeight}, WHITE);
        ball.Draw();
        for(Paddle* paddle : paddles)
            paddle->Draw();

        ScoreManager::getInstance().displayScore();

        EndDrawing();
    }
    Debug::OutputMessage(Debug::MESSAGE, "Ending Game Loop");
    Debug::OutputMessage(Debug::MESSAGE, "Closing Window");
    CloseWindow();
}