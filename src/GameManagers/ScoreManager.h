#pragma once

class ScoreManager {
private:
    int cpuScore = 0;
    int playerScore = 0;

    ScoreManager() = default;  // private constructor

public:
    static ScoreManager& getInstance() {
        static ScoreManager instance;  // guaranteed single instance
        return instance;
    }

    void Score(bool playerScored) {
        if (playerScored) playerScore++;
        else cpuScore++;
    }

    int getScore(bool bplayerScore) const {
        return bplayerScore ? playerScore : cpuScore;
    }

    void displayScore()
    {
        DrawText(TextFormat("%i", ScoreManager::getInstance().getScore(false)), GetScreenWidth()*.25 - 20, 20, 80, WHITE);
        DrawText(TextFormat("%i", ScoreManager::getInstance().getScore(true)), GetScreenWidth()*.75 - 20, 20, 80, WHITE);
    }

    ScoreManager(const ScoreManager&) = delete;            // prevent copies
    void operator=(const ScoreManager&) = delete;
};
