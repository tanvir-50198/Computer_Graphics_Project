#include <iostream>
#include <stdlib.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include <ctime>

using namespace std;


enum Scene { VILLAGE, CITY };
Scene currentScene = VILLAGE;
bool isNight = false;



float cloudMoveX = 0.0f;
float cloudMoveY = 0.0f;
float boatX1 = 0.0f;
float boatX2 = 0.0f;
float boatSpeed = 1.0f;

//  CITY GLOBALS
float carX1 = 0.0f;
float carX2 = 1000.0f;
float carSpeed_city = 2.0f;
float cloudOffset_city = 0.0f;



//  COMMON HELPERS
void drawCircle(float cx, float cy, float r)
{
    glPushMatrix();
    glTranslatef(cx, cy, 0.0f);
    glBegin(GL_POLYGON);
    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.14159f / 180.0f;
        glVertex2f(r * cos(angle), r * sin(angle));
    }
    glEnd();
    glPopMatrix();
}

void sun()
{
    if (!isNight)
    {
        glColor3f(1.0f, 1.0f, 0.0f);
        drawCircle(800, 700, 40);
    }
    else
    {
        glColor3f(0.95f, 0.95f, 1.0f);
        drawCircle(800, 700, 40);
    }
}

void sky_village()
{
    if (!isNight) glColor3f(0.53f, 0.81f, 0.92f);
    else glColor3f(0.05f, 0.05f, 0.25f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 500);
    glVertex2f(0, 750);
    glVertex2f(1000, 750);
    glVertex2f(1000, 500);
    glEnd();
}

