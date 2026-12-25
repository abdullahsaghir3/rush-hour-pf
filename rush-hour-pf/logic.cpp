// ============================================================
//  logic.cpp    Rush Hour Core Game Logic
//  Department of Computing
//
//  Contains only non-rendering state and gameplay logic:
//  - Board & entity occupancy queries
//  - Taxi & traffic movement, collisions, and overtake scoring
//  - Obstacle/passenger/car spawning and delivery flow
//  - Match timer & high-score file I/O
//  - Keyboard input callbacks
//
//  Rendering functions, color arrays, and GameDisplay()
//  belong in drawing.cpp. No bonus.cpp code is included.
// ============================================================

#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <cstdlib>

using namespace std;

// ============================================================
//  GLOBAL GAME STATE
// ============================================================

// Leaderboard (top 5 entries)
const int MAX_HS = 5;
string hsNames[MAX_HS];
int    hsScores[MAX_HS];
int    hsCount = 0;

// Legacy/demo car state (kept for movement compatibility)
int  carX = 400;
int  carY = 400;
bool movingLeft = true;

// Player & taxi state
int  score = 0;
int  lastTaxiMove = 0;      // Timestamp (ms) of last accepted move
int  taxiRow = 0;           // Top row
int  taxiCol = 0;           // Left column (top-left start)
bool taxiIsYellow = true;   // True = faster yellow taxi, false = slower red taxi
bool justCollided = false;  // Prevents repeated collision penalties on held keys

// Obstacles & passengers
const int NUM_OBSTACLES  = 6;
const int MAX_PASSENGERS = 5;
int obsRow[NUM_OBSTACLES];
int obsCol[NUM_OBSTACLES];
int obsType[NUM_OBSTACLES]; // 0 = tree, 1 = box
int obstacleCount = 0;

int* passRow = NULL;
int* passCol = NULL;
int  passengerCount = 0;

// Traffic cars (0 = up, 1 = down, 2 = left, 3 = right)
const int MAX_CARS     = 40;
const int INITIAL_CARS = 4;
int carRow[MAX_CARS];
int carCol[MAX_CARS];
int carDir[MAX_CARS];
int carCount = 0;

int tickCount = 0;          // Incremented by external Timer callback
int carMoveEvery = 6;       // Traffic advances once every N ticks
int DR[4] = {-1, 1, 0, 0};
int DC[4] = {0, 0, -1, 1};

// Board dimensions & layout metrics
const int ROWS = 20;
const int COLS = 20;
const int CELL = 40;
const int BOARD_X = 10;
const int BOARD_Y = 10;

// Delivery state
bool hasPassenger = false;
int  destRow = 0;
int  destCol = 0;
int  deliveries = 0;

// Match timer (3 minutes)
const int GAME_LENGTH = 180;
int  gameStartTime = 0;
bool gameOver = false;

// Screen state & player name
const int SCREEN_MENU        = 0;
const int SCREEN_LEADERBOARD = 1;
const int SCREEN_TAXI        = 2;
const int SCREEN_NAME        = 3;
const int SCREEN_PLAY        = 4;
int screen = SCREEN_MENU;
string playerName = "";

// 0 = road, 1 = building
int board[ROWS][COLS] = {
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,1,1,1, 0,0,0,0,1, 1,1,1,1,1, 1,1,1,1,1},
    {0,0,0,0,0, 0,0,1,0,0, 0,0,0,1,0, 0,0,0,1,0},
    {0,0,0,0,0, 0,0,1,0,0, 0,0,0,1,0, 0,0,0,1,0},
    {0,0,1,1,0, 1,1,1,0,0, 0,0,0,1,1, 1,1,0,1,0},
    {0,0,0,1,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,1,0},
    {0,0,0,1,0, 0,0,0,0,1, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,1, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,1,1,1, 0,0,0,1,1, 1,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,1,1,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,1,1,1},
    {0,0,1,1,0, 0,0,1,1,1, 1,1,0,0,0, 0,0,0,0,0},
    {0,0,1,1,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,1,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,1,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 1,1,0,0,0, 0,0,0,0,0, 0,0,1,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,1,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0},
    {0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0, 0,0,0,0,0}
};

