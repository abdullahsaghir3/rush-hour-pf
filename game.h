#ifndef GAME_H
#define GAME_H

#include "util.h"

extern const int MAX_HS;
extern const int NUM_OBSTACLES;
extern const int MAX_PASSENGERS;
extern const int MAX_CARS;
extern const int ROWS;
extern const int COLS;
extern const int CELL;
extern const int BOARD_X;
extern const int BOARD_Y;
extern const int GAME_LENGTH;

extern const int SCREEN_MENU;
extern const int SCREEN_LEADERBOARD;
extern const int SCREEN_TAXI;
extern const int SCREEN_NAME;
extern const int SCREEN_PLAY;

extern string hsNames[5];
extern int hsScores[5];
extern int hsCount;

extern int taxiRow;
extern int taxiCol;
extern bool taxiIsYellow;

extern float yellowColor[3];
extern float redColor[3];
extern float greenColor[3];
extern float brownColor[3];
extern float boxColor[3];
extern float treeGreenColor[3];
extern float blackColor[3];
extern float blueColor[3];
extern float purpleColor[3];
extern float tealColor[3];
extern float greyColor[3];
extern float panelColor[3];

extern int obsRow[6];
extern int obsCol[6];
extern int obsType[6];
extern int obstacleCount;

extern int* passRow;
extern int* passCol;
extern int passengerCount;

extern int carRow[40];
extern int carCol[40];
extern int carCount;

extern int board[20][20];

extern bool hasPassenger;
extern int destRow;
extern int destCol;
extern int score;
extern bool gameOver;
extern int screen;
extern string playerName;
extern int timeBonus;
extern int deliveries;

extern bool isPaused;

void pauseGame();
void resumeGame();
void resetBonusFeatures();
int pausedMilliseconds();

void startDeliveryCountdown();
void stopDeliveryCountdown();
int deliverySecondsLeft();

string timeText();

void updateHighScores();
void endGame();

void SetCanvasSize(int width, int height);
void drawBoard();
void drawTaxi();
void drawCars();
void drawDestination();
void drawObstacles();
void drawPassengers();
void drawEndScreen();
void drawMenuScreen();
void drawLeaderboardScreen();
void drawTaxiScreen();
void drawNameScreen();
void drawGame();
void GameDisplay();

#endif