void ground_village()
{
    if (!isNight) glColor3f(0.0f, 0.80f, 0.0f);
    else glColor3f(0.05f, 0.25f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(0, 0);
    glVertex2f(0, 250);
    glVertex2f(1000, 250);
    glVertex2f(1000, 0);
    glEnd();
}

void ground2_village()
{
    if (!isNight)
    {
        glColor3f(0.55f, 0.27f, 0.07f);
        glBegin(GL_POLYGON);
        glVertex2f(1000,550);
        glVertex2f(0, 550);
        glVertex2f(0, 510);
        glVertex2f(80, 530);
        glVertex2f(160, 500);
        glVertex2f(240, 530);
        glVertex2f(320, 505);
        glVertex2f(400, 490);
        glVertex2f(480, 530);
        glVertex2f(560, 510);
        glVertex2f(640, 520);
        glVertex2f(720, 500);
        glVertex2f(800, 520);
        glVertex2f(880, 500);
        glVertex2f(960, 510);
        glVertex2f(1040, 500);
        glEnd();
        glColor3f(0.3f, 0.6f, 0.2f);
        glBegin(GL_POLYGON);
        glVertex2f(1000,550);
        glVertex2f(0, 550);
        glVertex2f(0, 520);
        glVertex2f(80, 540);
        glVertex2f(160, 510);
        glVertex2f(240, 540);
        glVertex2f(320, 515);
        glVertex2f(400, 500);
        glVertex2f(480, 540);
        glVertex2f(560, 520);
        glVertex2f(640, 530);
        glVertex2f(720, 510);
        glVertex2f(800, 530);
        glVertex2f(880, 510);
        glVertex2f(960, 520);
        glVertex2f(1040, 510);
        glEnd();
    }
    else
    {
        glColor3f(0.35f, 0.17f, 0.04f);
        glBegin(GL_POLYGON);
        glVertex2f(1000,550);
        glVertex2f(0, 550);
        glVertex2f(0, 510);
        glVertex2f(80, 530);
        glVertex2f(160, 500);
        glVertex2f(240, 530);
        glVertex2f(320, 505);
        glVertex2f(400, 490);
        glVertex2f(480, 530);
        glVertex2f(560, 510);
        glVertex2f(640, 520);
        glVertex2f(720, 500);
        glVertex2f(800, 520);
        glVertex2f(880, 500);
        glVertex2f(960, 510);
        glVertex2f(1040, 500);
        glEnd();
        glColor3f(0.15f, 0.35f, 0.1f);
        glBegin(GL_POLYGON);
        glVertex2f(1000,550);
        glVertex2f(0, 550);
        glVertex2f(0, 520);
        glVertex2f(80, 540);
        glVertex2f(160, 510);
        glVertex2f(240, 540);
        glVertex2f(320, 515);
        glVertex2f(400, 500);
        glVertex2f(480, 540);
        glVertex2f(560, 520);
        glVertex2f(640, 530);
        glVertex2f(720, 510);
        glVertex2f(800, 530);
        glVertex2f(880, 510);
        glVertex2f(960, 520);
        glVertex2f(1040, 510);
        glEnd();
    }
}

void lastHill_village()
{
    if (!isNight) glColor3f(0.35f, 0.55f, 0.20f);
    else glColor3f(0.15f, 0.25f, 0.10f);
    glBegin(GL_POLYGON);
    glVertex2f(700, 250);
    glVertex2f(950, 250);
    glVertex2f(1000, 300);
    glVertex2f(980, 420);
    glVertex2f(900, 460);
    glVertex2f(820, 440);
    glVertex2f(750, 380);
    glVertex2f(700, 320);
    glEnd();
    glColor3f(0.3f, 0.7f, 0.1f);
    for(int i = 720; i < 980; i += 20)
    {
        glBegin(GL_LINES);
        glVertex2f(i, 360);
        glVertex2f(i+8, 370);
        glEnd();
    }
}

void river_village()
{
    if (!isNight) glColor3f(0.0f, 0.5f, 0.8f);
    else glColor3f(0.0f, 0.1f, 0.4f);
    glBegin(GL_QUADS);
    glVertex2f(0, 250);
    glVertex2f(1000, 250);
    glVertex2f(1000, 550);
    glVertex2f(0, 550);
    glEnd();
}


void cloud1()
{
    glPushMatrix();
    glTranslatef(cloudMoveX, 0.0f, 0.0f);
    if (!isNight) glColor3f(0.85f, 0.85f, 0.85f);
    else glColor3f(0.3f, 0.3f, 0.4f);
    drawCircle(5, 675, 25);
    drawCircle(20, 665, 25);
    drawCircle(40, 675, 30);
    drawCircle(60, 665, 25);
    drawCircle(80, 675, 25);
    glPopMatrix();
}

void cloud2()
{
    glPushMatrix();
    glTranslatef(cloudMoveY, 50.0f, 0.0f);
    if (!isNight) glColor3f(0.95f, 0.95f, 0.95f);
    else glColor3f(0.4f, 0.4f, 0.5f);
    drawCircle(300, 650, 30);
    drawCircle(325, 640, 30);
    drawCircle(350, 650, 35);
    drawCircle(375, 640, 30);
    drawCircle(400, 650, 30);
    glPopMatrix();
}

void mountain_village()
{
    glBegin(GL_TRIANGLES);
    if (!isNight) glColor3f(0.25f, 0.45f, 0.25f);
    else glColor3f(0.10f, 0.20f, 0.10f);
    glVertex2f(-100, 500);
    glVertex2f(200, 500);
    glVertex2f(60, 650);

    if (!isNight) glColor3f(0.28f, 0.50f, 0.28f);
    else glColor3f(0.12f, 0.22f, 0.12f);
    glVertex2f(50, 500);
    glVertex2f(350, 500);
    glVertex2f(180, 700);

    if (!isNight) glColor3f(0.22f, 0.40f, 0.22f);
    else glColor3f(0.10f, 0.18f, 0.10f);
    glVertex2f(200, 500);
    glVertex2f(650, 500);
    glVertex2f(430, 750);

    if (!isNight) glColor3f(0.30f, 0.55f, 0.30f);
    else glColor3f(0.14f, 0.25f, 0.14f);
    glVertex2f(450, 500);
    glVertex2f(850, 500);
    glVertex2f(650, 700);

    if (!isNight) glColor3f(0.38f, 0.62f, 0.38f);
    else glColor3f(0.16f, 0.28f, 0.16f);
    glVertex2f(700, 500);
    glVertex2f(1070, 500);
    glVertex2f(900, 650);
    glEnd();

    glColor3f(0.9f, 0.9f, 0.9f);
    glBegin(GL_POLYGON);
    glVertex2f(180, 700);
    glVertex2f(160, 670);
    glVertex2f(170, 645);
    glVertex2f(180, 665);
    glVertex2f(190, 650);
    glVertex2f(207, 670);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(430, 750);
    glVertex2f(402, 720);
    glVertex2f(420, 700);
    glVertex2f(430, 720);
    glVertex2f(440, 700);
    glVertex2f(457, 720);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(650, 700);
    glVertex2f(620, 670);
    glVertex2f(640, 650);
    glVertex2f(650, 670);
    glVertex2f(660, 650);
    glVertex2f(680, 670);
    glEnd();
}


void house_village()
{
    glPushMatrix();

    glTranslatef(150, 100, 0);
    glScalef(1.1f, 1.1f, 1.0f);
    glTranslatef(-150, -100, 0);

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2d(80, 200);
    glVertex2d(290, 200);
    glVertex2d(255, 270);
    glVertex2d(115, 270);
    glEnd();

    if (!isNight) glColor3f(1.0f, 0.87f, 0.68f);
    else glColor3f(0.55f, 0.50f, 0.40f);

    glBegin(GL_POLYGON);
    glVertex2d(95, 200);
    glVertex2d(150, 200);
    glVertex2d(122, 245);
    glEnd();

    if (!isNight) glColor3f(1.0f, 0.87f, 0.68f);
    else glColor3f(0.50f, 0.45f, 0.35f);

    glBegin(GL_POLYGON);
    glVertex2d(95, 110);
    glVertex2d(160, 110);
    glVertex2d(160, 200);
    glVertex2d(95, 200);
    glEnd();

    if (!isNight) glColor3f(0.87f, 0.72f, 0.53f);
    else glColor3f(0.45f, 0.35f, 0.25f);

    glBegin(GL_POLYGON);
    glVertex2d(150, 110);
    glVertex2d(275, 110);
    glVertex2d(275, 200);
    glVertex2d(150, 200);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2d(90, 110);
    glVertex2d(280, 110);
    glVertex2d(280, 98);
    glVertex2d(90, 98);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(180, 110);
    glVertex2d(210, 110);
    glVertex2d(210, 170);
    glVertex2d(180, 170);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(110, 135);
    glVertex2d(135, 135);
    glVertex2d(135, 165);
    glVertex2d(110, 165);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(235, 135);
    glVertex2d(260, 135);
    glVertex2d(260, 165);
    glVertex2d(235, 165);
    glEnd();

    if (!isNight) glColor3f(0.82f, 0.41f, 0.12f);
    else glColor3f(0.40f, 0.20f, 0.08f);

    glBegin(GL_POLYGON);
    glVertex2d(280, 195);
    glVertex2d(440, 195);
    glVertex2d(410, 265);
    glVertex2d(315, 265);
    glEnd();

    if (!isNight) glColor3f(0.96f, 0.64f, 0.38f);
    else glColor3f(0.45f, 0.30f, 0.18f);

    glBegin(GL_POLYGON);
    glVertex2d(292, 110);
    glVertex2d(430, 110);
    glVertex2d(430, 198);
    glVertex2d(292, 198);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2d(285, 110);
    glVertex2d(438, 110);
    glVertex2d(438, 98);
    glVertex2d(285, 98);
    glEnd();

    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(345, 110);
    glVertex2d(378, 110);
    glVertex2d(378, 165);
    glVertex2d(345, 165);
    glEnd();

    if (!isNight) glColor3f(0.40f, 0.20f, 0.05f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(305, 135);
    glVertex2d(335, 135);
    glVertex2d(335, 165);
    glVertex2d(305, 165);
    glEnd();

    if (!isNight) glColor3f(0.40f, 0.20f, 0.05f);
    else glColor3f(1.0f, 0.85f, 0.30f);

    glBegin(GL_POLYGON);
    glVertex2d(390, 135);
    glVertex2d(420, 135);
    glVertex2d(420, 165);
    glVertex2d(390, 165);
    glEnd();

    glPopMatrix();
}


void bigRealisticTree_village()
{
    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);
    glBegin(GL_POLYGON);
    glVertex2f(880,0);
    glVertex2f(925,0);
    glVertex2f(870,180);
    glVertex2f(835,180);
    glEnd();
    if (!isNight) glColor3f(0.5f, 0.25f, 0.1f);
    else glColor3f(0.3f, 0.15f, 0.05f);
    glLineWidth(7);
    glBegin(GL_LINES);
    glVertex2f(850,150);
    glVertex2f(730,230);

    glVertex2f(850,130);
    glVertex2f(720,195);

    glVertex2f(875,145);
    glVertex2f(960,190);

    glVertex2f(885,120);
    glVertex2f(980,190);
    glEnd();
    glLineWidth(1);
    if (!isNight)
    {
        glColor3f(0.2f, 0.6f, 0.2f);
        drawCircle(850,210,40);
        drawCircle(815,205,38);
        drawCircle(885,207,39);
        drawCircle(830,225,36);
        drawCircle(870,220,37);

        glColor3f(0.1f, 0.5f, 0.1f);
        drawCircle(780,195,35);
        drawCircle(920,195,36);
        drawCircle(835,240,34);
        drawCircle(875,235,35);
        drawCircle(855,230,38);

        glColor3f(0.3f, 0.7f, 0.2f);
        drawCircle(745,210,33);
        drawCircle(955,208,34);
        drawCircle(810,230,35);
        drawCircle(890,225,36);
        drawCircle(850,245,36);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(720,220,32);
        drawCircle(980,218,32);
        drawCircle(790,240,35);
        drawCircle(910,235,34);
        drawCircle(840,255,34);
        drawCircle(870,250,35);

        glColor3f(0.4f, 0.8f, 0.3f);
        drawCircle(835,218,28);
        drawCircle(865,215,28);
        drawCircle(850,228,30);

        glColor3f(0.25f, 0.65f, 0.25f);
        drawCircle(760,250,30);
        drawCircle(740,265,28);
        drawCircle(790,275,32);
        drawCircle(770,285,28);
        drawCircle(940,240,30);
        drawCircle(960,255,28);
        drawCircle(910,265,32);
        drawCircle(930,275,28);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(850,265,32);
        drawCircle(830,260,30);
        drawCircle(870,260,30);

        glColor3f(0.2f, 0.7f, 0.2f);
        drawCircle(850,305,32);
        drawCircle(830,300,30);
        drawCircle(870,300,30);
    }
    else
    {
        glColor3f(0.1f, 0.3f, 0.1f);
        drawCircle(850,210,40);
        drawCircle(815,205,38);
        drawCircle(885,207,39);
        drawCircle(830,225,36);
        drawCircle(870,220,37);

        glColor3f(0.05f, 0.25f, 0.05f);
        drawCircle(780,195,35);
        drawCircle(920,195,36);
        drawCircle(835,240,34);
        drawCircle(875,235,35);
        drawCircle(855,230,38);

        glColor3f(0.15f, 0.35f, 0.1f);
        drawCircle(745,210,33);
        drawCircle(955,208,34);
        drawCircle(810,230,35);
        drawCircle(890,225,36);
        drawCircle(850,245,36);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(720,220,32);
        drawCircle(980,218,32);
        drawCircle(790,240,35);
        drawCircle(910,235,34);
        drawCircle(840,255,34);
        drawCircle(870,250,35);

        glColor3f(0.2f, 0.4f, 0.15f);
        drawCircle(835,218,28);
        drawCircle(865,215,28);
        drawCircle(850,228,30);

        glColor3f(0.12f, 0.32f, 0.12f);
        drawCircle(760,250,30);
        drawCircle(740,265,28);
        drawCircle(790,275,32);
        drawCircle(770,285,28);
        drawCircle(940,240,30);
        drawCircle(960,255,28);
        drawCircle(910,265,32);
        drawCircle(930,275,28);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(850,265,32);
        drawCircle(830,260,30);
        drawCircle(870,260,30);

        glColor3f(0.1f, 0.35f, 0.1f);
        drawCircle(850,305,32);
        drawCircle(830,300,30);
        drawCircle(870,300,30);
    }
}

void bigRealisticTree2_village()
{
    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2f(730,0);
    glVertex2f(775,0);
    glVertex2f(720,180);
    glVertex2f(685,180);
    glEnd();

    if (!isNight) glColor3f(0.5f, 0.25f, 0.1f);
    else glColor3f(0.3f, 0.15f, 0.05f);
    glLineWidth(7);
    glBegin(GL_LINES);
    glVertex2f(700,150);
    glVertex2f(580,230);

    glVertex2f(700,130);
    glVertex2f(570,195);

    glVertex2f(725,145);
    glVertex2f(810,190);

    glVertex2f(735,120);
    glVertex2f(830,190);
    glEnd();
    glLineWidth(1);
    if (!isNight)
    {
        glColor3f(0.2f, 0.6f, 0.2f);
        drawCircle(700,210,40);
        drawCircle(665,205,38);
        drawCircle(735,207,39);
        drawCircle(680,225,36);
        drawCircle(720,220,37);

        glColor3f(0.1f, 0.5f, 0.1f);
        drawCircle(630,195,35);
        drawCircle(770,195,36);
        drawCircle(685,240,34);
        drawCircle(725,235,35);
        drawCircle(705,230,38);

        glColor3f(0.3f, 0.7f, 0.2f);
        drawCircle(595,210,33);
        drawCircle(805,208,34);
        drawCircle(660,230,35);
        drawCircle(740,225,36);
        drawCircle(700,245,36);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(570,220,32);
        drawCircle(830,218,32);
        drawCircle(640,240,35);
        drawCircle(760,235,34);
        drawCircle(690,255,34);
        drawCircle(720,250,35);

        glColor3f(0.4f, 0.8f, 0.3f);
        drawCircle(685,218,28);
        drawCircle(715,215,28);
        drawCircle(700,228,30);

        glColor3f(0.25f, 0.65f, 0.25f);
        drawCircle(610,250,30);
        drawCircle(590,265,28);
        drawCircle(640,275,32);
        drawCircle(620,285,28);
        drawCircle(790,240,30);
        drawCircle(810,255,28);
        drawCircle(760,265,32);
        drawCircle(780,275,28);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(700,265,32);
        drawCircle(680,260,30);
        drawCircle(720,260,30);
        glColor3f(0.2f, 0.7f, 0.2f);
        drawCircle(700,305,32);
        drawCircle(680,300,30);
        drawCircle(720,300,30);
    }
    else
    {
        glColor3f(0.1f, 0.3f, 0.1f);
        drawCircle(700,210,40);
        drawCircle(665,205,38);
        drawCircle(735,207,39);
        drawCircle(680,225,36);
        drawCircle(720,220,37);

        glColor3f(0.05f, 0.25f, 0.05f);
        drawCircle(630,195,35);
        drawCircle(770,195,36);
        drawCircle(685,240,34);
        drawCircle(725,235,35);
        drawCircle(705,230,38);

        glColor3f(0.15f, 0.35f, 0.1f);
        drawCircle(595,210,33);
        drawCircle(805,208,34);
        drawCircle(660,230,35);
        drawCircle(740,225,36);
        drawCircle(700,245,36);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(570,220,32);
        drawCircle(830,218,32);
        drawCircle(640,240,35);
        drawCircle(760,235,34);
        drawCircle(690,255,34);
        drawCircle(720,250,35);

        glColor3f(0.2f, 0.4f, 0.15f);
        drawCircle(685,218,28);
        drawCircle(715,215,28);
        drawCircle(700,228,30);

        glColor3f(0.12f, 0.32f, 0.12f);
        drawCircle(610,250,30);
        drawCircle(590,265,28);
        drawCircle(640,275,32);
        drawCircle(620,285,28);
        drawCircle(790,240,30);
        drawCircle(810,255,28);
        drawCircle(760,265,32);
        drawCircle(780,275,28);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(700,265,32);
        drawCircle(680,260,30);
        drawCircle(720,260,30);

        glColor3f(0.1f, 0.35f, 0.1f);
        drawCircle(700,305,32);
        drawCircle(680,300,30);
        drawCircle(720,300,30);
    }
}
void bigRealisticTree3_village()
{

    float offsetX = -650;  // left shift
    float offsetY = 130;   // up shift

//  Tree Trunk
    if (!isNight) glColor3f(0.55f, 0.27f, 0.07f);
    else glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2f(880 + offsetX, 0 + offsetY);
    glVertex2f(925 + offsetX, 0 + offsetY);
    glVertex2f(870 + offsetX, 180 + offsetY);
    glVertex2f(835 + offsetX, 180 + offsetY);
    glEnd();

//  Branch Lines
    if (!isNight) glColor3f(0.5f, 0.25f, 0.1f);
    else glColor3f(0.3f, 0.15f, 0.05f);

    glLineWidth(7);
    glBegin(GL_LINES);

    glVertex2f(850 + offsetX, 150 + offsetY);
    glVertex2f(730 + offsetX, 230 + offsetY);

    glVertex2f(850 + offsetX, 130 + offsetY);
    glVertex2f(720 + offsetX, 195 + offsetY);

    glVertex2f(875 + offsetX, 145 + offsetY);
    glVertex2f(960 + offsetX, 190 + offsetY);

    glVertex2f(885 + offsetX, 120 + offsetY);
    glVertex2f(980 + offsetX, 190 + offsetY);

    glEnd();

    glLineWidth(1);

// ================= Leaves =================
    if (!isNight)
    {

        glColor3f(0.2f, 0.6f, 0.2f);
        drawCircle(850 + offsetX, 210 + offsetY, 40);
        drawCircle(815 + offsetX, 205 + offsetY, 38);
        drawCircle(885 + offsetX, 207 + offsetY, 39);
        drawCircle(830 + offsetX, 225 + offsetY, 36);
        drawCircle(870 + offsetX, 220 + offsetY, 37);

        glColor3f(0.1f, 0.5f, 0.1f);
        drawCircle(780 + offsetX, 195 + offsetY, 35);
        drawCircle(920 + offsetX, 195 + offsetY, 36);
        drawCircle(835 + offsetX, 240 + offsetY, 34);
        drawCircle(875 + offsetX, 235 + offsetY, 35);
        drawCircle(855 + offsetX, 230 + offsetY, 38);

        glColor3f(0.3f, 0.7f, 0.2f);
        drawCircle(745 + offsetX, 210 + offsetY, 33);
        drawCircle(955 + offsetX, 208 + offsetY, 34);
        drawCircle(810 + offsetX, 230 + offsetY, 35);
        drawCircle(890 + offsetX, 225 + offsetY, 36);
        drawCircle(850 + offsetX, 245 + offsetY, 36);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(720 + offsetX, 220 + offsetY, 32);
        drawCircle(980 + offsetX, 218 + offsetY, 32);
        drawCircle(790 + offsetX, 240 + offsetY, 35);
        drawCircle(910 + offsetX, 235 + offsetY, 34);
        drawCircle(840 + offsetX, 255 + offsetY, 34);
        drawCircle(870 + offsetX, 250 + offsetY, 35);

        glColor3f(0.4f, 0.8f, 0.3f);
        drawCircle(835 + offsetX, 218 + offsetY, 28);
        drawCircle(865 + offsetX, 215 + offsetY, 28);
        drawCircle(850 + offsetX, 228 + offsetY, 30);

        glColor3f(0.25f, 0.65f, 0.25f);
        drawCircle(760 + offsetX, 250 + offsetY, 30);
        drawCircle(740 + offsetX, 265 + offsetY, 28);
        drawCircle(790 + offsetX, 275 + offsetY, 32);
        drawCircle(770 + offsetX, 285 + offsetY, 28);
        drawCircle(940 + offsetX, 240 + offsetY, 30);
        drawCircle(960 + offsetX, 255 + offsetY, 28);
        drawCircle(910 + offsetX, 265 + offsetY, 32);
        drawCircle(930 + offsetX, 275 + offsetY, 28);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(850 + offsetX, 265 + offsetY, 32);
        drawCircle(830 + offsetX, 260 + offsetY, 30);
        drawCircle(870 + offsetX, 260 + offsetY, 30);

        glColor3f(0.2f, 0.7f, 0.2f);
        drawCircle(850 + offsetX, 305 + offsetY, 32);
        drawCircle(830 + offsetX, 300 + offsetY, 30);
        drawCircle(870 + offsetX, 300 + offsetY, 30);

    }
    else
    {

        glColor3f(0.1f, 0.3f, 0.1f);
        drawCircle(850 + offsetX, 210 + offsetY, 40);
        drawCircle(815 + offsetX, 205 + offsetY, 38);
        drawCircle(885 + offsetX, 207 + offsetY, 39);
        drawCircle(830 + offsetX, 225 + offsetY, 36);
        drawCircle(870 + offsetX, 220 + offsetY, 37);

        glColor3f(0.05f, 0.25f, 0.05f);
        drawCircle(780 + offsetX, 195 + offsetY, 35);
        drawCircle(920 + offsetX, 195 + offsetY, 36);
        drawCircle(835 + offsetX, 240 + offsetY, 34);
        drawCircle(875 + offsetX, 235 + offsetY, 35);
        drawCircle(855 + offsetX, 230 + offsetY, 38);

        glColor3f(0.15f, 0.35f, 0.1f);
        drawCircle(745 + offsetX, 210 + offsetY, 33);
        drawCircle(955 + offsetX, 208 + offsetY, 34);
        drawCircle(810 + offsetX, 230 + offsetY, 35);
        drawCircle(890 + offsetX, 225 + offsetY, 36);
        drawCircle(850 + offsetX, 245 + offsetY, 36);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(720 + offsetX, 220 + offsetY, 32);
        drawCircle(980 + offsetX, 218 + offsetY, 32);
        drawCircle(790 + offsetX, 240 + offsetY, 35);
        drawCircle(910 + offsetX, 235 + offsetY, 34);
        drawCircle(840 + offsetX, 255 + offsetY, 34);
        drawCircle(870 + offsetX, 250 + offsetY, 35);

        glColor3f(0.2f, 0.4f, 0.15f);
        drawCircle(835 + offsetX, 218 + offsetY, 28);
        drawCircle(865 + offsetX, 215 + offsetY, 28);
        drawCircle(850 + offsetX, 228 + offsetY, 30);

        glColor3f(0.12f, 0.32f, 0.12f);
        drawCircle(760 + offsetX, 250 + offsetY, 30);
        drawCircle(740 + offsetX, 265 + offsetY, 28);
        drawCircle(790 + offsetX, 275 + offsetY, 32);
        drawCircle(770 + offsetX, 285 + offsetY, 28);
        drawCircle(940 + offsetX, 240 + offsetY, 30);
        drawCircle(960 + offsetX, 255 + offsetY, 28);
        drawCircle(910 + offsetX, 265 + offsetY, 32);
        drawCircle(930 + offsetX, 275 + offsetY, 28);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(850 + offsetX, 265 + offsetY, 32);
        drawCircle(830 + offsetX, 260 + offsetY, 30);
        drawCircle(870 + offsetX, 260 + offsetY, 30);

        glColor3f(0.1f, 0.35f, 0.1f);
        drawCircle(850 + offsetX, 305 + offsetY, 32);
        drawCircle(830 + offsetX, 300 + offsetY, 30);
        drawCircle(870 + offsetX, 300 + offsetY, 30);
    }

}

void boat1_village()
{
    glPushMatrix();
    glTranslatef(boatX1, 0, 0);
    if (!isNight) glColor3f(0.6f, 0.4f, 0.1f);
    else glColor3f(0.3f, 0.2f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(200,340);
    glVertex2f(240,340);
    glVertex2f(245,352);
    glVertex2f(195,352);
    glEnd();

    if (!isNight) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(1.0f,  0.90f, 0.40f);
    glBegin(GL_TRIANGLES);
    glVertex2f(220,352);
    glVertex2f(220,380);
    glVertex2f(245,352);
    glEnd();

    if (!isNight) glColor3f(0.5f, 0.3f, 0.1f);
    else glColor3f(0.2f, 0.15f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(218,352);
    glVertex2f(222,352);
    glVertex2f(222,385);
    glVertex2f(218,385);
    glEnd();
    glPopMatrix();
}

void boat2_village()
{
    glPushMatrix();
    glTranslatef(boatX2, 0, 0);
    if (!isNight) glColor3f(0.6f, 0.4f, 0.1f);
    else glColor3f(0.3f, 0.2f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(200,420);
    glVertex2f(240,420);
    glVertex2f(245,432);
    glVertex2f(195,432);
    glEnd();
    if (!isNight) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(1.0f,  0.90f, 0.40f);
    glBegin(GL_TRIANGLES);
    glVertex2f(220,432);
    glVertex2f(220,460);
    glVertex2f(195,432);
    glEnd();
    if (!isNight) glColor3f(0.5f, 0.3f, 0.1f);
    else glColor3f(0.2f, 0.15f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(218,432);
    glVertex2f(222,432);
    glVertex2f(222,465);
    glVertex2f(218,465);
    glEnd();
    glPopMatrix();
}



//  CITY DRAWING FUNCTIONS

void drawStars()
{
    if (!isNight) return;
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(2.0f);
    glBegin(GL_POINTS);
    glVertex2f(  3, 361 );
    glVertex2f( 20, 416 );
    glVertex2f( 37, 471 );
    glVertex2f( 54, 526 );
    glVertex2f( 71, 581 );
    glVertex2f( 88, 636 );
    glVertex2f(105, 692 );
    glVertex2f(122, 747 );
    glVertex2f(139, 357 );
    glVertex2f(156, 412 );
    glVertex2f(173, 468 );
    glVertex2f(190, 523 );
    glVertex2f(207, 578 );
    glVertex2f(224, 633 );
    glVertex2f(241, 688 );
    glVertex2f(258, 743 );
    glVertex2f(275, 354 );
    glVertex2f(292, 409 );
    glVertex2f(309, 464 );
    glVertex2f(326, 519 );
    glVertex2f(343, 574 );
    glVertex2f(360, 629 );
    glVertex2f(377, 684 );
    glVertex2f(394, 740 );
    glVertex2f(411, 350 );
    glVertex2f(428, 405 );
    glVertex2f(445, 460 );
    glVertex2f(462, 515 );
    glVertex2f(479, 570 );
    glVertex2f(496, 625 );
    glVertex2f(513, 680 );
    glVertex2f(530, 735 );
    glVertex2f(547, 364 );
    glVertex2f(564, 420 );
    glVertex2f(581, 475 );
    glVertex2f(598, 530 );
    glVertex2f(615, 585 );
    glVertex2f(632, 640 );
    glVertex2f(649, 695 );
    glVertex2f(666, 750 );
    glVertex2f(683, 361 );
    glVertex2f(700, 416 );
    glVertex2f(717, 471 );
    glVertex2f(734, 526 );
    glVertex2f(751, 581 );
    glVertex2f(768, 636 );
    glVertex2f(785, 692 );
    glVertex2f(802, 747 );
    glVertex2f(819, 357 );
    glVertex2f(836, 412 );
    glVertex2f(853, 468 );
    glVertex2f(870, 523 );
    glVertex2f(887, 578 );
    glVertex2f(904, 633 );
    glVertex2f(921, 688 );
    glVertex2f(938, 743 );
    glVertex2f(955, 354 );
    glVertex2f(972, 409 );
    glVertex2f(989, 464 );
    glVertex2f( 10, 519 );
    glVertex2f( 27, 574 );
    glVertex2f( 44, 629 );
    glVertex2f( 61, 684 );
    glVertex2f( 78, 740 );
    glVertex2f( 95, 350 );
    glVertex2f(112, 405 );
    glVertex2f(129, 460 );
    glVertex2f(146, 515 );
    glVertex2f(163, 570 );
    glVertex2f(180, 625 );
    glVertex2f(197, 680 );
    glVertex2f(214, 735 );
    glVertex2f(231, 364 );
    glVertex2f(248, 420 );
    glVertex2f(265, 475 );
    glVertex2f(282, 530 );
    glVertex2f(299, 585 );
    glVertex2f(316, 640 );
    glVertex2f(333, 695 );
    glVertex2f(350, 750 );
    glVertex2f(367, 361 );
    glVertex2f(384, 416 );
    glVertex2f(401, 471 );
    glVertex2f(418, 526 );
    glVertex2f(435, 581 );
    glVertex2f(452, 636 );
    glVertex2f(469, 692 );
    glVertex2f(486, 747 );
    glVertex2f(503, 357 );
    glVertex2f(520, 412 );
    glVertex2f(537, 468 );
    glVertex2f(554, 523 );
    glVertex2f(571, 578 );
    glVertex2f(588, 633 );
    glVertex2f(605, 688 );
    glVertex2f(622, 743 );
    glVertex2f(639, 354 );
    glVertex2f(656, 409 );
    glVertex2f(673, 464 );
    glVertex2f(690, 519 );
    glVertex2f(707, 574 );
    glVertex2f(724, 629 );
    glVertex2f(741, 684 );
    glVertex2f(758, 740 );
    glEnd();
}

void drawSky_city()
{
    if (isNight) glColor3f(0.05f, 0.05f, 0.25f);
    else glColor3f(0.53f, 0.81f, 0.92f);
    glBegin(GL_QUADS);
    glVertex2f(0, 350);
    glVertex2f(1000, 350);
    glVertex2f(1000, 750);
    glVertex2f(0, 750);
    glEnd();
}

void drawSea_city()
{
    if (isNight) glColor3f(0.05f, 0.1f, 0.35f);
    else glColor3f(0.0f, 0.5f, 0.8f);
    glBegin(GL_QUADS);
    glVertex2f(0, 0);
    glVertex2f(1000, 0);
    glVertex2f(1000, 200);
    glVertex2f(0, 200);
    glEnd();
}

void drawRoad_city()
{
    if (isNight) glColor3f(0.15f, 0.15f, 0.25f);
    else glColor3f(0.3f, 0.3f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(0, 200);
    glVertex2f(1000, 200);
    glVertex2f(1000, 300);
    glVertex2f(0, 300);
    glEnd();

    glColor3f(1.0f, 0.9f, 0.1f);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    for (float x = 20; x < 1000; x += 60)
    {
        glVertex2f(x, 250);
        glVertex2f(x+30, 250);
    }
    glEnd();

    glColor3f(0.9f, 0.9f, 0.9f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0, 205);
    glVertex2f(1000, 205);
    glEnd();

    glColor3f(0.9f, 0.9f, 0.9f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(0, 295);
    glVertex2f(1000, 295);
    glEnd();

}



void drawBuilding1()
{
    int bx = 30 ;
    int BASE = 350;

    glColor3f(0.22f, 0.24f, 0.30f);
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+90,BASE);
    glVertex2f(bx+90,BASE+280);
    glVertex2f(bx,BASE+280);
    glEnd();


    if (!isNight)
        glColor3f(0.55f, 0.78f, 0.92f);
    else
        glColor3f(1.0f,  0.90f, 0.40f);

    // Floor 1  (BASE+0 .. BASE+35)
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+2);
    glVertex2f(bx+41, BASE+2);
    glVertex2f(bx+41, BASE+33);
    glVertex2f(bx+7,  BASE+33);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+2);
    glVertex2f(bx+83, BASE+2);
    glVertex2f(bx+83, BASE+33);
    glVertex2f(bx+49, BASE+33);
    glEnd();
    // Floor 2
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+41);
    glVertex2f(bx+41, BASE+41);
    glVertex2f(bx+41, BASE+68);
    glVertex2f(bx+7,  BASE+68);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+41);
    glVertex2f(bx+83, BASE+41);
    glVertex2f(bx+83, BASE+68);
    glVertex2f(bx+49, BASE+68);
    glEnd();
    // Floor 3
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+76);
    glVertex2f(bx+41, BASE+76);
    glVertex2f(bx+41, BASE+103);
    glVertex2f(bx+7, BASE+103);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+76);
    glVertex2f(bx+83, BASE+76);
    glVertex2f(bx+83, BASE+103);
    glVertex2f(bx+49, BASE+103);
    glEnd();
    // Floor 4
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+111);
    glVertex2f(bx+41, BASE+111);
    glVertex2f(bx+41, BASE+138);
    glVertex2f(bx+7,  BASE+138);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+111);
    glVertex2f(bx+83, BASE+111);
    glVertex2f(bx+83, BASE+138);
    glVertex2f(bx+49, BASE+138);
    glEnd();
    // Floor 5
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+146);
    glVertex2f(bx+41, BASE+146);
    glVertex2f(bx+41, BASE+173);
    glVertex2f(bx+7,  BASE+173);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+146);
    glVertex2f(bx+83, BASE+146);
    glVertex2f(bx+83, BASE+173);
    glVertex2f(bx+49, BASE+173);
    glEnd();
    // Floor 6
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+181);
    glVertex2f(bx+41, BASE+181);
    glVertex2f(bx+41, BASE+208);
    glVertex2f(bx+7,  BASE+208);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+181);
    glVertex2f(bx+83, BASE+181);
    glVertex2f(bx+83, BASE+208);
    glVertex2f(bx+49, BASE+208);
    glEnd();
    // Floor 7
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+216);
    glVertex2f(bx+41, BASE+216);
    glVertex2f(bx+41, BASE+243);
    glVertex2f(bx+7,  BASE+243);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+216);
    glVertex2f(bx+83, BASE+216);
    glVertex2f(bx+83, BASE+243);
    glVertex2f(bx+49, BASE+243);
    glEnd();
    // Floor 8
    glBegin(GL_QUADS);
    glVertex2f(bx+7,  BASE+251);
    glVertex2f(bx+41, BASE+251);
    glVertex2f(bx+41, BASE+278);
    glVertex2f(bx+7,  BASE+278);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+49, BASE+251);
    glVertex2f(bx+83, BASE+251);
    glVertex2f(bx+83, BASE+278);
    glVertex2f(bx+49, BASE+278);
    glEnd();

    // --- Roof parapet ---
    glColor3f(0.22f, 0.24f, 0.30f);
    glBegin(GL_QUADS);
    glVertex2f(bx-2, BASE+280);
    glVertex2f(bx+92, BASE+280);
    glVertex2f(bx+92, BASE+288);
    glVertex2f(bx-2,  BASE+288);
    glEnd();


}


