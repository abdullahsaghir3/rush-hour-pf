// ============================================================
// game.cpp - Rush Hour Game
// Department of Computing
//
// Game logic, controls, timer and main function.
// Drawing functions are in drawing.cpp.
// Bonus features are in bonus.cpp.
// ============================================================

// ============================================================
// 1. Name: Abdullah saghir   // Roll no: 260201105 
// 2. Name: M. Hamza Khalid   // Roll no: 260201069
// ============================================================

#include "util.h"
#include "game.h"
#include "bonus.h"

#include <iostream>
#include <string>
#include <cmath>
#include <fstream>
#include <cstdlib>

using namespace std;

int secondsLeft();
void endGame();


// ============================================================
// GLOBAL VARIABLES
// ============================================================

// Leaderboard
extern const int MAX_HS = 5;

string hsNames[MAX_HS];
int hsScores[MAX_HS];
int hsCount = 0;


// Taxi
int score = 0;
int lastTaxiMove = 0;

int taxiRow = 0;
int taxiCol = 0;

bool taxiIsYellow = true;
bool justCollided = false;


// Taxi colours
float yellowColor[3] = {1.0f, 0.85f, 0.0f};
float redColor[3] = {1.0f, 0.0f, 0.0f};
float greenColor[3] = {0.0f, 1.0f, 0.0f};


// Obstacles and passengers
extern const int NUM_OBSTACLES = 6;
extern const int MAX_PASSENGERS = 5;

int obsRow[NUM_OBSTACLES];
int obsCol[NUM_OBSTACLES];
int obsType[NUM_OBSTACLES];

int obstacleCount = 0;

int* passRow = NULL;
int* passCol = NULL;

int passengerCount = 0;


// Other colours
float brownColor[3] = {0.55f, 0.27f, 0.07f};
float boxColor[3] = {0.87f, 0.60f, 0.30f};
float treeGreenColor[3] = {0.0f, 0.5f, 0.0f};
float blackColor[3] = {0.0f, 0.0f, 0.0f};


// Traffic cars
extern const int MAX_CARS = 40;

const int INITIAL_CARS = 4;

int carRow[MAX_CARS];
int carCol[MAX_CARS];
int carDir[MAX_CARS];

int carCount = 0;

int tickCount = 0;
int carMoveEvery = 6;

int DR[4] = {-1, 1, 0, 0};
int DC[4] = {0, 0, -1, 1};


// Car colours
float blueColor[3] = {0.1f, 0.3f, 0.9f};
float purpleColor[3] = {0.6f, 0.2f, 0.8f};
float tealColor[3] = {0.0f, 0.7f, 0.7f};
float greyColor[3] = {0.45f, 0.45f, 0.45f};


// Board settings
extern const int ROWS = 20;
extern const int COLS = 20;

extern const int CELL = 40;
extern const int BOARD_X = 10;
extern const int BOARD_Y = 10;


// Passenger destination
bool hasPassenger = false;

int destRow = 0;
int destCol = 0;

int deliveries = 0;


// Game timer
extern const int GAME_LENGTH = 60;

int timeBonus = 0;

int gameStartTime = 0;

bool gameOver = false;

float panelColor[3] = {0.1f, 0.1f, 0.1f};


// Screens
extern const int SCREEN_LEADERBOARD = 1;
extern const int SCREEN_MENU = 0;
extern const int SCREEN_TAXI = 2;
extern const int SCREEN_NAME = 3;
extern const int SCREEN_PLAY = 4;

int screen = SCREEN_MENU;

string playerName = "";


// ============================================================
// BOARD
// 0 = Road
// 1 = Building
// ============================================================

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
// MEMORY MANAGEMENT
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
// OBSTACLE AND PASSENGER CHECKING
// ============================================================

int obstacleAt(int r, int c) {

    for (int i = 0; i < obstacleCount; i++) {

        if (obsRow[i] == r && obsCol[i] == c)
            return i;
    }

    return -1;
}


int passengerAt(int r, int c) {

    for (int i = 0; i < passengerCount; i++) {

        if (passRow[i] == r && passCol[i] == c)
            return i;
    }

    return -1;
}


