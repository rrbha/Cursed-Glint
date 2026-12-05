// bats.cpp - round 1: Dracula splits into 5 bats, only one of them is real
#include "bats.h"
#include "hud.h"
#include <GL/freeglut.h>
#include <math.h>
#include <cstdio>

static const int   N = 5;
static const float BAT_X = -2.0f;          // center of the flight area

static bool  started = false, won = false, lost = false, slow = false;
static float t = 0.0f, lastNow = 0.0f;     // bat clock (slows down with crow eyes)
static int   realBat = 0, sel = 0, crows = 3;
static bool  alive[N];

static float hitT = 0.0f, hitX, hitY, hitZ;    // the ring that shows where a crow hit
static bool  hitReal;

// flight of the decoys: one value per bat
static const float RADIUS[N] = { 3.0f, 4.5f, 6.0f, 3.5f, 5.0f };
static const float SPEED[N]  = { 0.8f, 0.6f, 0.5f, 0.9f, 0.7f };
static const float HEIGHT[N] = { 4.0f, 5.5f, 4.5f, 6.0f, 5.0f };

// where bat i is at time tt
static void batPos(int i, float tt, float* x, float* y, float* z)
{
    if (i == realBat) {      // the real one: three waves mixed, so its path never repeats neatly
        *x = BAT_X + 3.5f * sin(0.8f * tt) + 1.5f * sin(2.1f * tt + 1.0f);
        *y = 5.0f + 1.0f * sin(1.7f * tt) + 0.6f * sin(3.1f * tt);
        *z = -9.0f + 3.0f * cos(1.1f * tt) + 1.2f * sin(2.7f * tt);
    } else {                 // a decoy: a calm circle with its own size and speed
        float a = SPEED[i] * tt + i * 1.3f;
        *x = BAT_X + RADIUS[i] * cos(a);
        *y = HEIGHT[i] + 0.3f * sin(2.0f * a);
        *z = -9.0f + 0.7f * RADIUS[i] * sin(a);
    }
}

void startBats()
{
    realBat = glutGet(GLUT_ELAPSED_TIME) % N;      // a different bat each time
    for (int i = 0; i < N; i++) alive[i] = true;
    sel = 0;
    crows = 3;
    t = 0.0f;
    hitT = 0.0f;
    started = true;
    won = lost = slow = false;
}

void updateBats(float now)
{
    float dt = now - lastNow;
    lastNow = now;
    if (!started) return;

    if (hitT > 0.0f) hitT -= dt;
    if (slow) dt *= 0.25f;                          // crow eyes = slow motion
    t += dt;
}

// ---------- drawing ----------
static void drawBat(int i)
{
    float x, y, z;
    batPos(i, t, &x, &y, &z);
    float a = SPEED[i] * t + i * 1.3f;
    float heading = (i == realBat) ? 50.0f * sin(1.3f * t) : 180.0f - a * 57.3f;
    float flap = 35.0f * sin(t * 14.0f + i);        // wing angle

    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(heading, 0.0f, 1.0f, 0.0f);

    glColor3f(0.20f, 0.12f, 0.28f);
    glPushMatrix();                                 // body
    glScalef(0.25f, 0.22f, 0.5f);
    glutSolidSphere(1.0, 12, 12);
    glPopMatrix();
    glPushMatrix();                                 // head
    glTranslatef(0.0f, 0.03f, -0.45f);
    glutSolidSphere(0.2, 12, 12);
    glPopMatrix();

    for (int s = -1; s <= 1; s += 2) {              // s = -1 left side, +1 right side
        glBegin(GL_TRIANGLES);                      // ear
        glVertex3f(s * 0.05f, 0.12f, -0.45f);
        glVertex3f(s * 0.16f, 0.38f, -0.50f);
        glVertex3f(s * 0.17f, 0.10f, -0.40f);
        glEnd();

        glColor3f(1.0f, 0.1f, 0.1f);                // red eye
        glPushMatrix();
        glTranslatef(s * 0.08f, 0.06f, -0.62f);
        glutSolidSphere(0.035, 6, 6);
        glPopMatrix();

        glColor3f(0.28f, 0.16f, 0.38f);             // wing: a fan of triangles that flaps
        glPushMatrix();
        glRotatef(s * flap, 0.0f, 0.0f, 1.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(0.0f,      0.0f, -0.25f);
        glVertex3f(s * 1.30f, 0.0f, -0.35f);
        glVertex3f(s * 0.90f, 0.0f,  0.20f);
        glVertex3f(s * 0.45f, 0.0f,  0.45f);
        glVertex3f(0.0f,      0.0f,  0.30f);
        glEnd();
        glPopMatrix();

        glColor3f(0.20f, 0.12f, 0.28f);
    }
    glPopMatrix();
}

// a flat ring
static void ring(float x, float y, float z, float r, float thick)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidTorus(thick, r, 8, 32);
    glPopMatrix();
}

void drawBats()
{
    if (!started) return;

    if (!won) {
        for (int i = 0; i < N; i++)
            if (alive[i]) drawBat(i);

        if (!lost) {                                // red ring above the selected bat
            float x, y, z;
            batPos(sel, t, &x, &y, &z);
            glColor3f(1.0f, 0.1f, 0.15f);
            ring(x, y + 0.9f, z, 0.45f + 0.05f * sin(t * 8.0f), 0.04f);
        }
    }

    if (hitT > 0.0f) {                              // ring that grows where the crow hit
        if (hitReal) glColor3f(1.0f, 0.15f, 0.15f);
        else         glColor3f(0.6f, 0.6f, 0.75f);
        ring(hitX, hitY, hitZ, (0.6f - hitT) * 6.0f + 0.1f, 0.07f);
    }
}

void drawBatsHUD(int w, int h)
{
    char buf[32];
    glColor3f(1.0f, 1.0f, 1.0f);

    if (!started) {
        drawText(w, h, w / 2 - 110, h - 50, "Press ENTER to begin");
        return;
    }

    glColor3f(1.0f, 0.3f, 0.3f);
    snprintf(buf, sizeof(buf), "Crows: %d", crows);
    drawText(w, h, 20, h - 30, buf);

    glColor3f(1.0f, 1.0f, 1.0f);
    if (won)       drawText(w, h, w / 2 - 230, h - 50, "The seal cracks!  (1 / 2)    ENTER: next round");
    else if (lost) drawText(w, h, w / 2 - 170, h - 50, "No crows left...  Press R to try again");
    else {
        drawText(w, h, 20, 20, "TAB: select    SPACE: strike    F: crow eyes");
        if (slow) drawText(w, h, w / 2 - 50, h - 50, "CROW EYES");
    }
}

// ---------- controls ----------
void nextBat()
{
    if (!started) return;
    for (int k = 1; k <= N; k++) {                  // the next bat that is still alive
        int j = (sel + k) % N;
        if (alive[j]) { sel = j; return; }
    }
}

void strikeBat()
{
    if (!started || won || lost || hitT > 0.0f) return;

    batPos(sel, t, &hitX, &hitY, &hitZ);
    hitT = 0.6f;
    hitReal = (sel == realBat);

    if (hitReal) {
        won = true;                                 // found Dracula
    } else {
        alive[sel] = false;                         // a decoy: it bursts and the crow is lost
        crows--;
        if (crows == 0) lost = true;
        nextBat();
    }
}

void toggleCrowEyes() { if (started) slow = !slow; }

bool batsActive() { return started && !won; }
bool batsWon()    { return won; }
bool batsLost()   { return lost; }