void drawBuilding2()
{
    int bx = 140;
    int BASE = 350;

    // Main brick body

    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+110,BASE);
    glVertex2f(bx+110,BASE+220);
    glVertex2f(bx,BASE+220);
    glEnd();


    glColor3f(.80f, 0.22f, 0.14f);
    glLineWidth(3);
    glBegin(GL_LINES);

    glVertex2f(140, 373);
    glVertex2f(250, 373);


    glVertex2f(140, 395);
    glVertex2f(250, 395);

    glVertex2f(140, 417);
    glVertex2f(250, 417);

    glVertex2f(140, 439);
    glVertex2f(250, 439);

    glVertex2f(140, 461);
    glVertex2f(250, 461);

    glVertex2f(140, 483);
    glVertex2f(250, 483);

    glVertex2f(140, 505);
    glVertex2f(250, 505);

    glVertex2f(140, 527);
    glVertex2f(250, 527);

    glVertex2f(140, 549);
    glVertex2f(250, 549);
    glEnd();



    if (!isNight)
        glColor3f(0.75f, 0.88f, 1.0f);
    else
        glColor3f(1.0f,  0.88f, 0.40f);

    glBegin(GL_QUADS);  // W1
    glVertex2f(bx+5,  BASE+26);
    glVertex2f(bx+26, BASE+26);
    glVertex2f(bx+26, BASE+42);
    glVertex2f(bx+5,  BASE+42);
    glEnd();
    glBegin(GL_QUADS);  // W2
    glVertex2f(bx+30, BASE+26);
    glVertex2f(bx+51, BASE+26);
    glVertex2f(bx+51, BASE+42);
    glVertex2f(bx+30, BASE+42);
    glEnd();
    glBegin(GL_QUADS);  // W3
    glVertex2f(bx+59, BASE+26);
    glVertex2f(bx+80, BASE+26);
    glVertex2f(bx+80, BASE+42);
    glVertex2f(bx+59, BASE+42);
    glEnd();
    glBegin(GL_QUADS);  // W4
    glVertex2f(bx+84, BASE+26);
    glVertex2f(bx+105,BASE+26);
    glVertex2f(bx+105,BASE+42);
    glVertex2f(bx+84, BASE+42);
    glEnd();
    // Row 2
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+48);
    glVertex2f(bx+26, BASE+48);
    glVertex2f(bx+26, BASE+64);
    glVertex2f(bx+5,  BASE+64);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+48);
    glVertex2f(bx+51, BASE+48);
    glVertex2f(bx+51, BASE+64);
    glVertex2f(bx+30, BASE+64);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+48);
    glVertex2f(bx+80, BASE+48);
    glVertex2f(bx+80, BASE+64);
    glVertex2f(bx+59, BASE+64);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+48);
    glVertex2f(bx+105,BASE+48);
    glVertex2f(bx+105,BASE+64);
    glVertex2f(bx+84, BASE+64);
    glEnd();
    // Row 3
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+70);
    glVertex2f(bx+26, BASE+70);
    glVertex2f(bx+26, BASE+86);
    glVertex2f(bx+5,  BASE+86);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+70);
    glVertex2f(bx+51, BASE+70);
    glVertex2f(bx+51, BASE+86);
    glVertex2f(bx+30, BASE+86);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+70);
    glVertex2f(bx+80, BASE+70);
    glVertex2f(bx+80, BASE+86);
    glVertex2f(bx+59, BASE+86);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+70);
    glVertex2f(bx+105,BASE+70);
    glVertex2f(bx+105,BASE+86);
    glVertex2f(bx+84, BASE+86);
    glEnd();
    // Row 4
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+92);
    glVertex2f(bx+26, BASE+92);
    glVertex2f(bx+26, BASE+108);
    glVertex2f(bx+5, BASE+108);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+92);
    glVertex2f(bx+51, BASE+92);
    glVertex2f(bx+51, BASE+108);
    glVertex2f(bx+30, BASE+108);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+92);
    glVertex2f(bx+80, BASE+92);
    glVertex2f(bx+80, BASE+108);
    glVertex2f(bx+59, BASE+108);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+92);
    glVertex2f(bx+105,BASE+92);
    glVertex2f(bx+105,BASE+108);
    glVertex2f(bx+84, BASE+108);
    glEnd();
    // Row 5
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+114);
    glVertex2f(bx+26, BASE+114);
    glVertex2f(bx+26, BASE+130);
    glVertex2f(bx+5,  BASE+130);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+114);
    glVertex2f(bx+51, BASE+114);
    glVertex2f(bx+51, BASE+130);
    glVertex2f(bx+30, BASE+130);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+114);
    glVertex2f(bx+80, BASE+114);
    glVertex2f(bx+80, BASE+130);
    glVertex2f(bx+59, BASE+130);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+114);
    glVertex2f(bx+105,BASE+114);
    glVertex2f(bx+105,BASE+130);
    glVertex2f(bx+84, BASE+130);
    glEnd();
    // Row 6
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+136);
    glVertex2f(bx+26, BASE+136);
    glVertex2f(bx+26, BASE+152);
    glVertex2f(bx+5,  BASE+152);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+136);
    glVertex2f(bx+51, BASE+136);
    glVertex2f(bx+51, BASE+152);
    glVertex2f(bx+30, BASE+152);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+136);
    glVertex2f(bx+80, BASE+136);
    glVertex2f(bx+80, BASE+152);
    glVertex2f(bx+59, BASE+152);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+136);
    glVertex2f(bx+105,BASE+136);
    glVertex2f(bx+105,BASE+152);
    glVertex2f(bx+84, BASE+152);
    glEnd();
    // Row 7
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+158);
    glVertex2f(bx+26, BASE+158);
    glVertex2f(bx+26, BASE+174);
    glVertex2f(bx+5,  BASE+174);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+158);
    glVertex2f(bx+51, BASE+158);
    glVertex2f(bx+51, BASE+174);
    glVertex2f(bx+30, BASE+174);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+158);
    glVertex2f(bx+80, BASE+158);
    glVertex2f(bx+80, BASE+174);
    glVertex2f(bx+59, BASE+174);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+158);
    glVertex2f(bx+105,BASE+158);
    glVertex2f(bx+105,BASE+174);
    glVertex2f(bx+84, BASE+174);
    glEnd();
    // Row 8
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+180);
    glVertex2f(bx+26, BASE+180);
    glVertex2f(bx+26, BASE+196);
    glVertex2f(bx+5,  BASE+196);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+30, BASE+180);
    glVertex2f(bx+51, BASE+180);
    glVertex2f(bx+51, BASE+196);
    glVertex2f(bx+30, BASE+196);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+59, BASE+180);
    glVertex2f(bx+80, BASE+180);
    glVertex2f(bx+80, BASE+196);
    glVertex2f(bx+59, BASE+196);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+84, BASE+180);
    glVertex2f(bx+105,BASE+180);
    glVertex2f(bx+105,BASE+196);
    glVertex2f(bx+84, BASE+196);
    glEnd();

    // Window cross dividers (just a few for realism)
    glColor3f(0.50f, 0.22f, 0.14f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glVertex2f(bx+15, BASE+26);
    glVertex2f(bx+15, BASE+42);
    glVertex2f(bx+5,  BASE+34);
    glVertex2f(bx+26, BASE+34);
    glVertex2f(bx+40, BASE+26);
    glVertex2f(bx+40, BASE+42);
    glVertex2f(bx+30, BASE+34);
    glVertex2f(bx+51, BASE+34);
    glEnd();


}