// ============================================================
// TRAFFIC CAR CHECKING
// ============================================================

int carAt(int r, int c) {

    for (int i = 0; i < carCount; i++) {

        if (carRow[i] == r && carCol[i] == c)
            return i;
    }

    return -1;
}


int dirOf(int dRow, int dCol) {

    if (dRow == -1) return 0;

    if (dRow == 1) return 1;

    if (dCol == -1) return 2;

    return 3;
}


// Checks whether a car is beside the taxi
// and travelling in the same direction.

bool carBeside(int r, int c, int dRow, int dCol) {

    int d = dirOf(dRow, dCol);

    int a, b;

    if (dRow != 0) {

        a = carAt(r, c - 1);
        b = carAt(r, c + 1);
    }

    else {

        a = carAt(r - 1, c);
        b = carAt(r + 1, c);
    }

    if (a != -1 && carDir[a] == d)
        return true;

    if (b != -1 && carDir[b] == d)
        return true;

    return false;
}


// ============================================================
// TAXI MOVEMENT
// ============================================================

void moveTaxi(int dRow, int dCol) {

    if (screen != SCREEN_PLAY)
        return;

    if (gameOver || isPaused)
        return;

    int now = glutGet(GLUT_ELAPSED_TIME);

    int delay;

    if (taxiIsYellow)
        delay = 100;

    else
        delay = 200;

    if (now - lastTaxiMove < delay)
        return;

    lastTaxiMove = now;

    int newRow = taxiRow + dRow;
    int newCol = taxiCol + dCol;


    // Check board boundaries

    if (newRow < 0 || newRow >= ROWS ||
        newCol < 0 || newCol >= COLS)
        return;


    // Buildings block the taxi

    if (board[newRow][newCol] == 1)
        return;


    // Collision with passenger

    if (passengerAt(newRow, newCol) != -1) {

        if (!justCollided)
            score -= 5;

        justCollided = true;

        return;
    }


    // Collision with obstacle

    if (obstacleAt(newRow, newCol) != -1) {

        if (!justCollided) {

            if (taxiIsYellow)
                score -= 4;

            else
                score -= 2;
        }

        justCollided = true;

        return;
    }


    // Collision with another car

    if (carAt(newRow, newCol) != -1) {

        if (!justCollided) {

            if (taxiIsYellow)
                score -= 2;

            else
                score -= 3;
        }

        justCollided = true;

        return;
    }


    bool besideBefore = carBeside(taxiRow, taxiCol,
                                  dRow, dCol);

    taxiRow = newRow;
    taxiCol = newCol;

    justCollided = false;


    // Overtaking another car

    if (!besideBefore &&
        carBeside(taxiRow, taxiCol, dRow, dCol))
        score += 1;
}


// ============================================================
// CHECK WHETHER A CELL IS FREE
// ============================================================

bool isCellFree(int r, int c) {

    if (r < 0 || r >= ROWS || c < 0 || c >= COLS)
        return false;

    if (board[r][c] == 1)
        return false;

    if (r == taxiRow && c == taxiCol)
        return false;


    for (int i = 0; i < obstacleCount; i++) {

        if (obsRow[i] == r && obsCol[i] == c)
            return false;
    }


    for (int i = 0; i < passengerCount; i++) {

        if (passRow[i] == r && passCol[i] == c)
            return false;
    }


    if (hasPassenger && r == destRow && c == destCol)
        return false;


    if (carAt(r, c) != -1)
        return false;


    return true;
}


// ============================================================
// PLACE OBSTACLES
// ============================================================

void placeObstacles() {

    obstacleCount = 0;

    for (int i = 0; i < NUM_OBSTACLES; i++) {

        int r, c;
        bool found = false;

        for (int attempt = 0; attempt < 1000; attempt++) {

            r = GetRandInRange(0, ROWS - 1);
            c = GetRandInRange(0, COLS - 1);

            if (isCellFree(r, c)) {
                found = true;
                break;
            }
        }

        if (!found)
            break;

        obsRow[obstacleCount] = r;
        obsCol[obstacleCount] = c;

        obsType[obstacleCount] = i % 2;

        obstacleCount++;
    }
}


