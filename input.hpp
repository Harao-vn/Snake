#pragma once
#include "my_lib.hpp"

void input(string &state, int &dx, int &dy, bool &cur);

// ---------------- Nhập phím ----------------
void input(string &state, int &dx, int &dy, bool &cur) {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == -32) ch = _getch();
        switch (ch) {
            case 72: if (dy != 1) { dx = 0; dy = -1; } break;
            case 80: if (dy != -1) { dx = 0; dy = 1; } break;
            case 75: if (dx != 1) { dx = -1; dy = 0; } break;
            case 77: if (dx != -1) { dx = 1; dy = 0; } break;
            case 27: cur = true; break; // esc de thoat
            case 'p':
                if(state == "PLAYING") state = "PAUSE";
                else if (state == "PAUSE") state = "PLAYING";
        }
    }
}