// ============================================================
//  MEMORY MANAGEMENT
// ============================================================

void allocateMemory() {
    passRow = new int[MAX_PASSENGERS];
    passCol = new int[MAX_PASSENGERS];
}

void freeMemory() {
    delete[] passRow;
    delete[] passCol;
    passRow = NULL;
    passCol = NULL;
}
 // ============================================================
//  ENTITY & DIRECTION QUERIES
// ============================================================

int obstacleAt(int r, int c) {
    for (int i = 0; i < obstacleCount; i++)
        if (obsRow[i] == r && obsCol[i] == c)
            return i;
    return -1;
}

int passengerAt(int r, int c) {
    for (int i = 0; i < passengerCount; i++)
        if (passRow[i] == r && passCol[i] == c)
            return i;
    return -1;
}

int carAt(int r, int c) {
    for (int i = 0; i < carCount; i++)
        if (carRow[i] == r && carCol[i] == c)
            return i;
    return -1;
}

// Maps (dRow, dCol) to direction: 0=up, 1=down, 2=left, 3=right
int dirOf(int dRow, int dCol) {
    if (dRow == -1) return 0;
    if (dRow == 1)  return 1;
    if (dCol == -1) return 2;
    return 3;
}

// True if a car is beside (r, c) on the perpendicular axis moving the same way
bool carBeside(int r, int c, int dRow, int dCol) {
    int d = dirOf(dRow, dCol);
    int a, b;

    if (dRow != 0) {
        a = carAt(r, c - 1);
        b = carAt(r, c + 1);
    } else {
        a = carAt(r - 1, c);
        b = carAt(r + 1, c);
    }

    if (a != -1 && carDir[a] == d) return true;
    if (b != -1 && carDir[b] == d) return true;
    return false;
}

// ============================================================
//  MOVEMENT & COLLISIONS
// ============================================================

void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;
        if (carX < 100) movingLeft = false;
    } else {
        carX += 10;
        if (carX > 900) movingLeft = true;
    }
}

void moveTaxi(int dRow, int dCol) {
    if (screen != SCREEN_PLAY || gameOver) return;

    int now = glutGet(GLUT_ELAPSED_TIME);
    int delay = taxiIsYellow ? 100 : 200;
    if (now - lastTaxiMove < delay) return;
    lastTaxiMove = now;

    int newRow = taxiRow + dRow;
    int newCol = taxiCol + dCol;

    if (newRow < 0 || newRow >= ROWS || newCol < 0 || newCol >= COLS)
        return;
    if (board[newRow][newCol] == 1)
        return;

    if (passengerAt(newRow, newCol) != -1) {
        if (!justCollided) score -= 5;
        justCollided = true;
        return;
    }

    if (obstacleAt(newRow, newCol) != -1) {
        if (!justCollided)
            score -= taxiIsYellow ? 4 : 2;
        justCollided = true;
        return;
    }

    if (carAt(newRow, newCol) != -1) {
        if (!justCollided)
            score -= taxiIsYellow ? 2 : 3;
        justCollided = true;
        return;
    }

    bool besideBefore = carBeside(taxiRow, taxiCol, dRow, dCol);

    taxiRow = newRow;
    taxiCol = newCol;
    justCollided = false;

    if (!besideBefore && carBeside(taxiRow, taxiCol, dRow, dCol))
        score += 1;
}

bool isCellFree(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (board[r][c] == 1) return false;
    if (r == taxiRow && c == taxiCol) return false;

    for (int i = 0; i < obstacleCount; i++)
        if (obsRow[i] == r && obsCol[i] == c) return false;

    for (int i = 0; i < passengerCount; i++)
        if (passRow[i] == r && passCol[i] == c) return false;

    if (hasPassenger && r == destRow && c == destCol) return false;
    if (carAt(r, c) != -1) return false;
    return true;
}

// ============================================================
//  SPAWNING & TRAFFIC AI
// ============================================================

