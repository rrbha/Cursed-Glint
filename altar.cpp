// altar.cpp - the altar (3 cubes) and the floating crystal
#include "altar.h"
#include <GL/freeglut.h>
#include <math.h>

// where they stand
static const float X = 1.0f, Z = -10.0f;

// cube from -1 to 1
static void drawCube()
{
    glBegin(GL_QUADS);
    glVertex3f(-1, -1,  1); glVertex3f( 1, -1,  1); glVertex3f( 1,  1,  1); glVertex3f(-1,  1,  1);  // front
    glVertex3f(-1, -1, -1); glVertex3f(-1,  1, -1); glVertex3f( 1,  1, -1); glVertex3f( 1, -1, -1);  // back
    glVertex3f(-1,  1, -1); glVertex3f(-1,  1,  1); glVertex3f( 1,  1,  1); glVertex3f( 1,  1, -1);  // top
    glVertex3f(-1, -1, -1); glVertex3f( 1, -1, -1); glVertex3f( 1, -1,  1); glVertex3f(-1, -1,  1);  // bottom
    glVertex3f( 1, -1, -1); glVertex3f( 1,  1, -1); glVertex3f( 1,  1,  1); glVertex3f( 1, -1,  1);  // right
    glVertex3f(-1, -1, -1); glVertex3f(-1, -1,  1); glVertex3f(-1,  1,  1); glVertex3f(-1,  1, -1);  // left
    glEnd();
}

// one altar step: height of its center, and its half sizes
static void step(float y, float sx, float sy, float sz)
{
    glPushMatrix();
    glTranslatef(X, y, Z);
    glScalef(sx, sy, sz);
    drawCube();
    glPopMatrix();
}

void drawAltar()
{
    glColor3f(0.12f, 0.10f, 0.15f);  step(0.15f, 1.30f, 0.15f, 1.30f);   // bottom step
    glColor3f(0.16f, 0.14f, 0.20f);  step(0.75f, 0.95f, 0.45f, 0.95f);   // middle
    glColor3f(0.22f, 0.19f, 0.28f);  step(1.30f, 1.10f, 0.10f, 1.10f);   // top plate
}

void drawCrystal(float t)
{
    float y = 3.2f + 0.35f * sin(t);          // floats up and down

    // a light above and in front, so the faces catch highlights
    GLfloat lightPos[] = { X, 7.0f, -3.0f, 1.0f };
    GLfloat white[]    = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat ambient[]  = { 0.2f, 0.2f, 0.2f, 1.0f };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white);

    // deep red body, white highlights, and a red glow from inside
    GLfloat matAmb[]  = { 0.30f, 0.04f, 0.08f, 1.0f };
    GLfloat matDiff[] = { 0.90f, 0.10f, 0.18f, 1.0f };
    GLfloat matSpec[] = { 1.0f, 0.9f, 0.9f, 1.0f };
    GLfloat matEmit[] = { 0.35f, 0.03f, 0.06f, 1.0f };
    glMaterialfv(GL_FRONT, GL_AMBIENT, matAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, matDiff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
    glMaterialfv(GL_FRONT, GL_EMISSION, matEmit);
    glMaterialf(GL_FRONT, GL_SHININESS, 90.0f);

    // two six-sided cones joined at their bases = a crystal
    glPushMatrix();
    glTranslatef(X, y, Z);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);      // point the cone up
    glutSolidCone(0.6, 1.4, 6, 1);            // upper half
    glRotatef(180.0f, 1.0f, 0.0f, 0.0f);      // flip
    glutSolidCone(0.6, 1.4, 6, 1);            // lower half
    glPopMatrix();

    // turn the red glow off, so the axe does not glow too
    GLfloat noGlow[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glMaterialfv(GL_FRONT, GL_EMISSION, noGlow);

    glDisable(GL_NORMALIZE);
    glDisable(GL_LIGHT0);
    glDisable(GL_LIGHTING);
}