#include <iostream>
#include <cstdlib>
#include <ctime>
#include <conio.h>
#include <Windows.h>
#include "Board.h"

using namespace std;

void fixConsole() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
}

void printBoard(const Board& board) {
    cout << "\n+----+----+----+----+" << endl;
    for (int r = 0; r < 4; ++r) {
        cout << "|";
        for (int c = 0; c < 4; ++c) {
            int val = board.getTile(r, c);
            if (val == 0) {
                cout << "    |";
            }
            else {
                cout << " " << val << " |";
            }
        }
        cout << "\n+----+----+----+----+" << endl;
    }
    cout << "Счет: " << board.getScore() << endl;
}

int main() {
    fixConsole();
    srand(static_cast<unsigned int>(time(nullptr)));

    Board board;
    board.spawnTile();
    board.spawnTile();

    bool gameOver = false;

    cout << "=== 2048 Game ===" << endl;
    cout << "Управление: W(вверх) A(влево) S(вниз) D(вправо) Q(выход)" << endl;

    while (!gameOver) {
        system("cls");
        cout << "=== 2048 Game ===" << endl;
        cout << "Управление: W(вверх) A(влево) S(вниз) D(вправо) Q(выход)" << endl;
        printBoard(board);

        char key = _getch();

        // Обработка стрелок
        if (key == -32 || key == 224) {
            key = _getch();
            switch (key) {
            case 72: board.moveUp(); break;
            case 80: board.moveDown(); break;
            case 75: board.moveLeft(); break;
            case 77: board.moveRight(); break;
            }
            continue;
        }

        // Обработка WASD
        switch (key) {
        case 'a': case 'A': board.moveLeft(); break;
        case 'd': case 'D': board.moveRight(); break;
        case 'w': case 'W': board.moveUp(); break;
        case 's': case 'S': board.moveDown(); break;
        case 'q': case 'Q':
            cout << "Выход из игры..." << endl;
            return 0;
        default: continue;
        }

        // Проверка победы
        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                if (board.getTile(r, c) == 2048) {
                    system("cls");
                    cout << "=== 2048 Game ===" << endl;
                    printBoard(board);
                    cout << "\nПОБЕДА! Вы набрали 2048!" << endl;
                    cout << "Итоговый счет: " << board.getScore() << endl;
                    cout << "Нажмите любую клавишу для выхода..." << endl;
                    _getch();
                    return 0;
                }
            }
        }

        // Проверка поражения
        if (!board.hasAvailableMoves()) {
            system("cls");
            cout << "=== 2048 Game ===" << endl;
            printBoard(board);
            cout << "\nИГРА ОКОНЧЕНА! Нет доступных ходов." << endl;
            cout << "Итоговый счет: " << board.getScore() << endl;
            cout << "Нажмите любую клавишу для выхода..." << endl;
            _getch();
            gameOver = true;
        }
    }

    return 0;
}