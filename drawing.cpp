// ============================================================
// drawing.cpp - Rush Hour Game
// Department of Computing
// ============================================================

#include "game.h"
#include "bonus.h"

// ============================================================
// SetCanvasSize
// ============================================================

void SetCanvasSize(int width, int height) {

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ============================================================
// Cell Position Functions
// ============================================================

int cellX(int col) {
    return BOARD_X + col * CELL;
}

int cellY(int row) {
    return BOARD_Y + (ROWS - 1 - row) * CELL;
}

// ============================================================
// Draw Board
// ============================================================

void drawBoard() {

    for (int r = 0; r < ROWS; r++) {

        for (int c = 0; c < COLS; c++) {

            int x = cellX(c);
            int y = cellY(r);

            if (board[r][c] == 0)
                DrawSquare(x, y, CELL, colors[WHITE]);

            else
                DrawSquare(x, y, CELL, colors[BLACK]);
        }
    }
}

// ============================================================
// Draw Taxi
// ============================================================

void drawTaxi() {

    int x = cellX(taxiCol);
    int y = cellY(taxiRow);

    if (taxiIsYellow)
        DrawSquare(x + 4, y + 4, CELL - 8, yellowColor);

    else
        DrawSquare(x + 4, y + 4, CELL - 8, redColor);
}

// ============================================================
// Car Colours
// ============================================================

float* carColor(int i) {

    switch (i % 4) {

        case 0:
            return blueColor;

        case 1:
            return purpleColor;

        case 2:
            return tealColor;

        default:
            return greyColor;
    }
}

// ============================================================
// Draw Traffic Cars
// ============================================================

void drawCars() {

    for (int i = 0; i < carCount; i++) {

        int x = cellX(carCol[i]);
        int y = cellY(carRow[i]);

        DrawRectangle(x + 4, y + 10, 32, 18, carColor(i));

        DrawCircle(x + 11, y + 9, 5, blackColor);

        DrawCircle(x + 29, y + 9, 5, blackColor);
    }
}

// ============================================================
// Draw Destination
// ============================================================

void drawDestination() {

    if (hasPassenger)
        DrawSquare(cellX(destCol), cellY(destRow),
                   CELL, greenColor);
}

// ============================================================
// Draw Obstacles
// ============================================================

void drawObstacles() {

    for (int i = 0; i < obstacleCount; i++) {

        int x = cellX(obsCol[i]);
        int y = cellY(obsRow[i]);

        if (obsType[i] == 0) {

            DrawSquare(x + 17, y + 4, 6, brownColor);

            DrawCircle(x + 20, y + 24, 12, treeGreenColor);
        }

        else {

            DrawSquare(x + 6, y + 6, CELL - 12, boxColor);
        }
    }
}

// ============================================================
// Draw Passengers
// ============================================================

void drawPassengers() {

    for (int i = 0; i < passengerCount; i++) {

        int x = cellX(passCol[i]);
        int y = cellY(passRow[i]);

        DrawCircle(x + 20, y + 31, 5, blackColor);

        DrawLine(x + 20, y + 26, x + 20, y + 13,
                 2, blackColor);

        DrawLine(x + 12, y + 21, x + 28, y + 21,
                 2, blackColor);

        DrawLine(x + 20, y + 13, x + 13, y + 5,
                 2, blackColor);

        DrawLine(x + 20, y + 13, x + 27, y + 5,
                 2, blackColor);
    }
}

// ============================================================
// Draw Game Over Screen
// ============================================================

void drawEndScreen() {

    DrawRectangle(210, 300, 400, 220, panelColor);

    DrawString(300, 470, "GAME OVER", colors[WHITE]);

    DrawString(260, 420,
               "Final score: " + Num2Str(score),
               colors[WHITE]);

    if (score >= 100)
        DrawString(300, 370, "YOU WIN!", colors[WHITE]);

    else
        DrawString(300, 370, "YOU LOSE", colors[WHITE]);

    DrawString(260, 325,
               "M = menu   Esc = exit",
               colors[WHITE]);
}

// ============================================================
// Draw Main Menu
// ============================================================

void drawMenuScreen() {

    DrawString(400, 650, "RUSH HOUR", colors[WHITE]);

    DrawString(350, 520, "1 - Play game", colors[WHITE]);

    DrawString(350, 470, "2 - Leaderboard", colors[WHITE]);

    DrawString(350, 420, "Esc - Exit", colors[WHITE]);
}

// ============================================================
// Draw Leaderboard
// ============================================================

void drawLeaderboardScreen() {

    DrawString(380, 650, "LEADERBOARD", colors[WHITE]);

    if (hsCount == 0) {

        DrawString(350, 550, "No scores yet", colors[WHITE]);
    }

    else {

        for (int i = 0; i < hsCount; i++) {

            DrawString(
                300,
                570 - i * 50,
                Num2Str(i + 1) + ".  " +
                hsNames[i] + "   " +
                Num2Str(hsScores[i]),
                colors[WHITE]
            );
        }
    }

    DrawString(350, 150, "Press M for menu", colors[WHITE]);
}

// ============================================================
// Draw Taxi Selection Screen
// ============================================================

void drawTaxiScreen() {

    DrawString(360, 650, "Choose your taxi", colors[WHITE]);

    DrawSquare(300, 555, 30, yellowColor);

    DrawString(350, 560,
               "Y - Yellow taxi (fast)",
               colors[WHITE]);

    DrawSquare(300, 505, 30, redColor);

    DrawString(350, 510,
               "R - Red taxi (slower)",
               colors[WHITE]);

    DrawString(350, 460, "A - Random taxi", colors[WHITE]);
}

// ============================================================
// Draw Name Entry Screen
// ============================================================

void drawNameScreen() {

    DrawString(370, 650, "Enter your name", colors[WHITE]);

    DrawString(370, 560, playerName + "_", colors[WHITE]);

    DrawString(
        230,
        450,
        "Type letters, Backspace to delete, Enter to start",
        colors[WHITE]
    );
}

// ============================================================
// Draw Main Game
// ============================================================

void drawGame() {

    drawBoard();

    drawDestination();

    drawObstacles();

    drawCars();

    drawPassengers();

    drawTaxi();

    // HUD background
    DrawRectangle(820, 500, 190, 310, panelColor);

    // Score
    DrawString(835, 775,
               "SCORE: " + Num2Str(score),
               colors[WHITE]);

    // Main game timer
    DrawString(835, 735, "GAME TIME", colors[WHITE]);

    DrawString(835, 705, timeText(), colors[WHITE]);

    // Passenger delivery timer
    if (hasPassenger) {

        DrawString(835, 665, "DELIVERY TIME", colors[WHITE]);

        DrawString(
            835,
            635,
            Num2Str(deliverySecondsLeft()) + " seconds",
            colors[WHITE]
        );
    }
    else {

        DrawString(835, 665, "Searching for passenger",
                   colors[WHITE]);
    }

    // Traffic information
    DrawString(835, 595,
               "Cars: " + Num2Str(carCount),
               colors[WHITE]);

    DrawString(835, 555,
               "Deliveries: " + Num2Str(deliveries),
               colors[WHITE]);

    // Controls
    DrawString(835, 455, "CONTROLS", colors[WHITE]);

    DrawString(835, 420, "P = Pause", colors[WHITE]);

    DrawString(835, 385, "R = Resume", colors[WHITE]);

    DrawString(835, 350, "Arrows = Move", colors[WHITE]);

    DrawString(835, 315, "Space = Pickup/Drop", colors[WHITE]);

    // Pause message
    if (isPaused && !gameOver) {

        DrawRectangle(280, 340, 280, 120, panelColor);

        DrawString(365, 410, "GAME PAUSED", colors[WHITE]);

        DrawString(325, 370, "Press R to resume", colors[WHITE]);
    }

    // Game over message
    if (gameOver)
        drawEndScreen();
}

// ============================================================
// GameDisplay
// ============================================================

void GameDisplay() {

    glClearColor(0.25, 0.25, 0.25, 1.0);

    glClear(GL_COLOR_BUFFER_BIT);

    if (screen == SCREEN_MENU)
        drawMenuScreen();

    else if (screen == SCREEN_LEADERBOARD)
        drawLeaderboardScreen();

    else if (screen == SCREEN_TAXI)
        drawTaxiScreen();

    else if (screen == SCREEN_NAME)
        drawNameScreen();

    else
        drawGame();

    glutSwapBuffers();
}