void drawBuilding3()
{
    int bx = 270;
    int BASE = 350;

    // Base section (widest)
    if (!isNight) glColor3f(0.72f, 0.70f, 0.68f);
    else glColor3f(0.28f, 0.27f, 0.30f);
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+130,BASE);
    glVertex2f(bx+130,BASE+120);
    glVertex2f(bx,BASE+120);
    glEnd();

    // Mid section (setback 15 each side)
    if (!isNight) glColor3f(0.68f, 0.66f, 0.64f);
    else glColor3f(0.26f, 0.25f, 0.28f);
    glBegin(GL_QUADS);
    glVertex2f(bx+15,  BASE+120);
    glVertex2f(bx+115, BASE+120);
    glVertex2f(bx+115, BASE+210);
    glVertex2f(bx+15,  BASE+210);
    glEnd();

    // Top section (setback again)
    if (!isNight) glColor3f(0.64f, 0.62f, 0.60f);
    else glColor3f(0.24f, 0.23f, 0.26f);
    glBegin(GL_QUADS);
    glVertex2f(bx+30,  BASE+210);
    glVertex2f(bx+100, BASE+210);
    glVertex2f(bx+100, BASE+280);
    glVertex2f(bx+30,  BASE+280);
    glEnd();

    // Setback ledges
    if (!isNight) glColor3f(0.50f, 0.48f, 0.46f);
    else          glColor3f(0.20f, 0.19f, 0.22f);
    glBegin(GL_QUADS);  // ledge at 120
    glVertex2f(bx-2,   BASE+118);
    glVertex2f(bx+132, BASE+118);
    glVertex2f(bx+132, BASE+122);
    glVertex2f(bx-2,   BASE+122);
    glEnd();
    glBegin(GL_QUADS);  // ledge at 210
    glVertex2f(bx+13,  BASE+208);
    glVertex2f(bx+117, BASE+208);
    glVertex2f(bx+117, BASE+212);
    glVertex2f(bx+13,  BASE+212);
    glEnd();


    if (!isNight) glColor3f(0.60f, 0.80f, 0.95f);
    else          glColor3f(1.0f,  0.90f, 0.40f);

    // Col A  (bx+8 .. bx+38)
    glBegin(GL_QUADS);
    glVertex2f(bx+8,  BASE+6);
    glVertex2f(bx+38, BASE+6);
    glVertex2f(bx+38, BASE+28);
    glVertex2f(bx+8,  BASE+28);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8,  BASE+30);
    glVertex2f(bx+38, BASE+30);
    glVertex2f(bx+38, BASE+52);
    glVertex2f(bx+8,  BASE+52);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8,  BASE+54);
    glVertex2f(bx+38, BASE+54);
    glVertex2f(bx+38, BASE+76);
    glVertex2f(bx+8,  BASE+76);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8,  BASE+78);
    glVertex2f(bx+38, BASE+78);
    glVertex2f(bx+38, BASE+100);
    glVertex2f(bx+8, BASE+100);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8,  BASE+102);
    glVertex2f(bx+38, BASE+102);
    glVertex2f(bx+38, BASE+116);
    glVertex2f(bx+8,  BASE+116);
    glEnd();
    // Col B  (bx+50 .. bx+80)
    glBegin(GL_QUADS);
    glVertex2f(bx+50, BASE+6);
    glVertex2f(bx+80, BASE+6);
    glVertex2f(bx+80, BASE+28);
    glVertex2f(bx+50, BASE+28);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+50, BASE+30);
    glVertex2f(bx+80, BASE+30);
    glVertex2f(bx+80, BASE+52);
    glVertex2f(bx+50, BASE+52);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+50, BASE+54);
    glVertex2f(bx+80, BASE+54);
    glVertex2f(bx+80, BASE+76);
    glVertex2f(bx+50, BASE+76);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+50, BASE+78);
    glVertex2f(bx+80, BASE+78);
    glVertex2f(bx+80, BASE+100);
    glVertex2f(bx+50, BASE+100);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+50, BASE+102);
    glVertex2f(bx+80, BASE+102);
    glVertex2f(bx+80, BASE+116);
    glVertex2f(bx+50, BASE+116);
    glEnd();
    // Col C  (bx+92 .. bx+122)
    glBegin(GL_QUADS);
    glVertex2f(bx+92, BASE+6);
    glVertex2f(bx+122, BASE+6);
    glVertex2f(bx+122, BASE+28);
    glVertex2f(bx+92,  BASE+28);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+92, BASE+30);
    glVertex2f(bx+122, BASE+30);
    glVertex2f(bx+122, BASE+52);
    glVertex2f(bx+92,  BASE+52);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+92, BASE+54);
    glVertex2f(bx+122, BASE+54);
    glVertex2f(bx+122, BASE+76);
    glVertex2f(bx+92,  BASE+76);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+92, BASE+78);
    glVertex2f(bx+122, BASE+78);
    glVertex2f(bx+122, BASE+100);
    glVertex2f(bx+92, BASE+100);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+92, BASE+102);
    glVertex2f(bx+122, BASE+102);
    glVertex2f(bx+122, BASE+116);
    glVertex2f(bx+92,  BASE+116);
    glEnd();

    // Mid section windows (2 cols × 4 rows)
    // Col A mid
    glBegin(GL_QUADS);
    glVertex2f(bx+20, BASE+126);
    glVertex2f(bx+55, BASE+126);
    glVertex2f(bx+55, BASE+148);
    glVertex2f(bx+20, BASE+148);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+20, BASE+150);
    glVertex2f(bx+55, BASE+150);
    glVertex2f(bx+55, BASE+172);
    glVertex2f(bx+20, BASE+172);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+20, BASE+174);
    glVertex2f(bx+55, BASE+174);
    glVertex2f(bx+55, BASE+196);
    glVertex2f(bx+20, BASE+196);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+20, BASE+198);
    glVertex2f(bx+55, BASE+198);
    glVertex2f(bx+55, BASE+208);
    glVertex2f(bx+20, BASE+208);
    glEnd();

    // Col B mid
    glBegin(GL_QUADS);
    glVertex2f(bx+75, BASE+126);
    glVertex2f(bx+110, BASE+126);
    glVertex2f(bx+110, BASE+148);
    glVertex2f(bx+75, BASE+148);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+75, BASE+150);
    glVertex2f(bx+110, BASE+150);
    glVertex2f(bx+110, BASE+172);
    glVertex2f(bx+75, BASE+172);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+75, BASE+174);
    glVertex2f(bx+110, BASE+174);
    glVertex2f(bx+110, BASE+196);
    glVertex2f(bx+75, BASE+196);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+75, BASE+198);
    glVertex2f(bx+110, BASE+198);
    glVertex2f(bx+110, BASE+208);
    glVertex2f(bx+75, BASE+208);
    glEnd();

    // Top section windows (1 col × 3 rows)
    glBegin(GL_QUADS);
    glVertex2f(bx+35, BASE+216);
    glVertex2f(bx+95, BASE+216);
    glVertex2f(bx+95, BASE+238);
    glVertex2f(bx+35, BASE+238);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+35, BASE+240);
    glVertex2f(bx+95, BASE+240);
    glVertex2f(bx+95, BASE+262);
    glVertex2f(bx+35, BASE+262);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(bx+35, BASE+264);
    glVertex2f(bx+95, BASE+264);
    glVertex2f(bx+95, BASE+278);
    glVertex2f(bx+35, BASE+278);
    glEnd();

    // Peaked crown
    if (!isNight) glColor3f(0.55f, 0.53f, 0.52f);
    else          glColor3f(0.22f, 0.21f, 0.24f);
    glBegin(GL_TRIANGLES);
    glVertex2f(bx+30, BASE+280);
    glVertex2f(bx+100, BASE+280);
    glVertex2f(bx+65, BASE+308);
    glEnd();

}


