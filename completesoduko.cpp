#include <iostream>
#include <fstream>
#include <vector>
#include <stack>
#include <ctime>
#include <cstdlib>
#include <unordered_map>
#include <cstring>
#include <iomanip>
#include <chrono>
#include <thread>

using namespace std;

const int SIZE = 9;
const int EMPTY = 0;
const int EASY_TIME = 300;
const int MEDIUM_TIME = 180;
const int HARD_TIME = 120;
const int MAX_ERRORS = 3;

struct Move {
    int row, col, prevVal, newVal;
};

struct Player {
    string username;
    int score;
};

class Sudoku {
private:
    int grid[SIZE][SIZE];
    stack<Move> moveStack;
    chrono::steady_clock::time_point startTime;
    int timeLimit;
    unordered_map<string, int> scoreBoard;
    int errorCount;

public:
    Sudoku() : errorCount(0) {
        generateGrid();
    }

    void setDifficulty(int level) {
        if (level == 1) timeLimit = EASY_TIME;
        else if (level == 2) timeLimit = MEDIUM_TIME;
        else timeLimit = HARD_TIME;
        startTime = chrono::steady_clock::now();
    }

    void generateGrid() {
        int tempGrid[SIZE][SIZE] = {
            {5, 3, EMPTY, EMPTY, 7, EMPTY, EMPTY, EMPTY, EMPTY},
            {6, EMPTY, EMPTY, 1, 9, 5, EMPTY, EMPTY, EMPTY},
            {EMPTY, 9, 8, EMPTY, EMPTY, EMPTY, EMPTY, 6, EMPTY},
            {8, EMPTY, EMPTY, EMPTY, 6, EMPTY, EMPTY, EMPTY, 3},
            {4, EMPTY, EMPTY, 8, EMPTY, 3, EMPTY, EMPTY, 1},
            {7, EMPTY, EMPTY, EMPTY, 2, EMPTY, EMPTY, EMPTY, 6},
            {EMPTY, 6, EMPTY, EMPTY, EMPTY, EMPTY, 2, 8, EMPTY},
            {EMPTY, EMPTY, EMPTY, 4, 1, 9, EMPTY, EMPTY, 5},
            {EMPTY, EMPTY, EMPTY, EMPTY, 8, EMPTY, EMPTY, 7, 9}
        };
        memcpy(grid, tempGrid, sizeof(grid));
    }

    void printGrid() {
        cout << "\nSudoku Board:\n";
        for (int i = 0; i < SIZE; i++) {
            for (int j = 0; j < SIZE; j++) {
                if (grid[i][j] == EMPTY)
                    cout << " . ";
                else
                    cout << " " << grid[i][j] << " ";
            }
            cout << endl;
        }
    }

    void displayTimer() {
        auto elapsed = chrono::duration_cast<chrono::seconds>(chrono::steady_clock::now() - startTime).count();
        int remainingTime = timeLimit - elapsed;
        if (remainingTime <= 0) {
            cout << "Time's up! Game Over.\n";
            exit(0);
        }
        cout << "Time left: " << remainingTime << " seconds\n";
    }

    bool isValidMove(int row, int col, int num) {
        for (int x = 0; x < SIZE; x++) {
            if (grid[row][x] == num || grid[x][col] == num)
                return false;
        }
        int startRow = row - row % 3, startCol = col - col % 3;
        for (int i = 0; i < 3; i++)
            for (int j = 0; j < 3; j++)
                if (grid[i + startRow][j + startCol] == num)
                    return false;
        return true;
    }

    void makeMove(int row, int col, int num) {
        if (grid[row][col] != EMPTY) {
            cout << "Invalid move! Cell already filled.\n";
            return;
        }
        if (!isValidMove(row, col, num)) {
            cout << "Invalid number placement!\n";
            errorCount++;
            if (errorCount >= MAX_ERRORS) {
                cout << "Too many errors! Game Over.\n";
                exit(0);
            }
            return;
        }
        moveStack.push({row, col, grid[row][col], num});
        grid[row][col] = num;
    }

    void undoMove() {
        if (!moveStack.empty()) {
            Move lastMove = moveStack.top();
            moveStack.pop();
            grid[lastMove.row][lastMove.col] = lastMove.prevVal;
        } else {
            cout << "No moves to undo!\n";
        }
    }
};

void playGame() {
    Sudoku game;
    string username;
    int level, row, col, num;
    char choice;
    
    cout << "Enter username: ";
    cin >> username;
    cout << "Select difficulty (1-Easy, 2-Medium, 3-Hard): ";
    cin >> level;
    game.setDifficulty(level);
    
    while (true) {
        game.displayTimer();
        game.printGrid();
        cout << "Enter row (0-8), column (0-8) and number (1-9), 'u' to undo, 'q' to quit: ";
        cin >> choice;
        
        if (choice == 'u') {
            game.undoMove();
        } else if (choice == 'q') {
            cout << "Game exited.\n";
            exit(0);
        } else {
            row = choice - '0';
            cin >> col >> num;
            game.makeMove(row, col, num);
        }
        this_thread::sleep_for(chrono::seconds(1));
    }
}

int main() {
    cout << "Welcome to Console Sudoku!\n";
    playGame();
    return 0;
}
