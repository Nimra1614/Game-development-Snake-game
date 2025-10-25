// snake.cpp
// Console Snake game — runs in Dev-C++ (no extra libraries)

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <ctime>
using namespace std;

bool gameOver;
const int width = 30;
const int height = 20;
int x, y;                 // snake head
int fruitX, fruitY;       // fruit position
int score;
int tailX[100], tailY[100];
int nTail;
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

void PlaceFruit() {
    bool ok;
    do {
        ok = true;
        fruitX = rand() % width;
        fruitY = rand() % height;
        // don't place on head
        if (fruitX == x && fruitY == y) ok = false;
        // don't place on tail
        for (int i = 0; i < nTail && ok; ++i)
            if (tailX[i] == fruitX && tailY[i] == fruitY) ok = false;
    } while (!ok);
}

void Setup() {
    gameOver = false;
    dir = STOP;
    x = width / 2;
    y = height / 2;
    nTail = 0;
    score = 0;
    srand((unsigned)time(0));
    PlaceFruit();
}

void Draw() {
    system("cls");
    // top wall
    for (int i = 0; i < width + 2; ++i) cout << "#";
    cout << "\n";

    for (int i = 0; i < height; ++i) {
        for (int j = 0; j < width; ++j) {
            if (j == 0) cout << "#";

            if (i == y && j == x) cout << "O";         // head
            else if (i == fruitY && j == fruitX) cout << "F"; // fruit
            else {
                bool printed = false;
                for (int k = 0; k < nTail; ++k) {
                    if (tailX[k] == j && tailY[k] == i) {
                        cout << "o";
                        printed = true;
                        break;
                    }
                }
                if (!printed) cout << " ";
            }

            if (j == width - 1) cout << "#";
        }
        cout << "\n";
    }

    // bottom wall
    for (int i = 0; i < width + 2; ++i) cout << "#";
    cout << "\n";

    cout << "Score: " << score << "\n";
    cout << "Use W A S D to move. Press X to quit.\n";
}

void Input() {
    if (_kbhit()) {
        char c = _getch();
        // accept uppercase or lowercase
        if (c >= 'A' && c <= 'Z') c = c - 'A' + 'a';
        switch (c) {
        case 'a': if (dir != RIGHT) dir = LEFT; break;
        case 'd': if (dir != LEFT)  dir = RIGHT; break;
        case 'w': if (dir != DOWN)  dir = UP; break;
        case 's': if (dir != UP)    dir = DOWN; break;
        case 'x': gameOver = true; break;
        default: break;
        }
    }
}

void Logic() {
    // move tail (from end to front)
    if (nTail > 0) {
        for (int i = nTail - 1; i > 0; --i) {
            tailX[i] = tailX[i - 1];
            tailY[i] = tailY[i - 1];
        }
        tailX[0] = x;
        tailY[0] = y;
    }

    // move head
    switch (dir) {
    case LEFT:  x--; break;
    case RIGHT: x++; break;
    case UP:    y--; break;
    case DOWN:  y++; break;
    default: break;
    }

    // wrap-around behavior
    if (x >= width) x = 0; else if (x < 0) x = width - 1;
    if (y >= height) y = 0; else if (y < 0) y = height - 1;

    // collision with tail -> game over
    for (int i = 0; i < nTail; ++i)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    // eating fruit
    if (x == fruitX && y == fruitY) {
        score += 10;
        ++nTail;
        // cap tail to array size to be safe
        if (nTail > 99) nTail = 99;
        PlaceFruit();
    }
}

void GameOverScreen() {
    system("cls");
    cout << "\n\n======== GAME OVER ========\n";
    cout << "Your final score: " << score << "\n";
    cout << "===========================\n\n";
    cout << "Press 'R' to restart or 'Q' to quit.\n";

    while (true) {
        char choice = _getch();
        // normalize to lowercase
        if (choice >= 'A' && choice <= 'Z') choice = choice - 'A' + 'a';
        if (choice == 'r') {
            Setup();
            return;
        } else if (choice == 'q') {
            exit(0);
        }
    }
}

int main() {
    Setup();
    while (true) {
        while (!gameOver) {
            Draw();
            Input();
            Logic();
            Sleep(100); // delay in milliseconds — change to speed up/slow down
        }
        GameOverScreen(); // on return, game will restart
    }
    return 0;
}