void placeObstacles() {
    obstacleCount = 0;
    for (int i = 0; i < NUM_OBSTACLES; i++) {
        int r, c;
        do {
            r = GetRandInRange(0, ROWS);
            c = GetRandInRange(0, COLS);
        } while (!isCellFree(r, c));

        obsRow[obstacleCount]  = r;
        obsCol[obstacleCount]  = c;
        obsType[obstacleCount] = i % 2;
        obstacleCount++;
    }
}
void placePassengers() {
    int target = GetRandInRange(3, 6);
    passengerCount = 0;
    for (int i = 0; i < target; i++) {
        int r, c;
        do {
            r = GetRandInRange(0, ROWS);
            c = GetRandInRange(0, COLS);
        } while (!isCellFree(r, c));

        passRow[passengerCount] = r;
        passCol[passengerCount] = c;
        passengerCount++;
    }
}

void addCar() {
    if (carCount >= MAX_CARS) return;
    int r, c;
    do {
        r = GetRandInRange(0, ROWS);
        c = GetRandInRange(0, COLS);
    } while (!isCellFree(r, c));

    carRow[carCount] = r;
    carCol[carCount] = c;
    carDir[carCount] = GetRandInRange(0, 4);
    carCount++;
}

bool carCanEnter(int r, int c) {
    if (r < 0 || r >= ROWS || c < 0 || c >= COLS) return false;
    if (board[r][c] == 1)             return false;
    if (obstacleAt(r, c) != -1)       return false;
    if (carAt(r, c) != -1)            return false;
    if (r == taxiRow && c == taxiCol) return false;
    return true;
}

void moveCars() {
    for (int i = 0; i < carCount; i++) {
        for (int attempt = 0; attempt < 10; attempt++) {
            int newR = carRow[i] + DR[carDir[i]];
            int newC = carCol[i] + DC[carDir[i]];

            if (carCanEnter(newR, newC)) {
                carRow[i] = newR;
                carCol[i] = newC;
                break;
            }
            carDir[i] = GetRandInRange(0, 4);
        }
    }
}

// ============================================================
//  PASSENGER PICKUP & DROP-OFF
// ============================================================

void addPassenger() {
    if (passengerCount >= MAX_PASSENGERS) return;
    int r, c;
    do {
        r = GetRandInRange(0, ROWS);
        c = GetRandInRange(0, COLS);
    } while (!isCellFree(r, c));

    passRow[passengerCount] = r;
    passCol[passengerCount] = c;
    passengerCount++;
}

void removePassenger(int i) {
    if (i < 0 || i >= passengerCount) return;
    passRow[i] = passRow[passengerCount - 1];
    passCol[i] = passCol[passengerCount - 1];
    passengerCount--;
}

void pickDestination(int pickRow, int pickCol) {
    int r, c;
    do {
        r = GetRandInRange(0, ROWS);
        c = GetRandInRange(0, COLS);
    } while (board[r][c] == 1
             || obstacleAt(r, c) != -1
             || passengerAt(r, c) != -1
             || (r == pickRow && c == pickCol)
             || carAt(r, c) != -1
             || (r == taxiRow && c == taxiCol));
    destRow = r;
    destCol = c;
}

void tryPickup() {
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};

    for (int k = 0; k < 4; k++) {
        int r = taxiRow + dr[k];
        int c = taxiCol + dc[k];
        if (r < 0 || r >= ROWS || c < 0 || c >= COLS) continue;

        int i = passengerAt(r, c);
        if (i != -1) {
            removePassenger(i);
            hasPassenger = true;
            pickDestination(r, c);
            addPassenger();
            return;
        }
    }
}

void tryDrop() {
    if (taxiRow == destRow && taxiCol == destCol) {
        score += 10;
        deliveries++;

        if (deliveries % 2 == 0) {
            addCar();
            if (carMoveEvery > 2) carMoveEvery--;
        }

        hasPassenger = false;
    }
}

// ============================================================
//  TIMER & MATCH LIFECYCLE
// ============================================================

int secondsLeft() {
    int elapsed = (glutGet(GLUT_ELAPSED_TIME) - gameStartTime) / 1000;
    int left = GAME_LENGTH - elapsed;
    return left < 0 ? 0 : left;
}

