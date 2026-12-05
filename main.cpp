// main.cpp - an empty room with a tiled floor, same size and colors as the hall
#include <GL/freeglut.h>
#include <math.h>
#include "viewmodel.h"
#include "altar.h"      
#include "dracula.h" 
#include "bats.h"          
#include "mirrors.h"
#include "hud.h"           

void drawFloor()
{
    float g = 0.05f;   // gap between tiles

    glBegin(GL_QUADS);
    for (int i = 0; i < 12; i++)
    {
        for (int j = 0; j < 11; j++)
        {
            if ((i + j) % 2 == 0) glColor3f(0.085f, 0.080f, 0.110f);
            else                  glColor3f(0.065f, 0.060f, 0.090f);

            float x0 = -15 + 2.5f * i + g, x1 = x0 + 2.4f;
            float z0 = -18 + 2.5f * j + g, z1 = z0 + 2.4f;

            glVertex3f(x0, 0, z1); glVertex3f(x1, 0, z1);
            glVertex3f(x1, 0, z0); glVertex3f(x0, 0, z0);
        }
    }
    glEnd();
}

void drawWalls()
{
    glBegin(GL_QUADS);

    glColor3f(0.11f, 0.09f, 0.15f);
    // back wall
    glVertex3f(-15, 0, -18); glVertex3f(15, 0, -18); glVertex3f(15, 12, -18); glVertex3f(-15, 12, -18);
    // left wall
    glVertex3f(-15, 0, -18); glVertex3f(-15, 0, 10); glVertex3f(-15, 12, 10); glVertex3f(-15, 12, -18);
    // right wall
    glVertex3f(15, 0, -18); glVertex3f(15, 0, 10); glVertex3f(15, 12, 10); glVertex3f(15, 12, -18);

    // ceiling
    glColor3f(0.04f, 0.035f, 0.06f);
    glVertex3f(-15, 12, -18); glVertex3f(15, 12, -18); glVertex3f(15, 12, 10); glVertex3f(-15, 12, 10);

    glEnd();
}

void drawColumn(float x, float z)
{
    glPushMatrix();
    glTranslatef(x, 6.0f, z);       // center at height 6, so it stands on the floor
    glScalef(1.6f, 12.0f, 1.6f);    // width, height, depth
    glutSolidCube(1.0f);            // a cube of size 1, stretched into a column
    glPopMatrix();
}


void drawColumns()
{
    glColor3f(0.14f, 0.11f, 0.19f);

    float zs[3] = { -12, -4, 4 };
    for (int k = 0; k < 3; k++)
    {
        drawColumn(-12, zs[k]);     // left side
        drawColumn( 12, zs[k]);     // right side
    }
}

static int winW = 900, winH = 600;
static float strikeStart = -1.0f;    // 
static bool  crystalBroken = false;  //

void display()
{
    float timeNow = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
    updateBats(timeNow);                                   




    // 
    float strike = 0.0f;
    if (strikeStart >= 0.0f) {
        float s = (timeNow - strikeStart) / 1.2f;
        if (s >= 0.5f) crystalBroken = true;          // the axe hits the crystal
        if (s < 1.0f)  strike = sin(s * 3.14159f);
    }





    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0, 3.0, 9.0,
              0.0, 3.0, -1.0,
              0.0, 1.0, 0.0);

    drawFloor();
    drawWalls();
    drawColumns();
    drawAltar();
    if (!crystalBroken) drawCrystal(timeNow); //drawCrystal(timeNow);
    if (!batsActive() && !mirrorsWon())                    // Dracula hides while he is a bat
        drawDracula(-9.0f, -15.5f, 0.0f, timeNow);
    drawBats();                                            
    drawMirrors(timeNow);                                  

    // --- Viewmodel (axe) second pass ---
    float swing = 3.0f * sin(timeNow * 1.5f) + 70.0f * strike;       //float swing = 3.0f * sin(timeNow * 1.5f);
    glClear(GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluPerspective(60.0, (double)winW / winH, 0.05, 10.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    drawViewModel(swing, timeNow);

    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    if (mirrorsActive()) drawMirrorsHUD(winW, winH);       
    else                 drawBatsHUD(winW, winH);

    if (crystalBroken)   //
        drawText(winW, winH, winW / 2 - 150, winH - 90, "Mei Mei breaks the crystal. You win!");
    
    
        glutSwapBuffers();
}

void reshape(int w, int h)
{
    if (h == 0) h = 1;
    winW = w;
    winH = h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, (float)w / h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}



void keyboard(unsigned char key, int, int)
{
    switch (key) {
    case 27:  glutLeaveMainLoop(); break;                                       // ESC
    case 13:  if (mirrorsActive()) break;                                       // ENTER
              if (batsWon()) startMirrors(); else startBats(); break;
    case 9:   if (mirrorsActive()) nextMirror(); else nextBat(); break;         // TAB
    case ' ': if (mirrorsWon()) {                                               // SPACE
                  if (strikeStart < 0.0f) strikeStart = glutGet(GLUT_ELAPSED_TIME) / 1000.0f;
              }
              else if (mirrorsActive()) flipMirror();
              else strikeBat();
              break;
    case 'f': toggleCrowEyes(); break;
    case 'r': if (batsLost()) startBats(); break;
    }
}


// void keyboard(unsigned char key, int, int)
// {
//     switch (key) {
//     case 27:  glutLeaveMainLoop(); break;                                       // ESC
//     case 13:  if (batsWon()) startMirrors(); else startBats(); break;           // ENTER
//     case 9:   if (mirrorsActive()) nextMirror(); else nextBat(); break;         // TAB
//     case ' ': if (mirrorsActive()) flipMirror(); else strikeBat(); break;       // SPACE
//     case 'f': toggleCrowEyes(); break;
//     case 'r': if (batsLost()) startBats(); break;
//     }
// }

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Empty Room");

    glClearColor(0.01f, 0.01f, 0.02f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    loadViewModel();
    glutIdleFunc(glutPostRedisplay);   // keeps the animation running

    glutMainLoop();
    return 0;
}   