#pragma once
#include "my_lib.hpp"
#include "cursor.hpp"

void initGame(int &Length, point snake[], point &food, bool &cur);

void initGame(int &Length, point snake[], point &food, bool &cur)
{
    Length = 3;
    snake[0] = { WIDTH / 2, HEIGHT / 2 };
    snake[1] = { WIDTH / 2 - 1, HEIGHT / 2 };
    snake[2] = { WIDTH / 2 - 2, HEIGHT / 2 };
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
    cur = false;

    hideCursor();
}