void drawBuilding4()
{
    int bx = 420;
    int BASE = 350;

    // Main body
    if (!isNight) glColor3f(0.88f, 0.84f, 0.72f);
    else glColor3f(0.35f, 0.33f, 0.28f);
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+95,BASE);
    glVertex2f(bx+95,BASE+250);
    glVertex2f(bx,BASE+250);
    glEnd();

    // Windows between fins (4 bays × 9 rows)
    if (!isNight) glColor3f(0.30f, 0.55f, 0.80f);
    else          glColor3f(1.0f,  0.88f, 0.35f);


    glBegin(GL_QUADS);
    glVertex2f(bx+5,BASE+5);
    glVertex2f(bx+90,BASE+5);
    glVertex2f(bx+90,BASE+245);
    glVertex2f(bx+5,BASE+245);
    glEnd();

    if (!isNight) glColor3f(0.88f, 0.84f, 0.72f);
    else glColor3f(0.35f, 0.33f, 0.28f);
    glLineWidth(2);
    glBegin(GL_LINES);
    glVertex2f(bx+3, BASE+30);
    glVertex2f(bx+92, BASE+30);

    glVertex2f(bx+3, BASE+60);
    glVertex2f(bx+92, BASE+60);

    glVertex2f(bx+3, BASE+90);
    glVertex2f(bx+92, BASE+90);

    glVertex2f(bx+3, BASE+120);
    glVertex2f(bx+92, BASE+120);

    glVertex2f(bx+3, BASE+150);
    glVertex2f(bx+92, BASE+150);

    glVertex2f(bx+3, BASE+180);
    glVertex2f(bx+92, BASE+180);

    glVertex2f(bx+3, BASE+210);
    glVertex2f(bx+92, BASE+210);

    glVertex2f(bx+3, BASE+240);
    glVertex2f(bx+92, BASE+240);

    glEnd();

    // Vertical fin strips (decorative pilasters)
    if (!isNight) glColor3f(0.70f, 0.66f, 0.52f);
    else          glColor3f(0.28f, 0.26f, 0.20f);
    glLineWidth(4);
    glBegin(GL_LINES);
    glVertex2f(bx+3, BASE);
    glVertex2f(bx+3, BASE+250);

    glVertex2f(bx+33, BASE);
    glVertex2f(bx+33, BASE+250);

    glVertex2f(bx+66, BASE);
    glVertex2f(bx+66, BASE+250);

    glVertex2f(bx+92, BASE);
    glVertex2f(bx+92, BASE+250);

    glEnd();


    // Art-deco crown: stepped pyramid top
    if (!isNight) glColor3f(0.80f, 0.76f, 0.60f);
    else          glColor3f(0.32f, 0.30f, 0.24f);
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+250);
    glVertex2f(bx+90, BASE+250);
    glVertex2f(bx+90, BASE+258);
    glVertex2f(bx+5,  BASE+258);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+15, BASE+258);
    glVertex2f(bx+80, BASE+258);
    glVertex2f(bx+80, BASE+266);
    glVertex2f(bx+15, BASE+266);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+25, BASE+266);
    glVertex2f(bx+70, BASE+266);
    glVertex2f(bx+70, BASE+274);
    glVertex2f(bx+25, BASE+274);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+35, BASE+274);
    glVertex2f(bx+60, BASE+274);
    glVertex2f(bx+60, BASE+282);
    glVertex2f(bx+35, BASE+282);
    glEnd();
}


