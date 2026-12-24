#ifndef BONUS_H
#define BONUS_H

extern bool isPaused;

// Pause and resume
void pauseGame();
void resumeGame();
void resetBonusFeatures();
int pausedMilliseconds();

// Passenger delivery countdown
void startDeliveryCountdown();
void stopDeliveryCountdown();
int deliverySecondsLeft();

#endif