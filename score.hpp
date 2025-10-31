#pragma once
#include "my_lib.hpp"
#include "cursor.hpp"

void score(int snakeLength, int highScore);

void score(int snakeLength, int highScore)
{
    gotoxy(0, HEIGHT + 3);
    int score = (snakeLength - 3) * 10;
    cout << "Score: " << score << "   High Score: " << highScore << "      ";
}
