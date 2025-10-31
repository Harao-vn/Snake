#pragma once
#include "my_lib.hpp"
#include "cursor.hpp"

void drawBorder();

// ---------------- Vẽ khung ----------------
void drawBorder() {
    gotoxy(0, 0);
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    for (int y = 0; y < HEIGHT; y++) {
        gotoxy(0, y + 1);
        cout << "#";
        gotoxy(WIDTH + 1, y + 1);
        cout << "#";
    }
    gotoxy(0, HEIGHT + 1);
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
}
