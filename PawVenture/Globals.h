#pragma once

const int WIN_WIDTH = 1280, WIN_HEIGHT = 670;
const float SCALE_FACTOR = 1.5f;

struct GameplayStats {
    int score = 0;
    int coins = 0;
    int fish = 0;
    bool isGameOver = false;
};