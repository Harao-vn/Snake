// main.cpp
#include "my_lib.hpp"
#include "showmenu.hpp"
#include "score.hpp"
#include "border.hpp"
#include "input.hpp"
#include "init.hpp"
#include "updateGame.hpp"
#include "cursor.hpp"

point snake[100];
int snakeLength;
point food;
int dx = 1, dy = 0;
bool endGame;
int highScore;
string state = "MENU";

void get_highscore()
{
    // đọc điểm cao nhất
    ifstream fin("highscore.txt");
    if (fin.is_open()) fin >> highScore;
    else highScore = 0;
    fin.close();
}

int main() {

    get_highscore();

    bool first = true;

    while(!endGame)
    {
        if(state == "MENU")
        {
            if(first)
            {
                menu();
                first = false;
            }
            srand(time(0));
            initGame(snakeLength, snake, food, endGame);
            get_highscore();
            system("cls");
            drawBorder();
            score(snakeLength, highScore);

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
            
            srand(time(0));
            input(state, dx, dy, endGame);
            update(snakeLength, snake, food, dx, dy, endGame);
            score(snakeLength, highScore);
            Sleep(150);
            if(endGame) state = "GAMEOVER";
            gotoxy(WIDTH + 20, HEIGHT / 2 + 5);
            cout << snakeLength;
        }

        if(state == "PAUSE")
        {
            gotoxy(WIDTH + 10, HEIGHT / 2);
            cout << "== TAM DUNG ==";
            input(state, dx, dy, endGame);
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
