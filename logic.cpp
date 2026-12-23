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