void drawBuilding5()
{
    int  bx = 535;
    int BASE = 350;

    // Main mass
    if (!isNight) glColor3f(0.58f, 0.56f, 0.54f);
    else          glColor3f(0.22f, 0.21f, 0.20f);
    glBegin(GL_QUADS);
    glVertex2f(bx,     BASE);
    glVertex2f(bx+120, BASE);
    glVertex2f(bx+120, BASE+195);
    glVertex2f(bx,     BASE+195);
    glEnd();


    if (!isNight) glColor3f(0.25f, 0.28f, 0.35f);
    else          glColor3f(0.80f, 0.75f, 0.30f);
    glBegin(GL_QUADS);
    glVertex2f(bx+8, BASE+6);
    glVertex2f(bx+112,BASE+6);
    glVertex2f(bx+112,BASE+190);
    glVertex2f(bx+8, BASE+190);
    glEnd();


    // Horizontal banding (heavier concrete bands)
    if (!isNight) glColor3f(0.44f, 0.42f, 0.40f);
    else          glColor3f(0.16f, 0.15f, 0.14f);
    glBegin(GL_QUADS);
    glVertex2f(bx+8, BASE+38);
    glVertex2f(bx+112, BASE+38);
    glVertex2f(bx+112, BASE+44);
    glVertex2f(bx+8, BASE+44);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8, BASE+76);
    glVertex2f(bx+112, BASE+76);
    glVertex2f(bx+112, BASE+82);
    glVertex2f(bx+8, BASE+82);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8, BASE+114);
    glVertex2f(bx+112, BASE+114);
    glVertex2f(bx+112, BASE+120);
    glVertex2f(bx+8, BASE+120);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+8, BASE+152);
    glVertex2f(bx+112, BASE+152);
    glVertex2f(bx+112, BASE+158);
    glVertex2f(bx+8, BASE+158);
    glEnd();



    // Rooftop mechanical penthouse
    if (!isNight) glColor3f(0.50f, 0.48f, 0.46f);
    else          glColor3f(0.18f, 0.17f, 0.16f);
    glBegin(GL_QUADS);
    glVertex2f(bx+20, BASE+195);
    glVertex2f(bx+100, BASE+195);
    glVertex2f(bx+100, BASE+218);
    glVertex2f(bx+20,  BASE+218);
    glEnd();
    // penthouse windows
    if (!isNight) glColor3f(0.20f, 0.22f, 0.28f);
    else          glColor3f(0.70f, 0.65f, 0.25f);
    glBegin(GL_QUADS);
    glVertex2f(bx+25,BASE+198);
    glVertex2f(bx+40,BASE+198);
    glVertex2f(bx+40,BASE+212);
    glVertex2f(bx+25,BASE+212);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+80,BASE+198);
    glVertex2f(bx+95,BASE+198);
    glVertex2f(bx+95,BASE+212);
    glVertex2f(bx+80,BASE+212);
    glEnd();


    // water tower legs
    glColor3f(0.35f, 0.35f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(bx+53,BASE);
    glVertex2f(bx+67,BASE);
    glVertex2f(bx+67,BASE+218);
    glVertex2f(bx+53,BASE+218);
    glEnd();

}


void drawBuilding6()
{
    int bx = 675;
    int BASE = 350;

    // Main body
    if (!isNight) glColor3f(0.82f, 0.84f, 0.88f);
    else glColor3f(0.30f, 0.31f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+105,BASE);
    glVertex2f(bx+105,BASE+260);
    glVertex2f(bx,BASE+260);
    glEnd();

    // Glass panels (reflective blue-grey)
    if (!isNight) glColor3f(0.55f, 0.72f, 0.88f);
    else glColor3f(1.0f,  0.90f, 0.42f);
    glBegin(GL_QUADS);
    glVertex2f(bx+2,BASE+1);
    glVertex2f(bx+103,BASE+1);
    glVertex2f(bx+103,BASE+258);
    glVertex2f(bx+2,BASE+258);
    glEnd();

    // Facade grid lines (light grey)
    if (!isNight) glColor3f(0.68f, 0.70f, 0.74f);
    else glColor3f(0.22f, 0.23f, 0.27f);
    // Vertical dividers
    glBegin(GL_QUADS);
    glVertex2f(bx+26,BASE);
    glVertex2f(bx+28,BASE);
    glVertex2f(bx+28,BASE+260);
    glVertex2f(bx+26,BASE+260);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+52,BASE);
    glVertex2f(bx+54,BASE);
    glVertex2f(bx+54,BASE+260);
    glVertex2f(bx+52,BASE+260);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+78,BASE);
    glVertex2f(bx+80,BASE);
    glVertex2f(bx+80,BASE+260);
    glVertex2f(bx+78,BASE+260);
    glEnd();
    // Horizontal spandrels every 30
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+28);
    glVertex2f(bx+105,BASE+28);
    glVertex2f(bx+105,BASE+30);
    glVertex2f(bx,BASE+30);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+58);
    glVertex2f(bx+105,BASE+58);
    glVertex2f(bx+105,BASE+60);
    glVertex2f(bx,BASE+60);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+88);
    glVertex2f(bx+105,BASE+88);
    glVertex2f(bx+105,BASE+90);
    glVertex2f(bx,BASE+90);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+118);
    glVertex2f(bx+105,BASE+118);
    glVertex2f(bx+105,BASE+120);
    glVertex2f(bx,BASE+120);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+148);
    glVertex2f(bx+105,BASE+148);
    glVertex2f(bx+105,BASE+150);
    glVertex2f(bx,BASE+150);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+178);
    glVertex2f(bx+105,BASE+178);
    glVertex2f(bx+105,BASE+180);
    glVertex2f(bx,BASE+180);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+208);
    glVertex2f(bx+105,BASE+208);
    glVertex2f(bx+105,BASE+210);
    glVertex2f(bx,BASE+210);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+238);
    glVertex2f(bx+105,BASE+238);
    glVertex2f(bx+105,BASE+240);
    glVertex2f(bx,BASE+240);
    glEnd();



    // Flat roof with green rooftop garden strip
    if (!isNight) glColor3f(0.25f, 0.62f, 0.30f);
    else          glColor3f(0.10f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+260);
    glVertex2f(bx+100, BASE+260);
    glVertex2f(bx+100, BASE+268);
    glVertex2f(bx+5,  BASE+268);
    glEnd();

    // Parapet
    if (!isNight) glColor3f(0.68f, 0.70f, 0.74f);
    else          glColor3f(0.22f, 0.23f, 0.27f);
    glBegin(GL_QUADS);
    glVertex2f(bx,   BASE+260);
    glVertex2f(bx+105,BASE+260);
    glVertex2f(bx+105,BASE+264);
    glVertex2f(bx,   BASE+264);
    glEnd();
    // Rooftop AC units
    if (!isNight) glColor3f(0.55f, 0.55f, 0.58f);
    else          glColor3f(0.20f, 0.20f, 0.22f);
    glBegin(GL_QUADS);
    glVertex2f(bx+10,BASE+264);
    glVertex2f(bx+28,BASE+264);
    glVertex2f(bx+28,BASE+272);
    glVertex2f(bx+10,BASE+272);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+80,BASE+264);
    glVertex2f(bx+98,BASE+264);
    glVertex2f(bx+98,BASE+272);
    glVertex2f(bx+80,BASE+272);
    glEnd();
}

