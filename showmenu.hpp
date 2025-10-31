#pragma once
#include "my_lib.hpp"

void menu();

void menu()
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