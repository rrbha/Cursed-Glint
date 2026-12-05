// mirrors.cpp - round 2: turn the mirrors to guide the moonbeam to the crystal
#include "mirrors.h"
#include "hud.h"
#include <GL/freeglut.h>
#include <math.h>

// the grid: cell (i, j) is a point on the floor
static const int   COLS = 6, ROWS = 4;
static const float BEAM_Y = 1.7f;                  // just above the altar
static float cx(int i) { return -9.0f + 2.0f * i; }
static float cz(int j) { return -12.0f + 2.0f * j; }

// the mirrors: their cells, and their shape (0 = '/', 1 = '\')
static const int M = 3;
static const int MI[M] = { 2, 2, 5 };
static const int MJ[M] = { 0, 3, 3 };
static int orient[M];

static const int TI = 5, TJ = 1;                   // target cell: under the crystal

static bool  active = false, won = false;
static int   sel = 0;
static float px[40], pz[40];                       // corner points of the beam
static int   n = 0;

static float absf(float v) { return v < 0 ? -v : v; }

// ---------- the beam: walk cell by cell and turn at every mirror ----------
static void trace()
{
    int i = 0, j = 0, dx = 1, dz = 0;              // start at the first cell, going right
    n = 0;
    won = false;
    px[n] = cx(0) - 1.5f; pz[n] = cz(0); n++;      // the lantern

    while (n < 38) {
        px[n] = cx(i); pz[n] = cz(j); n++;
        if (i == TI && j == TJ) { won = true; return; }

        for (int k = 0; k < M; k++) {
            if (MI[k] == i && MJ[k] == j) {        // a mirror here: change direction
                int old = dx;
                dx = (orient[k] == 0) ? -dz : dz;
                dz = (orient[k] == 0) ? -old : old;
            }
        }
        i += dx; j += dz;

        if (i < 0 || i >= COLS || j < 0 || j >= ROWS) {    // the beam left the grid
            px[n] = px[n - 1] + dx * 1.6f;
            pz[n] = pz[n - 1] + dz * 1.6f;
            n++;
            return;
        }
    }
}

void startMirrors()
{
    orient[0] = 0; orient[1] = 0; orient[2] = 1;   // all wrong at the start
    sel = 0;
    active = true;
    trace();
}

// ---------- drawing ----------
static void box(float x, float y, float z, float sx, float sy, float sz)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

static void drawBeam()
{
    for (int k = 1; k < n; k++) {
        float mx = (px[k - 1] + px[k]) / 2, mz = (pz[k - 1] + pz[k]) / 2;
        float lx = absf(px[k] - px[k - 1]) + 0.1f;
        float lz = absf(pz[k] - pz[k - 1]) + 0.1f;

        glColor3f(0.12f, 0.18f, 0.40f);
        box(mx, 0.03f, mz, lx + 0.7f, 0.02f, lz + 0.7f);     // soft glow on the floor
        glColor3f(0.85f, 0.92f, 1.0f);
        box(mx, BEAM_Y, mz, lx, 0.1f, lz);                   // the beam itself
    }
}

// moonlight from the left, and a red spot on the selected mirror
static void lightsOn()
{
    GLfloat moonDir[]   = { -1.0f, 1.0f, 1.0f, 0.0f };       // w = 0: directional
    GLfloat moonColor[] = {  0.7f, 0.8f, 1.0f, 1.0f };
    GLfloat spotPos[]   = { cx(MI[sel]), 4.5f, cz(MJ[sel]) + 5.0f, 1.0f };
    GLfloat spotDir[]   = { 0.0f, -0.5f, -1.0f };
    GLfloat spotColor[] = { 1.0f, 0.2f, 0.3f, 1.0f };

    glEnable(GL_LIGHTING);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    glEnable(GL_LIGHT3);
    glLightfv(GL_LIGHT3, GL_POSITION, moonDir);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, moonColor);

    glEnable(GL_LIGHT2);
    glLightfv(GL_LIGHT2, GL_POSITION, spotPos);
    glLightfv(GL_LIGHT2, GL_SPOT_DIRECTION, spotDir);
    glLightfv(GL_LIGHT2, GL_DIFFUSE, spotColor);
    glLightf(GL_LIGHT2, GL_SPOT_CUTOFF, 30.0f);
    glLightf(GL_LIGHT2, GL_SPOT_EXPONENT, 20.0f);
}

static void lightsOff()
{
    glDisable(GL_LIGHT2);
    glDisable(GL_LIGHT3);
    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_NORMALIZE);
    glDisable(GL_LIGHTING);
}

static void drawMirror(int k)
{
    glPushMatrix();
    glTranslatef(cx(MI[k]), 0.0f, cz(MJ[k]));
    glRotatef(orient[k] == 0 ? 45.0f : -45.0f, 0.0f, 1.0f, 0.0f);   // '/' or '\'
    glColor3f(0.10f, 0.08f, 0.16f);
    box(0.0f, 1.2f, 0.0f, 1.7f, 2.5f, 0.16f);                       // frame
    glColor3f(0.40f, 0.55f, 0.80f);
    box(0.0f, 1.25f, 0.0f, 1.4f, 2.1f, 0.22f);                      // glass
    glPopMatrix();
}

void drawMirrors(float t)
{
    if (!active) return;

    // the moon lantern: a pedestal and a pulsing orb
    glColor3f(0.14f, 0.11f, 0.19f);
    box(px[0], 0.7f, pz[0], 0.7f, 1.4f, 0.7f);
    glColor3f(0.9f, 0.95f, 1.0f);
    glPushMatrix();
    glTranslatef(px[0], BEAM_Y, pz[0]);
    glutSolidSphere(0.25f + 0.04f * sin(t * 3.0f), 16, 16);
    glPopMatrix();

    drawBeam();

    if (!won) {                                      // marker under the selected mirror
        glColor3f(0.9f, 0.1f, 0.2f);
        box(cx(MI[sel]), 0.05f, cz(MJ[sel]), 2.0f, 0.04f, 2.0f);
    }

    lightsOn();
    for (int k = 0; k < M; k++) drawMirror(k);
    lightsOff();

    if (won) {                                       // ring around the crystal
        glColor3f(0.9f, 0.95f, 1.0f);
        glPushMatrix();
        glTranslatef(cx(TI), 3.2f, cz(TJ));
        glRotatef(90.0f, 1.0f, 0.0f, 0.0f);
        glutSolidTorus(0.05, 1.2f + 0.15f * sin(t * 4.0f), 8, 32);
        glPopMatrix();
    }
}

void drawMirrorsHUD(int w, int h)
{
    glColor3f(1.0f, 1.0f, 1.0f);
    if (won) {
        drawText(w, h, w / 2 - 190, h - 50, "Both seals are broken!  Press SPACE to strike");
        //drawText(w, h, w / 2 - 200, h - 50, "Both seals are broken!  Dracula is defeated!");
    } else {
        drawText(w, h, w / 2 - 150, h - 50, "Guide the moonbeam to the crystal");
        drawText(w, h, 20, 20, "TAB: select mirror    SPACE: turn it");
    }
}

void nextMirror() { if (active && !won) sel = (sel + 1) % M; }

void flipMirror()
{
    if (!active || won) return;
    orient[sel] = 1 - orient[sel];
    trace();                                         // the beam updates at once
}

bool mirrorsActive() { return active; }
bool mirrorsWon()    { return won; }