void drawBuilding7()
{
    int bx = 795;
    int BASE = 350;

    // Main body
    if (!isNight) glColor3f(0.82f, 0.84f, 0.88f);
    else glColor3f(0.30f, 0.31f, 0.35f);
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE);
    glVertex2f(bx+105,BASE);
    glVertex2f(bx+105,BASE+260);
    glVertex2f(bx,BASE+260);
    glEnd();

    // Glass panels (reflective blue-grey)
    if (!isNight) glColor3f(0.55f, 0.72f, 0.88f);
    else glColor3f(1.0f,  0.90f, 0.42f);
    glBegin(GL_QUADS);
    glVertex2f(bx+20,BASE);
    glVertex2f(bx+105,BASE);
    glVertex2f(bx+105,BASE+238);
    glVertex2f(bx+20,BASE+238);
    glEnd();

    // Facade grid lines (light grey)
    if (!isNight) glColor3f(0.68f, 0.70f, 0.74f);
    else glColor3f(0.22f, 0.23f, 0.27f);
    // Vertical dividers
    glBegin(GL_QUADS);
    glVertex2f(bx+26,BASE);
    glVertex2f(bx+28,BASE);
    glVertex2f(bx+28,BASE+260);
    glVertex2f(bx+26,BASE+260);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+52,BASE);
    glVertex2f(bx+54,BASE);
    glVertex2f(bx+54,BASE+260);
    glVertex2f(bx+52,BASE+260);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+78,BASE);
    glVertex2f(bx+80,BASE);
    glVertex2f(bx+80,BASE+260);
    glVertex2f(bx+78,BASE+260);
    glEnd();
    // Horizontal spandrels every 30
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+28);
    glVertex2f(bx+105,BASE+28);
    glVertex2f(bx+105,BASE+30);
    glVertex2f(bx,BASE+30);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+58);
    glVertex2f(bx+105,BASE+58);
    glVertex2f(bx+105,BASE+60);
    glVertex2f(bx,BASE+60);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+88);
    glVertex2f(bx+105,BASE+88);
    glVertex2f(bx+105,BASE+90);
    glVertex2f(bx,BASE+90);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+118);
    glVertex2f(bx+105,BASE+118);
    glVertex2f(bx+105,BASE+120);
    glVertex2f(bx,BASE+120);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+148);
    glVertex2f(bx+105,BASE+148);
    glVertex2f(bx+105,BASE+150);
    glVertex2f(bx,BASE+150);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+178);
    glVertex2f(bx+105,BASE+178);
    glVertex2f(bx+105,BASE+180);
    glVertex2f(bx,BASE+180);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+208);
    glVertex2f(bx+105,BASE+208);
    glVertex2f(bx+105,BASE+210);
    glVertex2f(bx,BASE+210);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx,BASE+238);
    glVertex2f(bx+105,BASE+238);
    glVertex2f(bx+105,BASE+240);
    glVertex2f(bx,BASE+240);
    glEnd();



    // Flat roof with green rooftop garden strip
    if (!isNight) glColor3f(0.25f, 0.62f, 0.30f);
    else          glColor3f(0.10f, 0.28f, 0.12f);
    glBegin(GL_QUADS);
    glVertex2f(bx+5,  BASE+260);
    glVertex2f(bx+100, BASE+260);
    glVertex2f(bx+100, BASE+268);
    glVertex2f(bx+5,  BASE+268);
    glEnd();

    // Parapet
    if (!isNight) glColor3f(0.68f, 0.70f, 0.74f);
    else          glColor3f(0.22f, 0.23f, 0.27f);
    glBegin(GL_QUADS);
    glVertex2f(bx,   BASE+260);
    glVertex2f(bx+105,BASE+260);
    glVertex2f(bx+105,BASE+264);
    glVertex2f(bx,   BASE+264);
    glEnd();
    // Rooftop AC units
    if (!isNight) glColor3f(0.55f, 0.55f, 0.58f);
    else          glColor3f(0.20f, 0.20f, 0.22f);
    glBegin(GL_QUADS);
    glVertex2f(bx+10,BASE+264);
    glVertex2f(bx+28,BASE+264);
    glVertex2f(bx+28,BASE+272);
    glVertex2f(bx+10,BASE+272);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(bx+80,BASE+264);
    glVertex2f(bx+98,BASE+264);
    glVertex2f(bx+98,BASE+272);
    glVertex2f(bx+80,BASE+272);
    glEnd();
}

//Replace the original two functions with these

void drawBuilding_city()
{
    drawBuilding1();
    drawBuilding2();
    drawBuilding3();
    drawBuilding4();
    drawBuilding5();
    drawBuilding6();
    drawBuilding7();
}

void bigRealisticTree()
{

    // Thick trunk
    if (!isNight)
        glColor3f(0.55f, 0.27f, 0.07f);
    else
        glColor3f(0.35f, 0.17f, 0.04f);

    glBegin(GL_POLYGON);
    glVertex2f(968, 325);
    glVertex2f(990, 325);
    glVertex2f(962, 451);
    glVertex2f(940, 451);
    glEnd();

    // Stick-like branches
    if (!isNight)
        glColor3f(0.5f, 0.25f, 0.1f);
    else
        glColor3f(0.3f, 0.15f, 0.05f);

    glLineWidth(5);

    glBegin(GL_LINES);
    glVertex2f(950, 430);
    glVertex2f(871, 486);

    glVertex2f(950, 416);
    glVertex2f(864, 461);

    glVertex2f(966, 426);
    glVertex2f(1017, 458);

    glVertex2f(970, 408);
    glVertex2f(1031, 458);
    glEnd();

    glLineWidth(1);

    // Leaves
    if (!isNight)
    {

        glColor3f(0.2f, 0.6f, 0.2f);
        drawCircle(955, 472, 28);
        drawCircle(933, 468, 27);
        drawCircle(976, 470, 27);
        drawCircle(941, 482, 25);
        drawCircle(967, 479, 26);

        glColor3f(0.1f, 0.5f, 0.1f);
        drawCircle(906, 461, 24);
        drawCircle(999, 461, 25);
        drawCircle(944, 493, 24);
        drawCircle(972, 489, 24);
        drawCircle(958, 486, 27);

        glColor3f(0.3f, 0.7f, 0.2f);
        drawCircle(881, 472, 23);
        drawCircle(1023, 470, 24);
        drawCircle(927, 486, 24);
        drawCircle(983, 482, 25);
        drawCircle(955, 496, 25);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(864, 479, 22);
        drawCircle(1041, 477, 22);
        drawCircle(913, 493, 24);
        drawCircle(997, 489, 24);
        drawCircle(948, 503, 24);
        drawCircle(969, 500, 24);

        glColor3f(0.4f, 0.8f, 0.3f);
        drawCircle(944, 477, 20);
        drawCircle(965, 475, 20);
        drawCircle(955, 484, 21);

        glColor3f(0.25f, 0.65f, 0.25f);
        drawCircle(882, 500, 21);
        drawCircle(868, 510, 20);
        drawCircle(903, 517, 22);
        drawCircle(889, 524, 20);

        drawCircle(1008, 493, 21);
        drawCircle(1022, 503, 20);
        drawCircle(987, 510, 22);
        drawCircle(1001, 517, 20);

        glColor3f(0.15f, 0.55f, 0.15f);
        drawCircle(955, 505, 22);
        drawCircle(941, 502, 21);
        drawCircle(969, 502, 21);

        glColor3f(0.2f, 0.7f, 0.2f);
        drawCircle(955, 533, 22);
        drawCircle(941, 530, 21);
        drawCircle(969, 530, 21);

    }
    else
    {

        glColor3f(0.1f, 0.3f, 0.1f);
        drawCircle(955, 472, 28);
        drawCircle(933, 468, 27);
        drawCircle(976, 470, 27);
        drawCircle(941, 482, 25);
        drawCircle(967, 479, 26);

        glColor3f(0.05f, 0.25f, 0.05f);
        drawCircle(906, 461, 24);
        drawCircle(999, 461, 25);
        drawCircle(944, 493, 24);
        drawCircle(972, 489, 24);
        drawCircle(958, 486, 27);

        glColor3f(0.15f, 0.35f, 0.1f);
        drawCircle(881, 472, 23);
        drawCircle(1023, 470, 24);
        drawCircle(927, 486, 24);
        drawCircle(983, 482, 25);
        drawCircle(955, 496, 25);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(864, 479, 22);
        drawCircle(1041, 477, 22);
        drawCircle(913, 493, 24);
        drawCircle(997, 489, 24);
        drawCircle(948, 503, 24);
        drawCircle(969, 500, 24);

        glColor3f(0.2f, 0.4f, 0.15f);
        drawCircle(944, 477, 20);
        drawCircle(965, 475, 20);
        drawCircle(955, 484, 21);

        glColor3f(0.12f, 0.32f, 0.12f);
        drawCircle(882, 500, 21);
        drawCircle(868, 510, 20);
        drawCircle(903, 517, 22);
        drawCircle(889, 524, 20);

        drawCircle(1008, 493, 21);
        drawCircle(1022, 503, 20);
        drawCircle(987, 510, 22);
        drawCircle(1001, 517, 20);

        glColor3f(0.08f, 0.28f, 0.08f);
        drawCircle(955, 505, 22);
        drawCircle(941, 502, 21);
        drawCircle(969, 502, 21);

        glColor3f(0.1f, 0.35f, 0.1f);
        drawCircle(955, 533, 22);
        drawCircle(941, 530, 21);
        drawCircle(969, 530, 21);
    }
}

void drawStreetlights_city()
{
    for (float x = 50; x < 1000; x += 130)
    {
        glColor3f(0.4f, 0.4f, 0.45f);
        glBegin(GL_QUADS);
        glVertex2f(x-3, 200);
        glVertex2f(x+3, 200);
        glVertex2f(x+3, 200+18);
        glVertex2f(x-3, 200+18);
        glEnd();
        if (isNight) glColor3f(1.0f, 0.9f, 0.5f);
        else glColor3f(0.9f, 0.9f, 0.8f);
        drawCircle(x, 200+20, 7);

        glColor3f(0.4f, 0.4f, 0.45f);
        glBegin(GL_QUADS);
        glVertex2f(x-3, 300);
        glVertex2f(x+3, 300);
        glVertex2f(x+3, 300+18);
        glVertex2f(x-3, 300+18);
        glEnd();
        if (isNight) glColor3f(1.0f, 0.9f, 0.5f);
        else glColor3f(0.9f, 0.9f, 0.8f);
        drawCircle(x, 300+20, 7);
    }
}

