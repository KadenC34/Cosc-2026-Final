
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <fstream>
#include <cstdlib>

using namespace std;

// Game Configuration
bool gameOver;
bool gameWon;
bool quit;

const int width = 20;
const int height = 17;

int headX, headY, fruitX, fruitY, score;
int gameSpeed = 100;
int highScore = 0;

enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
eDirection dir;

// Snake Body
struct Position {
    int x;
    int y;
};

vector<Position> tail;

// Check whether a position is occupied by the snake
bool IsSnakePosition(int x, int y) {
    if (headX == x && headY == y) {
        return true;
    }

    for (int i = 0; i < tail.size(); i++) {
        if (tail[i].x == x && tail[i].y == y) {
            return true;
        }
    }

    return false;
}

// Spawn fruit in an unoccupied location
bool SpawnFruit() {
    vector<Position> availableSpaces;

    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            if (!IsSnakePosition(x, y)) {
                availableSpaces.push_back({ x, y });
            }
        }
    }

    if (availableSpaces.empty()) {
        return false;
    }

    int randomIndex = rand() % availableSpaces.size();

    fruitX = availableSpaces[randomIndex].x;
    fruitY = availableSpaces[randomIndex].y;

    return true;
}

// Load saved high score
void LoadHighScore() {
    ifstream file("snake_highscore.txt");

    if (file.is_open()) {
        file >> highScore;
        file.close();
    }
}

// Save high score to a file
void SaveHighScore() {
    if (score > highScore) {
        highScore = score;

        ofstream file("snake_highscore.txt");

        if (file.is_open()) {
            file << highScore;
            file.close();
        }
    }
}

// Select game difficulty
void ChooseDifficulty() {
    char choice;

    system("cls");

    cout << "====================" << endl;
    cout << "   SNAKE DIFFICULTY " << endl;
    cout << "====================" << endl;
    cout << "1. Easy" << endl;
    cout << "2. Normal" << endl;
    cout << "3. Hard" << endl;

    cout << "\nChoose difficulty: ";

    while (true) {
        choice = _getch();

        switch (choice) {
        case '1':
            gameSpeed = 150;
            cout << "Easy" << endl;
            return;

        case '2':
            gameSpeed = 100;
            cout << "Normal" << endl;
            return;

        case '3':
            gameSpeed = 60;
            cout << "Hard" << endl;
            return;
        }
    }
}

// Original Setup function with added initialization
void Setup() {
    gameOver = false;
    gameWon = false;
    quit = false;

    dir = STOP;

    headX = width / 2;
    headY = height / 2;

    score = 0;
    tail.clear();

    SpawnFruit();
}

// Original Draw function with high score display
void Draw() {
    COORD cursorPosition;
    cursorPosition.X = 0;
    cursorPosition.Y = 0;

    SetConsoleCursorPosition(
        GetStdHandle(STD_OUTPUT_HANDLE),
        cursorPosition
    );

    for (int i = 0; i < width + 2; i++) {
        cout << "#";
    }
    cout << endl;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {

            if (j == 0) {
                cout << "#";
            }

            if (i == headY && j == headX) {
                cout << "O";
            }
            else if (i == fruitY && j == fruitX) {
                cout << "X";
            }
            else {
                bool printTail = false;

                for (int k = 0; k < tail.size(); k++) {
                    if (tail[k].x == j && tail[k].y == i) {
                        cout << "o";
                        printTail = true;
                        break;
                    }
                }

                if (!printTail) {
                    cout << " ";
                }
            }

            if (j == width - 1) {
                cout << "#";
            }
        }

        cout << endl;
    }

    for (int i = 0; i < width + 2; i++) {
        cout << "#";
    }

    cout << endl;

    cout << "Score: " << score;
    cout << "     High Score: " << highScore << "     " << endl;
    cout << "Controls: W A S D | X to quit" << endl;
}

// Original Input function
void Input() {
    if (_kbhit()) {
        switch (_getch()) {
        case 'a':
        case 'A':
            if (dir != RIGHT) dir = LEFT;
            break;

        case 'd':
        case 'D':
            if (dir != LEFT) dir = RIGHT;
            break;

        case 'w':
        case 'W':
            if (dir != DOWN) dir = UP;
            break;

        case 's':
        case 'S':
            if (dir != UP) dir = DOWN;
            break;

        case 'x':
        case 'X':
            gameOver = true;
            quit = true;
            break;
        }
    }
}

// Original Logic function with improved snake movement
void Logic() {
    if (dir == STOP) {
        return;
    }

    bool ateFruit = (headX == fruitX && headY == fruitY);

    Position previousHead = { headX, headY };

    if (!ateFruit && !tail.empty()) {
        tail.pop_back();
    }

    tail.insert(tail.begin(), previousHead);

    switch (dir) {
    case LEFT:
        headX--;
        break;

    case RIGHT:
        headX++;
        break;

    case UP:
        headY--;
        break;

    case DOWN:
        headY++;
        break;

    default:
        break;
    }

    // Wall collision detection
    if (headX >= width || headX < 0 ||
        headY >= height || headY < 0) {
        gameOver = true;
        return;
    }

    // Self collision detection
    for (int i = 0; i < tail.size(); i++) {
        if (tail[i].x == headX && tail[i].y == headY) {
            gameOver = true;
            return;
        }
    }

    // Fruit collection
    if (ateFruit) {
        score += 100;

        if (!SpawnFruit()) {
            gameWon = true;
            gameOver = true;
        }
    }
}

// Display game over screen
void GameOverScreen() {
    system("cls");

    cout << "====================" << endl;

    if (gameWon) {
        cout << "     YOU WIN!       " << endl;
    }
    else {
        cout << "     GAME OVER      " << endl;
    }

    cout << "====================" << endl;

    cout << "Final Score: " << score << endl;
    cout << "High Score: " << highScore << endl;

    cout << "\nPress R to restart or X to exit." << endl;
}

// Main Game
int main() {
    srand(static_cast<unsigned int>(time(NULL)));

    LoadHighScore();

    HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(out, &cursorInfo);

    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(out, &cursorInfo);

    bool playAgain = true;

    while (playAgain) {

        ChooseDifficulty();

        Setup();

        while (!gameOver) {
            Draw();
            Input();
            Logic();

            Sleep(gameSpeed);
        }

        SaveHighScore();

        GameOverScreen();

        if (quit) {
            playAgain = false;
        }
        else {
            char choice = _getch();

            if (choice != 'r' && choice != 'R') {
                playAgain = false;
            }
        }
    }

    cursorInfo.bVisible = true;
    SetConsoleCursorInfo(out, &cursorInfo);

    system("cls");

    cout << "Thanks for playing!" << endl;

    return 0;
}
