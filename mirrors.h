#ifndef MIRRORS_H
#define MIRRORS_H

void startMirrors();
void drawMirrors(float t);
void drawMirrorsHUD(int w, int h);
void nextMirror();               // TAB
void flipMirror();               // SPACE
bool mirrorsActive();
bool mirrorsWon();

#endif