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
