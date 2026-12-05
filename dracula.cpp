// dracula.cpp - Dracula: black silhouette with red eyes
#include <GL/freeglut.h>   // Mac: <GLUT/glut.h>
#include <math.h>
#include "dracula.h"

static void color(float r, float g, float b) {
    glColor3f(r, g, b);
}

// one slanted eye (side = -1 left, +1 right)
static void eyeShape(float side) {
    glBegin(GL_TRIANGLES);
    glVertex3f(side * 0.167f,  0.113f, 0.0f);   // outer corner (high)
    glVertex3f(side * -0.273f, -0.097f, 0.0f);  // inner tip (low)
    glVertex3f(side * 0.107f, -0.017f, 0.0f);
    glEnd();
}

// a red glow behind the eye: two wider layers, then the bright eye
static void drawEye(float side) {
    glPushMatrix();
    glTranslatef(side * 0.353f, 6.267f, 0.58f);

    glPushMatrix();
    glScalef(2.0f, 2.0f, 1.0f);
    color(0.22f, 0.0f, 0.04f);
    eyeShape(side);
    glPopMatrix();

    glTranslatef(0.0f, 0.0f, 0.03f);
    glPushMatrix();
    glScalef(1.45f, 1.45f, 1.0f);
    color(0.60f, 0.02f, 0.05f);
    eyeShape(side);
    glPopMatrix();

    glTranslatef(0.0f, 0.0f, 0.03f);
    color(1.0f, 0.15f, 0.10f);
    eyeShape(side);
    glPopMatrix();
}

// the black silhouette: cloak, pointed shoulder wings, collar and head
static void drawSilhouette(float r, float g, float b, float sway, float t) {
    color(r, g, b);
    float hw = 2.6f + sway;                     // half width of the hem

    // cloak body
    glBegin(GL_QUADS);
    glVertex3f(-1.1f, 5.3f, 0.0f);
    glVertex3f( 1.1f, 5.3f, 0.0f);
    glVertex3f(  hw,  0.6f, 0.0f);
    glVertex3f( -hw,  0.6f, 0.0f);
    glEnd();

    // pointed wings at the shoulders
    glBegin(GL_TRIANGLES);
    glVertex3f(-1.1f, 5.3f, 0.0f); glVertex3f(-2.1f, 3.6f, 0.0f); glVertex3f(-1.2f, 2.4f, 0.0f);
    glVertex3f( 1.1f, 5.3f, 0.0f); glVertex3f( 2.1f, 3.6f, 0.0f); glVertex3f( 1.2f, 2.4f, 0.0f);
    glEnd();

    // ragged hem
    int n = 7;
    float w = 2 * hw / n;
    glBegin(GL_TRIANGLES);
    for (int i = 0; i < n; i++) {
        float x0 = -hw + i * w;
        glVertex3f(x0,         0.6f, 0.0f);
        glVertex3f(x0 + w,     0.6f, 0.0f);
        glVertex3f(x0 + w / 2, 0.15f + 0.15f * sin(t * 2.0f + i), 0.0f);
    }
    glEnd();

    // tall pointed collar
    glBegin(GL_TRIANGLES);
    glVertex3f(-0.45f, 5.0f, 0.1f); glVertex3f(-1.5f, 6.9f, 0.1f); glVertex3f(-0.05f, 5.9f, 0.1f);
    glVertex3f( 0.45f, 5.0f, 0.1f); glVertex3f( 1.5f, 6.9f, 0.1f); glVertex3f( 0.05f, 5.9f, 0.1f);
    glEnd();

    // head
    glPushMatrix();
    glTranslatef(0.0f, 6.3f, 0.0f);
    glScalef(0.6f, 0.8f, 0.55f);
    glutSolidSphere(1.0, 24, 24);
    glPopMatrix();
}

// soft folds in the cloak, a bit lighter than the black
static void drawFolds(float sway) {
    float hw = 2.6f + sway;
    color(0.07f, 0.06f, 0.08f);
    glBegin(GL_LINES);
    for (int i = 0; i < 5; i++) {
        float f = -1.0f + 0.5f * i;             // spread from left to right
        glVertex3f(f * 0.8f,        4.8f, 0.01f);
        glVertex3f(f * hw * 0.95f,  0.7f, 0.01f);
    }
    glEnd();
}

void drawDracula(float x, float z, float turn, float t) {
    float sway = 0.2f * sin(t * 1.2f);

    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(turn, 0.0f, 1.0f, 0.0f);
    glScalef(1.3f, 1.3f, 1.3f);

    // dark-red rim behind the silhouette
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.25f);
    glScalef(1.07f, 1.03f, 1.0f);
    drawSilhouette(0.30f, 0.0f, 0.06f, sway, t);
    glPopMatrix();

    drawSilhouette(0.02f, 0.015f, 0.03f, sway, t);   // the black shadow
    drawFolds(sway);
    drawEye(-1.0f);
    drawEye( 1.0f);
    glPopMatrix();
}