#include "viewmodel.h"
#include "mesh.h"
#include <GL/freeglut.h>
#include <math.h>

static Mesh axeMesh;

// Tuning values: change these after you see the result
static const float VIEW_SCALE = 0.2f;

static const float AXE_SCALE = 1.4f;
static const float AXE_X = 0.0f, AXE_Y = 1.0f, AXE_Z = 0.0f;
static const float AXE_ROT_X = -40.0f, AXE_ROT_Y = -30.0f, AXE_ROT_Z = 0.0f;

bool loadViewModel()
{
    return loadMesh("media/axe.obj", axeMesh);
}

static void drawAxe()
{
    glColor3f(0.62f, 0.78f, 0.90f);
    glPushMatrix();
    glTranslatef(AXE_X, AXE_Y, AXE_Z);
    glRotatef(AXE_ROT_Y, 0.0f, 1.0f, 0.0f);
    glRotatef(AXE_ROT_X, 1.0f, 0.0f, 0.0f);
    glRotatef(AXE_ROT_Z, 0.0f, 0.0f, 1.0f);
    glScalef(AXE_SCALE, AXE_SCALE, AXE_SCALE);
    drawMesh(axeMesh);
    glPopMatrix();
}

void drawViewModel(float swing, float t)
{
    // Cold blue light from the left side
    GLfloat lightPos[]   = { -1.0f, 1.5f, 0.5f, 0.0f };
    GLfloat lightColor[] = {  0.35f, 0.45f, 0.75f, 1.0f };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT1);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glLightfv(GL_LIGHT1, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, lightColor);

    // Small up and down breathing motion
    float bob = 0.02f * sin(t * 1.5f);

    glPushMatrix();
    glTranslatef(0.6f, -0.55f + bob, -1.2f);
    glRotatef(swing, 0.0f, 0.0f, 1.0f);
    glRotatef(20.0f, 0.0f, 0.0f, 1.0f);
    glScalef(VIEW_SCALE, VIEW_SCALE, VIEW_SCALE);

    drawAxe();

    glPopMatrix();

    glDisable(GL_COLOR_MATERIAL);
    glDisable(GL_LIGHT1);
    glDisable(GL_LIGHTING);
}