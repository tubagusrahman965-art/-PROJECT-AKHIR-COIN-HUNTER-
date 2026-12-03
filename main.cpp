#include <ncurses.h>
#include <iostream>
#include <vector>
#include <string>

using namespace std;

const int ROWS = 15;
const int GAME_COLS = 31;

int playerX = 1;
int playerY = 1;

int score = 0;
int currentLevel = 1;
int coinsLeft = 0;

bool gameRunning = true;
bool levelComplete = false;

vector<string> createMaze(int level) {

    vector<string> maze(ROWS, string(COLS, '.'));

    for (int i = 0; i < ROWS; i++) {
        maze[i][0] = '#';
        maze[i][COLS - 1] = '#';
    }

    for (int j = 0; j < COLS; j++) {
        maze[0][j] = '#';
        maze[ROWS - 1][j] = '#';
    }

    int gaps[3][3] = {
        {3, 7, 11},
        {5, 9, 2},
        {10, 4, 8}
    };

    int wallColumns[3] = {7, 14, 21};

    for (int wall = 0; wall < 3; wall++) {

        for (int row = 1; row < ROWS - 1; row++) {

            if (row != gaps[level - 1][wall]) {
                maze[row][wallColumns[wall]] = '#';
            }
        }
    }
    
     maze[1][1] = 'S';

    maze[13][29] = 'E';

    if (level == 1) {

        maze[2][3] = '$';
        maze[5][4] = '$';
        maze[5][10] = '$';
        maze[10][11] = '$';
        maze[8][17] = '$';
        maze[12][25] = '$';

    }
    else if (level == 2) {

        maze[2][3] = '$';
        maze[11][4] = '$';
        maze[7][10] = '$';
        maze[2][11] = '$';
        maze[8][17] = '$';
        maze[12][25] = '$';
        maze[3][26] = '$';

    }
    else {

        maze[2][3] = '$';
        maze[11][4] = '$';
        maze[7][10] = '$';
        maze[2][11] = '$';
        maze[8][17] = '$';
        maze[3][18] = '$';
        maze[12][25] = '$';
        maze[3][26] = '$';

    }

    return maze;
}

void showMenu() {

    clear();

    mvprintw(3, 10, "================================");
    mvprintw(5, 17, "COIN HUNTER");
    mvprintw(7, 10, "================================");

    mvprintw(10, 13, "1. START GAME");
    mvprintw(11, 13, "2. HOW TO PLAY");
    mvprintw(12, 13, "3. EXIT");

    mvprintw(15, 8, "Pilih menu menggunakan keyboard");

    refresh();
}

void showHelp() {

    clear();

    mvprintw(3, 12, "CARA BERMAIN");

    mvprintw(6, 8, "W / Panah Atas    : Bergerak ke atas");
    mvprintw(7, 8, "S / Panah Bawah   : Bergerak ke bawah");
    mvprintw(8, 8, "A / Panah Kiri    : Bergerak ke kiri");
    mvprintw(9, 8, "D / Panah Kanan   : Bergerak ke kanan");

    mvprintw(11, 8, "P : Pause");
    mvprintw(12, 8, "Q : Kembali ke menu");

    mvprintw(15, 8, "Kumpulkan semua koin ($).");
    mvprintw(16, 8, "Temukan pintu keluar (E).");

    mvprintw(19, 8, "Tekan tombol apa saja untuk kembali.");

    refresh();

    getch();
}