void drawfild_city()
{
    if (isNight)glColor3f(0.1f, 0.3f, 0.1f);
    else  glColor3f(0.2f, 0.6f, 0.2f);

    glBegin(GL_QUADS);
    glVertex2f(0,300);
    glVertex2f(0,350);
    glVertex2f(1000, 350);
    glVertex2f(1000,300);
    glEnd();

    glColor3f(0.72f, 0.70f, 0.68f);
    glBegin(GL_QUADS);
    glVertex2f(0,196);
    glVertex2f(0,202);
    glVertex2f(1000, 202);
    glVertex2f(1000,196);
    glEnd();
    glColor3f(0.72f, 0.70f, 0.68f);
    glBegin(GL_QUADS);
    glVertex2f(0,298);
    glVertex2f(0,304);
    glVertex2f(1000, 304);
    glVertex2f(1000,298);
    glEnd();


}
void boat1_city()
{
    glPushMatrix();
    glTranslatef(boatX1, 0, 0);
    if (!isNight) glColor3f(0.6f, 0.4f, 0.1f);
    else glColor3f(0.3f, 0.2f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(200, 40);
    glVertex2f(240, 40);
    glVertex2f(245, 52);
    glVertex2f(195, 52);
    glEnd();
    if (!isNight) glColor3f(1.0f, 1.0f, 1.0f);
    else glColor3f(1.0f,  0.90f, 0.40f);
    glBegin(GL_TRIANGLES);
    glVertex2f(220, 52);
    glVertex2f(220, 80);
    glVertex2f(245, 52);
    glEnd();
    if (!isNight) glColor3f(0.5f, 0.3f, 0.1f);
    else glColor3f(0.2f, 0.15f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(218, 52);
    glVertex2f(222, 52);
    glVertex2f(222, 85);
    glVertex2f(218, 85);
    glEnd();
    glPopMatrix();
}

void boat2_city()
{
    glPushMatrix();
    glTranslatef(boatX2, 0, 0);
    if (!isNight) glColor3f(0.6f, 0.4f, 0.1f);
    else glColor3f(0.3f, 0.2f, 0.05f);
    glBegin(GL_POLYGON);
    glVertex2f(200, 120);
    glVertex2f(240, 120);
    glVertex2f(245, 132);
    glVertex2f(195, 132);
    glEnd();
    if (!isNight) glColor3f(1.0f, 1.0f, 1.0f);
    else      glColor3f(1.0f,  0.90f, 0.40f);
    glBegin(GL_TRIANGLES);
    glVertex2f(220, 132);
    glVertex2f(220, 160);
    glVertex2f(195, 132);
    glEnd();
    if (!isNight) glColor3f(0.5f, 0.3f, 0.1f);
    else glColor3f(0.2f, 0.15f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(218, 132);
    glVertex2f(222, 132);
    glVertex2f(222, 165);
    glVertex2f(218, 165);
    glEnd();
    glPopMatrix();
}
// ======================= CAR 1 =======================
void car1_city()
{
    glPushMatrix();
    glTranslatef(carX1, 0, 0);

    int x = 100;
    int y = 220;

    // 🎨 Body - Dark Navy Blue
    glColor3f(0.05f, 0.10f, 0.25f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 50, y + 5);
    glVertex2f(x + 50, y + 5);
    glVertex2f(x + 55, y + 20);
    glVertex2f(x - 55, y + 20);
    glEnd();

    // Roof - darker navy shade
    glColor3f(0.03f, 0.08f, 0.20f);
    glBegin(GL_POLYGON);
    glVertex2f(x - 30, y + 20);
    glVertex2f(x + 28, y + 20);
    glVertex2f(x + 18, y + 38);
    glVertex2f(x - 20, y + 38);
    glEnd();

    // Windows
    if (!isNight) glColor3f(0.2f, 0.3f, 0.4f);
    else glColor3f(1.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    glVertex2f(x + 3, y + 22);
    glVertex2f(x + 24, y + 22);
    glVertex2f(x + 16, y + 36);
    glVertex2f(x + 3, y + 36);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x - 26, y + 22);
    glVertex2f(x - 3, y + 22);
    glVertex2f(x - 3, y + 36);
    glVertex2f(x - 16, y + 36);
    glEnd();

    // Wheels
    glColor3f(0.1f, 0.1f, 0.1f);
    drawCircle(x - 32, y + 5, 10);
    drawCircle(x + 32, y + 5, 10);

    // Rims
    glColor3f(0.7f, 0.7f, 0.7f);
    drawCircle(x - 32, y + 5, 5);
    drawCircle(x + 32, y + 5, 5);

    // Headlight
    if (!isNight) glColor3f(1.0f, 1.0f, 0.8f);
    else glColor3f(1.0f, 1.0f, 0.0f);

    drawCircle(x + 52, y + 15, 3);

    glPopMatrix();
}


//  CAR 2
void car2_city()
{

    glPushMatrix();
    glTranslatef(carX2, 0, 0);

    int x = 0;
    int y = 260;

    //  Body - Dark Navy Blue
    glColor3f(0.05f, 0.10f, 0.25f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 50, y + 5);
    glVertex2f(x - 50, y + 5);
    glVertex2f(x - 55, y + 20);
    glVertex2f(x + 55, y + 20);
    glEnd();

    // Roof
    glColor3f(0.03f, 0.08f, 0.20f);
    glBegin(GL_POLYGON);
    glVertex2f(x + 30, y + 20);
    glVertex2f(x - 28, y + 20);
    glVertex2f(x - 18, y + 38);
    glVertex2f(x + 20, y + 38);
    glEnd();

    // Windows
    if (!isNight) glColor3f(0.2f, 0.3f, 0.4f);
    else glColor3f(1.0f, 1.0f, 0.0f);

    glBegin(GL_QUADS);
    glVertex2f(x - 3, y + 22);
    glVertex2f(x - 24, y + 22);
    glVertex2f(x - 16, y + 36);
    glVertex2f(x - 3, y + 36);
    glEnd();

    glBegin(GL_QUADS);
    glVertex2f(x + 26, y + 22);
    glVertex2f(x + 3, y + 22);
    glVertex2f(x + 3, y + 36);
    glVertex2f(x + 16, y + 36);
    glEnd();

    // Wheels
    glColor3f(0.1f, 0.1f, 0.1f);
    drawCircle(x - 32, y + 5, 10);
    drawCircle(x + 32, y + 5, 10);

    // Rims
    glColor3f(0.7f, 0.7f, 0.7f);
    drawCircle(x - 32, y + 5, 5);
    drawCircle(x + 32, y + 5, 5);

    // Headlight
    if (!isNight) glColor3f(1.0f, 1.0f, 0.8f);
    else glColor3f(1.0f, 1.0f, 0.0f);

    drawCircle(x - 52, y + 15, 3);

    glPopMatrix();
}


void drawVillageScene()
{
    sky_village();
    sun();
    drawStars();
    ground_village();
    mountain_village();
    lastHill_village();
    river_village();
    boat1_village();
    boat2_village();
    bigRealisticTree_village();
    bigRealisticTree2_village();
    bigRealisticTree3_village();
    ground2_village();
    house_village();
    cloud1();
    cloud2();

}

void drawCityScene()
{
    drawSky_city();
    drawStars();
    sun();
    cloud1();
    cloud2();
    drawSea_city();
    boat1_city();
    boat2_city();
    drawRoad_city();
    drawfild_city();
    drawBuilding_city();
    bigRealisticTree();
    car1_city();
    car2_city();
    drawStreetlights_city();
}

//ANIMATION UPDATE
void updateVillage()
{
    cloudMoveX += 1.5f;
    if (cloudMoveX > 1000) cloudMoveX = -280;
    cloudMoveY += 1.0f;
    if (cloudMoveY > 1000) cloudMoveY = -450;
    if (!isNight)
    {
        boatX1 += 3.5f * boatSpeed;
        if (boatX1 > 1050) boatX1 = -250;
        boatX2 -= 3.5f * boatSpeed;
        if (boatX2 < -250) boatX2 = 1050;
    }
}

void updateCity()
{
    carX1+= carSpeed_city;
    carX2 -= carSpeed_city;
    if (carX1 > 1130)
        carX1 = -80;

    // Car 2 reset (going left)
    if (carX2 < -120)
    {
        carX2 = 1180;
    }
    cloudOffset_city += 1.2f;

    if (cloudOffset_city > 1000) cloudOffset_city = -200;

}

void timerCallback(int value)
{
    updateVillage();
    updateCity();
    glutPostRedisplay();
    glutTimerFunc(30, timerCallback, 0);
}

//  DISPATCH DISPLAY
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    if (currentScene == VILLAGE)
        drawVillageScene();
    else
        drawCityScene();
    glutSwapBuffers();
}

//  KEYBOARD HANDLER
void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'c':
    case 'C':
        currentScene = CITY;
        cout << "Switched to City View" << endl;
        break;
    case 'v':
    case 'V':
        currentScene = VILLAGE;
        cout << "Switched to Village View" << endl;
        break;
    case 'n':
    case 'N':
        isNight = !isNight;
        cout << (isNight ? "Night mode ON" : "Day mode ON") << endl;
        break;
    case 'f':
    case 'F':

        boatSpeed += 0.5f;
        if (boatSpeed > 8.0f) boatSpeed = 3.0f;
        cout << "Boat speed: " << boatSpeed << endl;
        break;
    case 'x':
    case 'X':
        carSpeed_city += 1.5f;
        if (carSpeed_city > 25.0f) carSpeed_city = 25.0f;
        cout << "Car speed: " << carSpeed_city << endl;
        break;

    case 's':
    case 'S':

        boatSpeed -= 0.5f;
        if (boatSpeed < 0.2f) boatSpeed = 0.2f;
        cout << "Boat speed: " << boatSpeed << endl;
        break;

    case 'y':
    case 'Y':
        carSpeed_city -= 0.5f;
        if (carSpeed_city < 0.5f) carSpeed_city = 1.0f;
        cout << "Car speed: " << carSpeed_city << endl;
        break;

    case 27: // ESC
        exit(0);
        break;
    }

    glutPostRedisplay();
}
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        isNight = !isNight;

        cout << (isNight ? "Night mode ON" : "Day mode ON") << endl;

        glutPostRedisplay();
    }
}

void initGL()
{
    glClearColor(0, 0, 0, 1);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1000, 0, 750);
    glMatrixMode(GL_MODELVIEW);
}

//  MAIN
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 750);
    glutCreateWindow("Village & City Scene - Press C / V to switch");
    initGL();
    glutMouseFunc(mouse);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(30, timerCallback, 0);
    glutMainLoop();
    return 0;
}