string timeText() {
    int t = secondsLeft();
    int minutes = t / 60;
    int seconds = t % 60;
    string sec = Num2Str(seconds);
    if (seconds < 10) sec = "0" + sec;
    return Num2Str(minutes) + ":" + sec;
}
void startGame() {
    score = 0;
    deliveries = 0;
    gameOver = false;
    hasPassenger = false;
    justCollided = false;
    carMoveEvery = 6;
    tickCount = 0;
    lastTaxiMove = 0;

    taxiRow = 0;
    taxiCol = 0;

    carCount = 0;
    obstacleCount = 0;
    passengerCount = 0;

    placeObstacles();
    placePassengers();
    for (int i = 0; i < INITIAL_CARS; i++) addCar();

    gameStartTime = glutGet(GLUT_ELAPSED_TIME);
    screen = SCREEN_PLAY;
}

// ============================================================
//  LEADERBOARD FILE I/O
// ============================================================

void loadHighScores() {
    hsCount = 0;
    ifstream file("highscores.txt");
    if (!file) return;

    while (hsCount < MAX_HS && file >> hsNames[hsCount] >> hsScores[hsCount])
        hsCount++;

    file.close();
}

void saveHighScores() {
    ofstream file("highscores.txt");
    if (!file) {
        cout << "Could not write highscores.txt" << endl;
        return;
    }

    for (int i = 0; i < hsCount; i++)
        file << hsNames[i] << " " << hsScores[i] << endl;

    file.close();
}

void sortHighScores() {
    for (int i = 0; i < hsCount - 1; i++) {
        for (int j = 0; j < hsCount - 1 - i; j++) {
            if (hsScores[j] < hsScores[j + 1]) {
                int tempScore = hsScores[j];
                hsScores[j] = hsScores[j + 1];
                hsScores[j + 1] = tempScore;

                string tempName = hsNames[j];
                hsNames[j] = hsNames[j + 1];
                hsNames[j + 1] = tempName;
            }
        }
    }
}

void updateHighScores() {
    if (hsCount < MAX_HS) {
        hsNames[hsCount] = playerName;
        hsScores[hsCount] = score;
        hsCount++;
    }
    else if (score > hsScores[MAX_HS - 1]) {
        hsNames[MAX_HS - 1] = playerName;
        hsScores[MAX_HS - 1] = score;
    }
    else {
        return;
    }

    sortHighScores();
    saveHighScores();
}

// ============================================================
//  INPUT CALLBACKS
// ============================================================

void NonPrintableKeys(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT)       moveTaxi(0, -1);
    else if (key == GLUT_KEY_RIGHT) moveTaxi(0, 1);
    else if (key == GLUT_KEY_UP)    moveTaxi(-1, 0);
    else if (key == GLUT_KEY_DOWN)  moveTaxi(1, 0);

    glutPostRedisplay();
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) {
        freeMemory();
        exit(0);
    }
    if (screen == SCREEN_MENU) {
        if (key == '1')      screen = SCREEN_TAXI;
        else if (key == '2') screen = SCREEN_LEADERBOARD;
    }
    else if (screen == SCREEN_LEADERBOARD) {
        if (key == 'm' || key == 'M') screen = SCREEN_MENU;
    }
    else if (screen == SCREEN_TAXI) {
        if (key == 'y' || key == 'Y') {
            taxiIsYellow = true;
            screen = SCREEN_NAME;
        }
        else if (key == 'r' || key == 'R') {
            taxiIsYellow = false;
            screen = SCREEN_NAME;
        }
        else if (key == 'a' || key == 'A') {
            taxiIsYellow = (GetRandInRange(0, 2) == 0);
            screen = SCREEN_NAME;
        }
    }
    else if (screen == SCREEN_NAME) {
        if (key == 13) {
            if (playerName.size() > 0) startGame();
        }
        else if (key == 8) {
            if (playerName.size() > 0)
                playerName.erase(playerName.size() - 1, 1);
        }
        else if (key > 32 && key <= 126 && playerName.size() < 12) {
            playerName += key;
        }
    }
    else if (screen == SCREEN_PLAY) {
        if (key == ' ' && !gameOver) {
            if (hasPassenger) tryDrop();
            else              tryPickup();
        }
        if (gameOver && (key == 'm' || key == 'M')) {
            playerName = "";
            screen = SCREEN_MENU;
        }
    }

    glutPostRedisplay();
}