// ============================================================
// PLACE PASSENGERS
// ============================================================

void placePassengers() {

    int target = GetRandInRange(3, 5);

    passengerCount = 0;

    for (int i = 0; i < target; i++) {

        int r, c;
        bool found = false;

        for (int attempt = 0; attempt < 1000; attempt++) {

            r = GetRandInRange(0, ROWS - 1);
            c = GetRandInRange(0, COLS - 1);

            if (isCellFree(r, c)) {
                found = true;
                break;
            }
        }

        if (!found)
            break;

        passRow[passengerCount] = r;
        passCol[passengerCount] = c;

        passengerCount++;
    }
}


// ============================================================
// ADD TRAFFIC CAR
// ============================================================

void addCar() {

    if (carCount >= MAX_CARS)
        return;

    int r = 0;
    int c = 0;

    bool found = false;


    // First try to find a position that does not share
    // a row or column with an existing car.

    for (int attempt = 0; attempt < 1000; attempt++) {

        r = GetRandInRange(0, ROWS - 1);
        c = GetRandInRange(0, COLS - 1);

        if (!isCellFree(r, c))
            continue;

        bool sameLine = false;

        for (int i = 0; i < carCount; i++) {

            if (carRow[i] == r || carCol[i] == c) {

                sameLine = true;
                break;
            }
        }

        if (!sameLine) {

            found = true;
            break;
        }
    }


    // If no different row and column are available,
    // use any free position.

    if (!found) {

        for (int attempt = 0; attempt < 1000; attempt++) {

            r = GetRandInRange(0, ROWS - 1);
            c = GetRandInRange(0, COLS - 1);

            if (isCellFree(r, c)) {

                found = true;
                break;
            }
        }
    }


    if (!found)
        return;


    carRow[carCount] = r;
    carCol[carCount] = c;

    carDir[carCount] = GetRandInRange(0, 3);

    carCount++;
}


// ============================================================
// CHECK WHETHER A CAR CAN ENTER A CELL
// ============================================================

bool carCanEnter(int r, int c) {

    if (r < 0 || r >= ROWS ||
        c < 0 || c >= COLS)
        return false;

    if (board[r][c] == 1)
        return false;

    if (obstacleAt(r, c) != -1)
        return false;

    if (carAt(r, c) != -1)
        return false;

    if (r == taxiRow && c == taxiCol)
        return false;

    return true;
}


// ============================================================
// MOVE TRAFFIC CARS
// ============================================================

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


            carDir[i] = GetRandInRange(0, 3);
        }
    }
}


// ============================================================
// PASSENGER MANAGEMENT
// ============================================================

void addPassenger() {

    if (passengerCount >= MAX_PASSENGERS)
        return;

    int r, c;
    bool found = false;

    for (int attempt = 0; attempt < 1000; attempt++) {

        r = GetRandInRange(0, ROWS - 1);
        c = GetRandInRange(0, COLS - 1);

        if (isCellFree(r, c)) {
            found = true;
            break;
        }
    }

    if (!found)
        return;

    passRow[passengerCount] = r;
    passCol[passengerCount] = c;

    passengerCount++;
}


void removePassenger(int i) {

    if (i < 0 || i >= passengerCount)
        return;

    passRow[i] = passRow[passengerCount - 1];

    passCol[i] = passCol[passengerCount - 1];

    passengerCount--;
}


// ============================================================
// CHOOSE DESTINATION
// ============================================================

void pickDestination(int pickRow, int pickCol) {

    int r, c;
    bool found = false;

    for (int attempt = 0; attempt < 1000; attempt++) {

        r = GetRandInRange(0, ROWS - 1);
        c = GetRandInRange(0, COLS - 1);

        if (board[r][c] == 1)
            continue;

        if (obstacleAt(r, c) != -1)
            continue;

        if (passengerAt(r, c) != -1)
            continue;

        if (r == pickRow && c == pickCol)
            continue;

        if (carAt(r, c) != -1)
            continue;

        if (r == taxiRow && c == taxiCol)
            continue;

        found = true;
        break;
    }

    if (found) {

        destRow = r;
        destCol = c;
    }
}


