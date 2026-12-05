#ifndef BATS_H
#define BATS_H

void startBats();
void updateBats(float now);      // call every frame with the clock in seconds
void drawBats();
void drawBatsHUD(int w, int h);
void nextBat();                  // TAB
void strikeBat();                // SPACE
void toggleCrowEyes();           // F
bool batsActive();               // the bats are flying (Dracula is hidden)
bool batsWon();
bool batsLost();

#endif