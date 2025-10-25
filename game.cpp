// SpaceDodger.cpp
// Simple console game for Dev C++ (MinGW). No special setup required.
// Controls: A / D or Left Arrow / Right Arrow to move. Q to quit.
// Enjoy!

#include <iostream>
#include <conio.h>      // kbhit(), getch() - available in Dev C++
#include <windows.h>    // Sleep(), Beep(), system("cls")
#include <vector>
#include <ctime>
#include <cstdlib>
#include <string>

using namespace std;

// Game field dimensions (console characters)
const int FIELD_WIDTH  = 30;
const int FIELD_HEIGHT = 20;

struct Asteroid {
    int x, y;
    Asteroid(int x_, int y_) : x(x_), y(y_) {}
};

void clearScreen() {
    // Portable for Windows console used by Dev C++
    system("cls");
}

void drawFrame(const vector<Asteroid>& asteroids, int playerX, int score, int level, int lives) {
    // Prepare an empty field
    vector<string> field(FIELD_HEIGHT, string(FIELD_WIDTH, ' '));

    // Place asteroids
    for (const auto &a : asteroids) {
        if (a.y >= 0 && a.y < FIELD_HEIGHT && a.x >= 0 && a.x < FIELD_WIDTH) {
            field[a.y][a.x] = '*';
        }
    }

    // Place player (bottom row)
    int playerY = FIELD_HEIGHT - 1;
    if (playerX < 0) playerX = 0;
    if (playerX >= FIELD_WIDTH) playerX = FIELD_WIDTH - 1;
    field[playerY][playerX] = 'A'; // A = spaceship

    // Draw top border
    cout << "+" << string(FIELD_WIDTH, '-') << "+\n";

    // Draw field rows
    for (int r = 0; r < FIELD_HEIGHT; ++r) {
        cout << "|";
        cout << field[r];
        cout << "|\n";
    }

    // Draw bottom border and HUD
    cout << "+" << string(FIELD_WIDTH, '-') << "+\n";
    cout << "Score: " << score << "    Level: " << level << "    Lives: " << lives << "\n";
    cout << "Move: A/D or ?/?   Quit: Q\n";
}

// Play a short beep when scoring or colliding
void playToneScore() {
    // frequency (Hz), duration (ms)
    Beep(1000, 80);
}
void playToneCollision() {
    Beep(300, 220);
}

// Get arrow keys and a/d support
char getInputNonBlocking() {
    if (!_kbhit()) return 0;
    int ch = _getch();
    if (ch == 0 || ch == 224) {
        // special key (arrows, f1..)
        int ch2 = _getch();
        if (ch2 == 75) return 'L'; // left arrow
        if (ch2 == 77) return 'R'; // right arrow
        return 0;
    } else {
        // normal key
        return static_cast<char>(ch);
    }
}

int main() {
    srand((unsigned)time(nullptr));

    int playerX = FIELD_WIDTH / 2;
    vector<Asteroid> asteroids;
    int score = 0;
    int level = 1;
    int lives = 3;

    // Game speed parameters (milliseconds per frame). Lower = faster.
    int baseFrameDelay = 180; // initial
    int frameDelay = baseFrameDelay;
    int framesSinceSpawn = 0;
    int spawnInterval = 10; // frames between possible spawns (lower -> more spawns)

    bool running = true;
    int frames = 0;

    // Intro
    clearScreen();
    cout << "SPACE DODGER\n\n";
    cout << "Avoid the falling asteroids (*)!\n";
    cout << "Controls: A / D or Left / Right arrows. Press Q to quit.\n";
    cout << "Press any key to start...";
    _getch();

    // Main game loop
    while (running) {
        frames++;
        framesSinceSpawn++;

        // Difficulty scaling: increase level every 150 points
        level = 1 + score / 150;
        if (level < 1) level = 1;

        // Adjust speed and spawn based on level
        frameDelay = baseFrameDelay - (level - 1) * 12; // make faster each level
        if (frameDelay < 50) frameDelay = 50; // cap speed
        spawnInterval = max(3, 10 - (level - 1)); // spawn more often as level rises

        // Non-blocking input
        char in = getInputNonBlocking();
        if (in) {
            if (in == 'a' || in == 'A' || in == 'L') {
                playerX -= 1;
                if (playerX < 0) playerX = 0;
            } else if (in == 'd' || in == 'D' || in == 'R') {
                playerX += 1;
                if (playerX >= FIELD_WIDTH) playerX = FIELD_WIDTH - 1;
            } else if (in == 'q' || in == 'Q') {
                running = false;
                break;
            }
        }

        // Spawn new asteroid sometimes
        if (framesSinceSpawn >= spawnInterval) {
            framesSinceSpawn = 0;
            // spawn chance increases with level
            int chance = 60 - level * 4; // lower -> higher chance to spawn
            if (chance < 20) chance = 20;
            int roll = rand() % 100;
            if (roll >= chance) {
                int ax = rand() % FIELD_WIDTH;
                asteroids.emplace_back(ax, 0); // top row
            }
        }

        // Move asteroids down
        for (auto &a : asteroids) {
            a.y += 1;
        }

        // Remove asteroids that moved past bottom and add score
        for (int i = 0; i < (int)asteroids.size(); ) {
            if (asteroids[i].y >= FIELD_HEIGHT) {
                // asteroid passed player safely
                score += 10;
                playToneScore();
                // remove
                asteroids.erase(asteroids.begin() + i);
            } else ++i;
        }

        // Check collisions: any asteroid at player's position (bottom row)
        for (int i = 0; i < (int)asteroids.size(); ) {
            if (asteroids[i].y == FIELD_HEIGHT - 1 && asteroids[i].x == playerX) {
                // collision!
                playToneCollision();
                lives--;
                // delete collided asteroid
                asteroids.erase(asteroids.begin() + i);
                // slight penalty and temporary slowdown to give player breathing room
                score = max(0, score - 20);
                frameDelay += 30;
                if (lives <= 0) {
                    // game over
                    clearScreen();
                    cout << "GAME OVER\n";
                    cout << "Final Score: " << score << "   Reached Level: " << level << "\n";
                    cout << "Press R to play again or Q to quit.\n";
                    while (true) {
                        char c = _getch();
                        if (c == 'r' || c == 'R') {
                            // reset
                            playerX = FIELD_WIDTH / 2;
                            asteroids.clear();
                            score = 0;
                            level = 1;
                            lives = 3;
                            frames = 0;
                            framesSinceSpawn = 0;
                            frameDelay = baseFrameDelay;
                            break;
                        } else if (c == 'q' || c == 'Q') {
                            running = false;
                            break;
                        }
                    }
                    break; // break collision loop
                }
            } else ++i;
        }

        if (!running) break;

        // Draw
        clearScreen();
        drawFrame(asteroids, playerX, score, level, lives);

        // Small on-screen hint for extra challenge if high score
        if (score >= 300) {
            cout << "Challenge: asteroids fall faster now — keep dodging!\n";
        }

        // Wait according to current frame delay
        Sleep(frameDelay);
    }

    // Exit message
    clearScreen();
    cout << "Thanks for playing Space Dodger!\n";
    cout << "Final Score: " << score << "   Level: " << level << "\n";
    cout << "Goodbye.\n";
    // small beep to end
    Beep(600, 150);

    return 0;
}