// ============================================================
// PICK UP PASSENGER
// ============================================================

void tryPickup() {

    if (hasPassenger || isPaused || gameOver)
        return;

    int dr[4] = {-1, 1, 0, 0};

    int dc[4] = {0, 0, -1, 1};


    for (int k = 0; k < 4; k++) {

        int r = taxiRow + dr[k];
        int c = taxiCol + dc[k];


        if (r < 0 || r >= ROWS ||
            c < 0 || c >= COLS)
            continue;


        int i = passengerAt(r, c);


        if (i != -1) {

            removePassenger(i);

            hasPassenger = true;

            pickDestination(r, c);

            startDeliveryCountdown();

            addPassenger();

            return;
        }
    }
}


// ============================================================
// DROP PASSENGER
// ============================================================

void tryDrop() {

    if (!hasPassenger || isPaused || gameOver)
        return;


    // Successful delivery

    if (taxiRow == destRow && taxiCol == destCol) {

        stopDeliveryCountdown();

        score += 10;

        timeBonus += 10;

        deliveries++;


        // Every second delivery adds another car.

        if (deliveries % 2 == 0) {

            addCar();

            if (carMoveEvery > 2)
                carMoveEvery--;
        }

        hasPassenger = false;
    }

    // Wrong location:
    // No penalty. The delivery countdown continues.
}


// ============================================================
// GAME TIMER
// ============================================================

int secondsLeft() {

    int elapsed =
        (glutGet(GLUT_ELAPSED_TIME) - gameStartTime -
         pausedMilliseconds()) / 1000;

    int left = GAME_LENGTH + timeBonus - elapsed;

    if (left < 0)
        left = 0;

    return left;
}


// ============================================================
// TIME TEXT
// ============================================================

string timeText() {

    int t = secondsLeft();

    int minutes = t / 60;

    int seconds = t % 60;

    string sec = Num2Str(seconds);

    if (seconds < 10)
        sec = "0" + sec;

    return Num2Str(minutes) + ":" + sec;
}


// ============================================================
// START GAME
// ============================================================

void startGame() {

    score = 0;

    deliveries = 0;

    gameOver = false;

    timeBonus = 0;

    resetBonusFeatures();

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


    for (int i = 0; i < INITIAL_CARS; i++)
        addCar();


    gameStartTime = glutGet(GLUT_ELAPSED_TIME);

    screen = SCREEN_PLAY;
}


// ============================================================
// LEADERBOARD FILE HANDLING
// ============================================================

void loadHighScores() {

    hsCount = 0;

    ifstream file("highscores.txt");

    if (!file)
        return;


    while (hsCount < MAX_HS &&
           file >> hsNames[hsCount] >> hsScores[hsCount]) {

        hsCount++;
    }


    file.close();
}


void saveHighScores() {

    ofstream file("highscores.txt");


    if (!file) {

        cout << "Could not write highscores.txt" << endl;

        return;
    }


    for (int i = 0; i < hsCount; i++) {

        file << hsNames[i] << " "
             << hsScores[i] << endl;
    }


    file.close();
}


// ============================================================
// SORT HIGH SCORES
// Bubble sort
// ============================================================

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


// ============================================================
// UPDATE HIGH SCORES
// ============================================================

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
// END GAME
// ============================================================

void endGame() {

    if (gameOver)
        return;

    gameOver = true;

    isPaused = false;

    stopDeliveryCountdown();

    cout << "GAME OVER!" << endl;

    cout << "Player: " << playerName << endl;

    cout << "Score: " << score << endl;

    updateHighScores();
}


// ============================================================
// KEYBOARD CONTROLS - ARROW KEYS
// ============================================================

void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT)
        moveTaxi(0, -1);

    else if (key == GLUT_KEY_RIGHT)
        moveTaxi(0, 1);

    else if (key == GLUT_KEY_UP)
        moveTaxi(-1, 0);

    else if (key == GLUT_KEY_DOWN)
        moveTaxi(1, 0);


    glutPostRedisplay();
}


