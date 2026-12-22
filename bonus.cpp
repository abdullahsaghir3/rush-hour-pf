// Developed by: Abdullah Saghir

#include "game.h"
#include "bonus.h"
#include <GL/glut.h>

// Pause variables
bool isPaused = false;

int pauseStartTime = 0;
int totalPausedTime = 0;

// Delivery countdown variables
const int DELIVERY_TIME = 10;

int deliveryStartTime = 0;
int deliveryPausedAtStart = 0;

bool deliveryActive = false;


// Reset all bonus features
void resetBonusFeatures() {

    isPaused = false;

    pauseStartTime = 0;
    totalPausedTime = 0;

    deliveryStartTime = 0;
    deliveryPausedAtStart = 0;

    deliveryActive = false;
}


// Pause game
void pauseGame() {

    if (!isPaused && !gameOver) {

        isPaused = true;

        pauseStartTime = glutGet(GLUT_ELAPSED_TIME);
    }
}


// Resume game
void resumeGame() {

    if (isPaused) {

        int currentTime = glutGet(GLUT_ELAPSED_TIME);

        totalPausedTime += currentTime - pauseStartTime;

        isPaused = false;
    }
}


// Calculate total paused time
int pausedMilliseconds() {

    if (isPaused) {

        return totalPausedTime +
               (glutGet(GLUT_ELAPSED_TIME) - pauseStartTime);
    }

    return totalPausedTime;
}


// Start passenger delivery countdown
void startDeliveryCountdown() {

    deliveryStartTime = glutGet(GLUT_ELAPSED_TIME);

    deliveryPausedAtStart = pausedMilliseconds();

    deliveryActive = true;
}


// Stop passenger delivery countdown
void stopDeliveryCountdown() {

    deliveryActive = false;
}


// Calculate remaining delivery time
int deliverySecondsLeft() {

    if (!deliveryActive)
        return 0;

    int currentTime = glutGet(GLUT_ELAPSED_TIME);

    int pausedTime =
        pausedMilliseconds() - deliveryPausedAtStart;

    int elapsed =
        (currentTime - deliveryStartTime - pausedTime) / 1000;

    int remaining = DELIVERY_TIME - elapsed;

    if (remaining < 0)
        remaining = 0;

    return remaining;
}