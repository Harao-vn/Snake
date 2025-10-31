#pragma once
#include <windows.h>

void gotoxy(int x, int y);

void hideCursor();

// ---------------- Di chuyển con trỏ ----------------
void gotoxy(int x, int y)
{
    COORD pos = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), pos);
}

// ---------------- Ẩn con trỏ ----------------
void hideCursor() {
    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);
    cursorInfo.bVisible = FALSE; // ẩn con trỏ
    SetConsoleCursorInfo(out, &cursorInfo);
}