// ============================================================
// KEYBOARD CONTROLS - NORMAL KEYS
// ============================================================

void PrintableKeys(unsigned char key, int x, int y) {

    // ESC exits immediately.
    // It does not save the current score.

    if (key == 27) {

        freeMemory();

        exit(0);
    }


    if (screen == SCREEN_MENU) {

        if (key == '1')
            screen = SCREEN_TAXI;

        else if (key == '2')
            screen = SCREEN_LEADERBOARD;
    }


    else if (screen == SCREEN_LEADERBOARD) {

        if (key == 'm' || key == 'M')
            screen = SCREEN_MENU;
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

            taxiIsYellow = (GetRandInRange(0, 1) == 0);

            screen = SCREEN_NAME;
        }
    }


    else if (screen == SCREEN_NAME) {

        if (key == 13) {

            if (playerName.size() > 0)
                startGame();
        }

        else if (key == 8) {

            if (playerName.size() > 0)
                playerName.erase(playerName.size() - 1, 1);
        }

        else if (key > 32 && key <= 126 &&
                 playerName.size() < 12) {

            playerName += key;
        }
    }


    else if (screen == SCREEN_PLAY) {

        // P pauses the game.

        if ((key == 'p' || key == 'P') &&
            !gameOver && !isPaused) {

            pauseGame();
        }

        // R resumes the game.

        else if ((key == 'r' || key == 'R') &&
                 !gameOver && isPaused) {

            resumeGame();
        }

        // Space picks up or drops a passenger.

        else if (key == ' ' && !gameOver && !isPaused) {

            if (hasPassenger)
                tryDrop();

            else
                tryPickup();
        }

        // Return to menu after game over.

        else if (gameOver &&
                 (key == 'm' || key == 'M')) {

            playerName = "";

            screen = SCREEN_MENU;
        }
    }


    glutPostRedisplay();
}


// ============================================================
// TIMER CALLBACK
// ============================================================

void Timer(int unused) {

    if (screen == SCREEN_PLAY &&
        !gameOver && !isPaused) {

        // Main game timer

        if (secondsLeft() <= 0) {

            endGame();
        }

        // Passenger delivery deadline

        else if (hasPassenger &&
                 deliverySecondsLeft() <= 0) {

            endGame();
        }

        // Move traffic cars

        else {

            tickCount++;

            if (tickCount % carMoveEvery == 0)
                moveCars();
        }
    }

    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();
}


// ============================================================
// MOUSE CALLBACKS
// ============================================================

void MouseMoved(int x, int y) {

    glutPostRedisplay();
}


void MousePressedAndMoved(int x, int y) {

    glutPostRedisplay();
}


void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON &&
        state == GLUT_DOWN) {

        cout << "Left click at ("
             << x << ", " << y << ")" << endl;
    }

    else if (button == GLUT_RIGHT_BUTTON &&
             state == GLUT_DOWN) {

        cout << "Right click at ("
             << x << ", " << y << ")" << endl;
    }


    glutPostRedisplay();
}


// ============================================================
// MAIN FUNCTION
// ============================================================

int main(int argc, char* argv[]) {

    int windowWidth = 1020;

    int windowHeight = 840;


    InitRandomizer();

    allocateMemory();

    loadHighScores();


    // Initialize graphics library

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

    glutInitWindowPosition(50, 50);

    glutInitWindowSize(windowWidth, windowHeight);

    glutCreateWindow("Rush Hour - Department of Computing");


    // Set drawing coordinate system

    SetCanvasSize(windowWidth, windowHeight);


    // Register callback functions

    glutDisplayFunc(GameDisplay);

    glutSpecialFunc(NonPrintableKeys);

    glutKeyboardFunc(PrintableKeys);

    glutMouseFunc(MouseClicked);

    glutPassiveMotionFunc(MouseMoved);

    glutMotionFunc(MousePressedAndMoved);

    glutTimerFunc(100, Timer, 0);


    // Start the game

    glutMainLoop();


    return 0;
}