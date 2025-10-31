#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
#include <cstdlib>
#include <fstream>
#include "updateGame.hpp"
#include "my_lib.hpp"
#include "cursor.hpp"
using namespace std;

#define WIDTH 40
#define HEIGHT 20

point snake[100];
int snakeLength;
point food;
int dx, dy;
bool endGame;
int highScore = 0;
string state = "MENU";

void showmenu()
{
    cout << "=================================\n";
    cout << "          Game Ran san moi\n";
    cout << "=================================\n";
    cout << "Phim dieu khien:\n";
    cout << "  Mui ten len, xuong, sang trai, sang phai  : Di chuyen\n";
    cout << "  P        : Tam dung / Tiep tuc\n";
    cout << "  ESC      : Thoat\n";
    cout << "\nNhan phim bat ky de bat dau...\n";
    _getch();
}

// ---------------- Khởi tạo ----------------
void initGame() {
    snakeLength = 3;
    snake[0] = { WIDTH / 2, HEIGHT / 2 };
    snake[1] = { WIDTH / 2 - 1, HEIGHT / 2 };
    snake[2] = { WIDTH / 2 - 2, HEIGHT / 2 };
    dx = 1; dy = 0;
    srand(time(NULL));
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
    endGame = false;

    // đọc điểm cao nhất
    ifstream fin("highscore.txt");
    if (fin.is_open()) fin >> highScore;
    else highScore = 0;
    fin.close();

    hideCursor();
}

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

// ---------------- Cập nhật và vẽ ----------------
void drawFrame() {
    gotoxy(0, HEIGHT + 3);
    int score = (snakeLength - 3) * 10;
    cout << "Score: " << score << "   High Score: " << highScore << "      ";
}

void updateGame() {
    point last = snake[snakeLength - 1]; // lưu đuôi cũ

    // di chuyển thân
    for (int i = snakeLength - 1; i > 0; i--) {
        snake[i] = snake[i - 1];
    }

    // di chuyển đầu
    snake[0].x += dx;
    snake[0].y += dy;

    // kiểm tra va chạm
    if (snake[0].x < 0 || snake[0].x >= WIDTH || snake[0].y < 0 || snake[0].y >= HEIGHT)
        endGame = true;
    for (int i = 1; i < snakeLength; i++)
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y)
            endGame = true;

    // ăn mồi
    if (snake[0].x == food.x && snake[0].y == food.y) {
        snakeLength++;
        snake[snakeLength - 1] = last; // thêm phần đuôi mới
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

    drawFrame();
}


// ---------------- Nhập phím ----------------
void input() {
//    endGame = false;
    if (_kbhit()) {
        char ch = _getch();
        if (ch == -32) ch = _getch();
        switch (ch) {
            case 72: if (dy != 1) { dx = 0; dy = -1; } break;
            case 80: if (dy != -1) { dx = 0; dy = 1; } break;
            case 75: if (dx != 1) { dx = -1; dy = 0; } break;
            case 77: if (dx != -1) { dx = 1; dy = 0; } break;
            case 27: endGame = true; break; // esc de thoat
            case 'p':
                if(state == "PLAYING") state = "PAUSE";
                else if (state == "PAUSE") state = "PLAYING";
        }
    }
}

// ---------------- Main ----------------
int main() {

    bool first = true;

    while(!endGame)
    {
        if(state == "MENU")
        {
            if(first)
            {
                showmenu();
                first = false;
            }
            initGame();
            system("cls");
            drawBorder();
            drawFrame();

            // vẽ rắn và mồi ban đầu
            for (int i = 0; i < snakeLength; i++) {
                gotoxy(snake[i].x + 1, snake[i].y + 1);
                cout << "O";
            }
            gotoxy(food.x + 1, food.y + 1);
            cout << "*";

            state = "PLAYING";
        }

        if(state == "PLAYING")
        {
            for(int i = WIDTH + 10; i <= WIDTH + 24; i ++)
            {
                gotoxy(i, HEIGHT/2);
                cout << " ";
            }

            input();
            update(snakeLength, snake, food, dx, dy, endGame);
            drawFrame();
            //updateGame();
            Sleep(150);
            if(endGame) state = "GAMEOVER";
            gotoxy(WIDTH + 20, HEIGHT / 2 + 5);
            cout << snakeLength;
        }

        if(state == "PAUSE")
        {
            gotoxy(WIDTH + 10, HEIGHT / 2);
            cout << "== TAM DUNG ==";
            input();
            Sleep(150);
        }

        if(state == "GAMEOVER")
        {

            int score = (snakeLength - 3) * 10;
            gotoxy(0, HEIGHT + 5);
            cout << "\nGame Over! Final Score: " << score << endl;

            if (score > highScore) {
                ofstream fout("highscore.txt");
                fout << score;
                fout.close();
                cout << "New High Score!" << endl;
            } else {
                cout << "High Score remains: " << highScore << endl;
            }
            cout << "\nNhan phim bat ky de choi lai hoac ESC de thoat...";
            char c = _getch();
            if (c == 27) break;
            else
            {
                state = "MENU";
                endGame = false;
            }

        }
    }
    return 0;
}
