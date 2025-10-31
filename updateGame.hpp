#pragma once
#include "my_lib.hpp"
#include "cursor.hpp"

void update(int &Length, point snake[], point &food, int dx, int dy, bool &cur);

void update(int &Length, point snake[], point &food, int dx, int dy, bool &cur)
{
    point last = snake[Length - 1]; // lưu đuôi cũ

    // di chuyển thân
    for (int i = Length - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    // di chuyển đầu
    snake[0].x += dx;
    snake[0].y += dy;

    // kiểm tra va chạm
    if (snake[0].x < 0 || snake[0].x >= WIDTH || snake[0].y < 0 || snake[0].y >= HEIGHT)
        cur = true;
    for (int i = 1; i < Length; i++)
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y)
            cur = true;

    // ăn mồi
    if (snake[0].x == food.x && snake[0].y == food.y) {
        Length++;
        snake[Length - 1] = last; // thêm phần đuôi mới
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;
    } else {
        // xóa đuôi cũ (chỉ xóa 1 ô)
        gotoxy(last.x + 1, last.y + 1);
        cout << " ";
    }

    // vẽ đầu mới
    gotoxy(snake[0].x + 1, snake[0].y + 1);
    cout << "O";

    // vẽ mồi
    gotoxy(food.x + 1, food.y + 1);
    cout << "*";

}
