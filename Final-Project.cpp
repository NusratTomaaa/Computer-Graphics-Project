#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#include <mmsystem.h>

#define PI 3.14159265358979323846

GLfloat w = 0.0f;

GLfloat shovelPhase = 0.0f;   // 0.0 to 1.0, one full dig cycle
GLfloat shovelAngle = 0.0f;   // current swing angle in degrees

GLfloat cloudPosition1 = 0.0f;
GLfloat cloudPosition2 = 0.0f;
GLfloat cloudSpeed = 0.005f;

GLfloat position = 1.0f;
GLfloat speed = 0.1f;

GLfloat birdPosition = -1.0f;
GLfloat birdSpeed = 0.1f;

GLfloat rainPosition = 0.0f;
GLfloat rainSpeed = 0.03f;

bool rainyDay = false;

// WINDMILL

void windmill()
{
    // TOWER LEFT SIDE
    glBegin(GL_QUADS);
    glColor3ub(60, 60, 65);
    glVertex2f(-0.28f, -0.55f);
    glVertex2f(0.00f, -0.55f);
    glVertex2f(0.00f, 0.15f);
    glVertex2f(-0.16f, 0.15f);
    glEnd();

    // TOWER RIGHT SIDE
    glBegin(GL_QUADS);
    glColor3ub(95, 95, 100);
    glVertex2f(0.00f, -0.55f);
    glVertex2f(0.28f, -0.55f);
    glVertex2f(0.16f, 0.15f);
    glVertex2f(0.00f, 0.15f);
    glEnd();

    // BRICKS
    glBegin(GL_QUADS);
    glColor3ub(170, 170, 175);

    glVertex2f(0.04f, 0.02f);
    glVertex2f(0.04f, 0.00f);
    glVertex2f(0.10f, 0.00f);
    glVertex2f(0.10f, 0.02f);

    glVertex2f(0.07f, -0.02f);
    glVertex2f(0.07f, -0.04f);
    glVertex2f(0.13f, -0.04f);
    glVertex2f(0.13f, -0.02f);

    glVertex2f(0.07f, -0.14f);
    glVertex2f(0.07f, -0.16f);
    glVertex2f(0.13f, -0.16f);
    glVertex2f(0.13f, -0.14f);

    glVertex2f(0.10f, -0.18f);
    glVertex2f(0.10f, -0.20f);
    glVertex2f(0.17f, -0.20f);
    glVertex2f(0.17f, -0.18f);

    glVertex2f(0.11f, -0.22f);
    glVertex2f(0.11f, -0.24f);
    glVertex2f(0.18f, -0.24f);
    glVertex2f(0.18f, -0.22f);
    glEnd();

    // WINDOW 1
    glBegin(GL_POLYGON);
    glColor3ub(30, 120, 220);
    glVertex2f(0.08f, -0.045f);
    glVertex2f(0.10f, -0.06f);
    glVertex2f(0.10f, -0.10f);
    glVertex2f(0.08f, -0.115f);
    glVertex2f(0.06f, -0.10f);
    glVertex2f(0.06f, -0.06f);
    glEnd();

    // WINDOW 2
    glBegin(GL_POLYGON);
    glColor3ub(30, 120, 220);
    glVertex2f(-0.10f, -0.25f);
    glVertex2f(-0.07f, -0.27f);
    glVertex2f(-0.07f, -0.33f);
    glVertex2f(-0.10f, -0.35f);
    glVertex2f(-0.13f, -0.33f);
    glVertex2f(-0.13f, -0.27f);
    glEnd();

    // CAP
    glBegin(GL_POLYGON);
    glColor3ub(40, 40, 45);
    glVertex2f(-0.20f, 0.12f);
    glVertex2f(0.20f, 0.12f);
    glVertex2f(0.14f, 0.24f);
    glVertex2f(0.05f, 0.32f);
    glVertex2f(-0.05f, 0.32f);
    glVertex2f(-0.14f, 0.24f);
    glEnd();

    // FOUR BLADES
    glPushMatrix();

    glTranslatef(0.0f, 0.27f, 0.0f);
    glRotatef(w, 0.0f, 0.0f, 1.0f);
    glTranslatef(0.0f, -0.27f, 0.0f);

    // BLADE 1 ARM
    glBegin(GL_QUADS);
    glColor3ub(200, 200, 200);
    glVertex2f(-0.004f, 0.259f);
    glVertex2f(0.597f, 0.040f);
    glVertex2f(0.606f, 0.062f);
    glVertex2f(0.004f, 0.281f);
    glEnd();

    // BLADE 1 PANEL
    glBegin(GL_QUADS);
    glColor3ub(240, 215, 170);
    glVertex2f(0.098f, 0.247f);
    glColor3ub(255, 255, 255);
    glVertex2f(0.587f, 0.069f);
    glVertex2f(0.634f, 0.199f);
    glColor3ub(240, 215, 170);
    glVertex2f(0.118f, 0.302f);
    glEnd();

    // BLADE 2 ARM
    glBegin(GL_QUADS);
    glColor3ub(200, 200, 200);
    glVertex2f(0.011f, 0.266f);
    glVertex2f(0.230f, 0.867f);
    glVertex2f(0.208f, 0.876f);
    glVertex2f(-0.011f, 0.274f);
    glEnd();

    // BLADE 2 PANEL
    glBegin(GL_QUADS);
    glColor3ub(240, 215, 170);
    glVertex2f(0.023f, 0.368f);
    glColor3ub(255, 255, 255);
    glVertex2f(0.201f, 0.857f);
    glVertex2f(0.071f, 0.904f);
    glColor3ub(240, 215, 170);
    glVertex2f(-0.032f, 0.388f);
    glEnd();

    // BLADE 3 ARM
    glBegin(GL_QUADS);
    glColor3ub(200, 200, 200);
    glVertex2f(0.004f, 0.281f);
    glVertex2f(-0.597f, 0.500f);
    glVertex2f(-0.606f, 0.478f);
    glVertex2f(-0.004f, 0.259f);
    glEnd();

    // BLADE 3 PANEL
    glBegin(GL_QUADS);
    glColor3ub(240, 215, 170);
    glVertex2f(-0.098f, 0.293f);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.587f, 0.471f);
    glVertex2f(-0.634f, 0.341f);
    glColor3ub(240, 215, 170);
    glVertex2f(-0.118f, 0.238f);
    glEnd();

    // BLADE 4 ARM
    glBegin(GL_QUADS);
    glColor3ub(200, 200, 200);
    glVertex2f(-0.011f, 0.274f);
    glVertex2f(-0.230f, -0.327f);
    glVertex2f(-0.208f, -0.336f);
    glVertex2f(0.011f, 0.266f);
    glEnd();

    // BLADE 4 PANEL
    glBegin(GL_QUADS);
    glColor3ub(240, 215, 170);
    glVertex2f(-0.023f, 0.172f);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.201f, -0.317f);
    glVertex2f(-0.071f, -0.364f);
    glColor3ub(240, 215, 170);
    glVertex2f(0.032f, 0.152f);
    glEnd();

    glPopMatrix();

    // HUB
    glBegin(GL_POLYGON);
    glColor3ub(170, 170, 170);
    glVertex2f(0.035f, 0.27f);
    glVertex2f(0.025f, 0.295f);
    glVertex2f(0.0f, 0.305f);
    glVertex2f(-0.025f, 0.295f);
    glVertex2f(-0.035f, 0.27f);
    glVertex2f(-0.025f, 0.245f);
    glVertex2f(0.0f, 0.235f);
    glVertex2f(0.025f, 0.245f);
    glEnd();

    // HUB CENTER
    glBegin(GL_QUADS);
    glColor3ub(90, 90, 90);
    glVertex2f(-0.012f, 0.282f);
    glVertex2f(0.012f, 0.282f);
    glVertex2f(0.012f, 0.258f);
    glVertex2f(-0.012f, 0.258f);
    glEnd();
}


// CLOUD

void cloud()
{
    int jc;
    GLfloat xc = -0.5f, yc = 0.8f, radiusc = 0.1f;
    int triangleAmountc = 20;
    GLfloat twicePic = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    if (rainyDay)
    glColor3ub(65, 70, 80);
else
    glColor3ub(255, 255, 255);
    glVertex2f(xc, yc);

    for (jc = 0; jc <= triangleAmountc; jc++) {
        glVertex2f(
            xc + radiusc * cos(jc * twicePic / triangleAmountc),
            yc + radiusc * sin(jc * twicePic / triangleAmountc)
        );
    }
    glEnd();

    int j2;
    GLfloat xc2 = -0.4f, yc2 = 0.75f, radiusc2 = 0.08f;
    int triangleAmountc2 = 20;
    GLfloat twicePic2 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    if (rainyDay)
    glColor3ub(65, 70, 80);
else
    glColor3ub(255, 255, 255);
    glVertex2f(xc2, yc2);

    for (j2 = 0; j2 <= triangleAmountc2; j2++) {
        glVertex2f(
            xc2 + radiusc2 * cos(j2 * twicePic2 / triangleAmountc2),
            yc2 + radiusc2 * sin(j2 * twicePic2 / triangleAmountc2)
        );
    }
    glEnd();

    int j3;
    GLfloat xc3 = -0.48f, yc3 = 0.69f, radiusc3 = 0.07f;
    int triangleAmountc3 = 20;
    GLfloat twicePic3 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    if (rainyDay)
    glColor3ub(65, 70, 80);
else
    glColor3ub(255, 255, 255);
    glVertex2f(xc3, yc3);

    for (j3 = 0; j3 <= triangleAmountc3; j3++) {
        glVertex2f(
            xc3 + radiusc3 * cos(j3 * twicePic3 / triangleAmountc3),
            yc3 + radiusc3 * sin(j3 * twicePic3 / triangleAmountc3)
        );
    }
    glEnd();

    int j4;
    GLfloat xc4 = -0.6f, yc4 = 0.7f, radiusc4 = 0.1f;
    int triangleAmountc4 = 20;
    GLfloat twicePic4 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
   if (rainyDay)
    glColor3ub(65, 70, 80);
else
    glColor3ub(255, 255, 255);
    glVertex2f(xc4, yc4);

    for (j4 = 0; j4 <= triangleAmountc4; j4++) {
        glVertex2f(
            xc4 + radiusc4 * cos(j4 * twicePic4 / triangleAmountc4),
            yc4 + radiusc4 * sin(j4 * twicePic4 / triangleAmountc4)
        );
    }
    glEnd();

    int j5;
    GLfloat xc5 = -0.65f, yc5 = 0.8f, radiusc5 = 0.1f;
    int triangleAmountc5 = 20;
    GLfloat twicePic5 = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    if (rainyDay)
    glColor3ub(65, 70, 80);
else
    glColor3ub(255, 255, 255);
    glVertex2f(xc5, yc5);

    for (j5 = 0; j5 <= triangleAmountc5; j5++) {
        glVertex2f(
            xc5 + radiusc5 * cos(j5 * twicePic5 / triangleAmountc5),
            yc5 + radiusc5 * sin(j5 * twicePic5 / triangleAmountc5)
        );
    }
    glEnd();
}

void rainySky()
{
    glBegin(GL_QUADS);

    glColor3ub(75, 85, 100);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);

    glColor3ub(150, 160, 170);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(-1.0f, -0.15f);

    glEnd();
}
void rain()
{
    glLineWidth(1.0f);
    glColor3ub(190, 210, 230);

    glBegin(GL_LINES);

    // Raindrop 1
    glVertex2f(-0.90f, 0.95f);
    glVertex2f(-0.92f, 0.85f);

    // Raindrop 2
    glVertex2f(-0.70f, 0.75f);
    glVertex2f(-0.72f, 0.65f);

    // Raindrop 3
    glVertex2f(-0.50f, 0.90f);
    glVertex2f(-0.52f, 0.80f);

    // Raindrop 4
    glVertex2f(-0.30f, 0.65f);
    glVertex2f(-0.32f, 0.55f);

    // Raindrop 5
    glVertex2f(-0.10f, 0.85f);
    glVertex2f(-0.12f, 0.75f);

    // Raindrop 6
    glVertex2f(0.10f, 0.70f);
    glVertex2f(0.08f, 0.60f);

    // Raindrop 7
    glVertex2f(0.30f, 0.95f);
    glVertex2f(0.28f, 0.85f);

    // Raindrop 8
    glVertex2f(0.50f, 0.80f);
    glVertex2f(0.48f, 0.70f);

    // Raindrop 9
    glVertex2f(0.70f, 0.60f);
    glVertex2f(0.68f, 0.50f);

    // Raindrop 10
    glVertex2f(0.90f, 0.90f);
    glVertex2f(0.88f, 0.80f);

    glEnd();
}
void sky()
{
    glBegin(GL_QUADS);
    glColor3ub(128, 212, 255);
    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(-1.0f, -0.15f);
    glEnd();
}


void sun()
{
    GLfloat x = 0.60f;
    GLfloat y = 0.70f;
    GLfloat radius = 0.12f;

    int j;
    int triangleAmount = 120;

    glColor3ub(255, 255, 0);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);

    for (j = 0; j <= triangleAmount; j++) {
        glVertex2f(
            x + radius * cos(j * 2.0f * PI / triangleAmount),
            y + radius * sin(j * 2.0f * PI / triangleAmount)
        );
    }
    glEnd();
}


void birds()
{
    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);

    glVertex2f(-0.15f, 0.45f);
    glVertex2f(-0.10f, 0.50f);
    glVertex2f(-0.10f, 0.50f);
    glVertex2f(-0.05f, 0.45f);

    glVertex2f(0.00f, 0.40f);
    glVertex2f(0.05f, 0.45f);
    glVertex2f(0.05f, 0.45f);
    glVertex2f(0.10f, 0.40f);

    glVertex2f(0.15f, 0.45f);
    glVertex2f(0.20f, 0.50f);
    glVertex2f(0.20f, 0.50f);
    glVertex2f(0.25f, 0.45f);

    glEnd();
}


// BACKGROUND MOUNTAINS

void mountains()
{
    glBegin(GL_POLYGON);
    glColor3ub(0, 110, 0);
    glVertex2f(-1.0f, -0.15f);
    glVertex2f(-0.88f, -0.02f);
    glVertex2f(-0.78f, 0.02f);
    glVertex2f(-0.68f, -0.04f);
    glVertex2f(-0.57f, 0.05f);
    glVertex2f(-0.48f, 0.00f);
    glVertex2f(-0.38f, 0.04f);
    glVertex2f(-0.28f, -0.03f);
    glVertex2f(-0.18f, 0.02f);
    glVertex2f(-0.08f, -0.06f);
    glVertex2f(0.02f, -0.01f);
    glVertex2f(0.12f, 0.04f);
    glVertex2f(0.22f, -0.02f);
    glVertex2f(0.32f, 0.03f);
    glVertex2f(0.42f, -0.04f);
    glVertex2f(0.52f, 0.02f);
    glVertex2f(0.62f, -0.03f);
    glVertex2f(0.72f, 0.02f);
    glVertex2f(0.82f, -0.05f);
    glVertex2f(0.92f, 0.00f);
    glVertex2f(1.0f, -0.08f);
    glVertex2f(1.0f, -0.15f);
    glEnd();
}


// UPPER GRASS

void upperGrass()
{
    glBegin(GL_QUADS);
    if (rainyDay)
        glColor3ub(0, 142, 0);
    else
        glColor3ub(0, 190, 0);
    glVertex2f(-1.0f, -0.15f);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(1.0f, -0.55f);
    glVertex2f(-1.0f, -0.55f);
    glEnd();
}


// LIGHT GREEN GRASS STRIP

void lightGreenGrass()
{
    glBegin(GL_QUADS);
    if (rainyDay)
    glColor3ub(68, 191, 0);
else

    glColor3ub(90, 255, 0);
    glVertex2f(-1.0f, -0.25f);
    glVertex2f(1.0f, -0.25f);
    glVertex2f(1.0f, -0.40f);
    glVertex2f(-1.0f, -0.40f);
    glEnd();
}


// PERSON

void person()
{
    // Legs
    glBegin(GL_QUADS);
    glColor3ub(125, 55, 0);
    glVertex2f(0.045f, -0.285f);
    glVertex2f(0.075f, -0.285f);
    glVertex2f(0.105f, -0.405f);
    glVertex2f(0.080f, -0.405f);

    glVertex2f(0.015f, -0.285f);
    glVertex2f(0.045f, -0.285f);
    glVertex2f(0.015f, -0.405f);
    glVertex2f(-0.010f, -0.405f);
    glEnd();

    // Blue shirt/body
    glBegin(GL_POLYGON);
    glColor3ub(0, 0, 255);
    glVertex2f(0.020f, -0.185f);
    glVertex2f(0.045f, -0.195f);
    glVertex2f(0.07f, -0.230f);
    glVertex2f(0.065f, -0.250f);
    glVertex2f(0.08f, -0.285f);
    glVertex2f(0.015f, -0.285f);
    glVertex2f(0.010f, -0.225f);
    glEnd();
    // Head
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 190, 0);
    glVertex2f(0.025f, -0.175f);

    for (int personCircle = 0; personCircle <= 30; personCircle++) {
        glVertex2f(
            0.025f + 0.018f * cos(personCircle * 2.0f * PI / 30),
            -0.175f + 0.018f * sin(personCircle * 2.0f * PI / 30)
        );
    }
    glEnd();

    // Yellow hat
    glBegin(GL_TRIANGLES);
    glColor3ub(255, 230, 0);
    glVertex2f(-0.015f, -0.165f);
    glVertex2f(0.070f, -0.165f);
    glVertex2f(0.030f, -0.125f);
    glEnd();

    glPushMatrix();
    glTranslatef(0.012f, -0.23f, 0.0f);      // move to shoulder
    glRotatef(shovelAngle, 0.0f, 0.0f, 1.0f);
    glTranslatef(-0.012f, 0.23f, 0.0f);      // move back

    // Left arm
    glBegin(GL_QUADS);
    glColor3ub(215, 182, 167);
    glVertex2f(0.005f, -0.225f);
    glVertex2f(0.020f, -0.235f);
    glVertex2f(-0.035f, -0.315f);
    glVertex2f(-0.050f, -0.305f);
    glEnd();

    // Axe handle
    glBegin(GL_QUADS);
    glColor3ub(125, 55, 0);
    glVertex2f(-0.035f, -0.310f);
    glVertex2f(-0.025f, -0.315f);
    glVertex2f(-0.105f, -0.385f);
    glVertex2f(-0.115f, -0.380f);
    glEnd();

    // Axe blade
    glBegin(GL_TRIANGLES);
    glColor3ub(230, 230, 230);
    glVertex2f(-0.115f, -0.380f);
    glVertex2f(-0.145f, -0.405f);
    glVertex2f(-0.085f, -0.405f);
    glEnd();

    glPopMatrix();
}


// FIRST CHILD

void child1()
{
    // Red dress
    glBegin(GL_QUADS);
    glColor3ub(255, 0, 0);

    glVertex2f(-0.67f, -0.25f);
    glVertex2f(-0.59f, -0.25f);
    glVertex2f(-0.57f, -0.35f);
    glVertex2f(-0.69f, -0.35f);

    glEnd();

    // Head
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 190, 0);

    glVertex2f(-0.63f, -0.22f);

    for (int i = 0; i <= 30; i++)
    {
        glVertex2f(
            -0.63f + 0.035f * cos(i * 2.0f * PI / 30),
            -0.22f + 0.035f * sin(i * 2.0f * PI / 30)
        );
    }

    glEnd();

    // Arms
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 0);

    glVertex2f(-0.67f, -0.27f);
    glVertex2f(-0.73f, -0.23f);

    glVertex2f(-0.59f, -0.27f);
    glVertex2f(-0.55f, -0.22f);

    glEnd();

    // Legs
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 0);

    // Left leg
    glVertex2f(-0.63f, -0.35f);
    glVertex2f(-0.70f, -0.40f);

    // Right leg
    glVertex2f(-0.63f, -0.35f);
    glVertex2f(-0.55f, -0.40f);

    glEnd();
}

//personUmbralla
void personWithUmbrella()
{
    // Left leg
    glBegin(GL_QUADS);
    glColor3ub(125, 55, 0);
    glVertex2f(-0.04f, -0.28f);
    glVertex2f(-0.01f, -0.28f);
    glVertex2f(-0.02f, -0.40f);
    glVertex2f(-0.05f, -0.40f);
    glEnd();

    // Right leg
    glBegin(GL_QUADS);
    glColor3ub(125, 55, 0);
    glVertex2f(0.01f, -0.28f);
    glVertex2f(0.04f, -0.28f);
    glVertex2f(0.05f, -0.40f);
    glVertex2f(0.02f, -0.40f);
    glEnd();

    // Body
    glBegin(GL_QUADS);
    glColor3ub(150, 40, 200);
    glVertex2f(-0.035f, -0.17f);
    glVertex2f(0.035f, -0.17f);
    glVertex2f(0.05f, -0.28f);
    glVertex2f(-0.05f, -0.28f);
    glEnd();

    // Head
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 190, 100);
    glVertex2f(0.0f, -0.13f);

    for (int i = 0; i <= 30; i++)
    {
        glVertex2f(
            0.0f + 0.03f * cos(i * 2.0f * PI / 30),
            -0.13f + 0.03f * sin(i * 2.0f * PI / 30)
        );
    }

    glEnd();

    // Left arm
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 100);
    glVertex2f(-0.035f, -0.18f);
    glVertex2f(-0.07f, -0.25f);
    glEnd();

    // Umbrella stick
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glColor3ub(40, 40, 40);
    glVertex2f(0.08f, 0.10f);
    glVertex2f(0.08f, -0.25f);
    glEnd();

    // Umbrella handle
    glBegin(GL_LINES);
    glColor3ub(40, 40, 40);
    glVertex2f(0.08f, -0.25f);
    glVertex2f(0.11f, -0.25f);

    glVertex2f(0.11f, -0.25f);
    glVertex2f(0.11f, -0.22f);
    glEnd();

    // Right arm holding umbrella
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 100);
    glVertex2f(0.035f, -0.18f);
    glVertex2f(0.08f, -0.21f);
    glEnd();

    // Umbrella upper part
    glBegin(GL_POLYGON);
    glColor3ub(0, 0, 0);

    glVertex2f(-0.12f, -0.02f);
    glVertex2f(-0.08f, 0.04f);
    glVertex2f(-0.01f, 0.08f);
    glVertex2f(0.08f, 0.10f);
    glVertex2f(0.17f, 0.08f);
    glVertex2f(0.24f, 0.04f);
    glVertex2f(0.28f, -0.02f);

    glEnd();

    // Umbrella middle design
    glBegin(GL_TRIANGLES);
    glColor3ub(15, 15, 15);
    glVertex2f(0.08f, 0.10f);
    glVertex2f(0.01f, -0.02f);
    glVertex2f(0.15f, -0.02f);
    glEnd();

    glLineWidth(1.0f);
}
// SECOND CHILD

void child2()
{
    // Green dress
    glBegin(GL_QUADS);
    glColor3ub(0, 180, 60);

    glVertex2f(-0.44f, -0.25f);
    glVertex2f(-0.36f, -0.25f);
    glVertex2f(-0.34f, -0.35f);
    glVertex2f(-0.46f, -0.35f);

    glEnd();

    // Head
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 190, 0);

    glVertex2f(-0.40f, -0.22f);

    for (int i = 0; i <= 30; i++)
    {
        glVertex2f(
            -0.40f + 0.035f * cos(i * 2.0f * PI / 30),
            -0.22f + 0.035f * sin(i * 2.0f * PI / 30)
        );
    }

    glEnd();

    // Arms
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 0);

    glVertex2f(-0.44f, -0.27f);
    glVertex2f(-0.49f, -0.22f);

    glVertex2f(-0.36f, -0.27f);
    glVertex2f(-0.32f, -0.23f);

    glEnd();

    // Legs
    glLineWidth(4.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 0);

    // Left leg
    glVertex2f(-0.40f, -0.35f);
    glVertex2f(-0.47f, -0.40f);

    // Right leg
    glVertex2f(-0.40f, -0.35f);
    glVertex2f(-0.32f, -0.40f);

    glEnd();
}


// BROWN RIVER BANK

void brownRiverBank()
{
    glBegin(GL_QUADS);
    glColor3ub(125, 55, 0);
    glVertex2f(-1.0f, -0.55f);
    glVertex2f(1.0f, -0.55f);
    glVertex2f(1.0f, -0.60f);
    glVertex2f(-1.0f, -0.60f);
    glEnd();
}


// RIVER

void river()
{
    glBegin(GL_QUADS);
    if (rainyDay)
        glColor3ub(0, 90, 184);
    else
        glColor3ub(0, 120, 245);
    glVertex2f(-1.0f, -0.60f);
    glVertex2f(1.0f, -0.60f);
    glVertex2f(1.0f, -0.90f);
    glVertex2f(-1.0f, -0.90f);
    glEnd();
}


// WHITE WATER MARKS

void whiteWaterMarks()
{
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 255, 255);

    glVertex2f(-0.75f, -0.70f);
    glVertex2f(-0.60f, -0.70f);

    glVertex2f(-0.65f, -0.75f);
    glVertex2f(-0.50f, -0.75f);

    glVertex2f(-0.30f, -0.85f);
    glVertex2f(-0.10f, -0.85f);

    glVertex2f(0.30f, -0.70f);
    glVertex2f(0.50f, -0.70f);

    glVertex2f(0.15f, -0.80f);
    glVertex2f(0.35f, -0.80f);

    glVertex2f(0.75f, -0.70f);
    glVertex2f(0.90f, -0.70f);

    glVertex2f(0.50f, -0.80f);
    glVertex2f(0.65f, -0.80f);

    glEnd();
}


// HUMAN ON BOAT

void boatPerson()
{
    // Body
    glBegin(GL_QUADS);
    glColor3ub(0, 0, 255);
    glVertex2f(-0.34f, -0.65f);
    glVertex2f(-0.28f, -0.65f);
    glVertex2f(-0.28f, -0.70f);
    glVertex2f(-0.34f, -0.70f);
    glEnd();

    // Head
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(255, 190, 0);
    glVertex2f(-0.31f, -0.63f);

    for (int i = 0; i <= 30; i++) {
        glVertex2f(
            -0.31f + 0.025f * cos(i * 2.0f * PI / 30),
            -0.63f + 0.025f * sin(i * 2.0f * PI / 30)
        );
    }
    glEnd();

    // Left arm
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glColor3ub(255, 190, 0);
    glVertex2f(-0.34f, -0.66f);
    glVertex2f(-0.37f, -0.69f);

    // Right arm
    glVertex2f(-0.28f, -0.66f);
    glVertex2f(-0.25f, -0.69f);
    glEnd();
}


// BOAT

void boat()
{
    // Boat body
    glBegin(GL_POLYGON);
    glColor3ub(120, 50, 0);
    glVertex2f(-0.40f, -0.70f);
    glVertex2f(0.10f, -0.70f);
    glVertex2f(0.00f, -0.80f);
    glVertex2f(-0.30f, -0.80f);
    glEnd();

    // Boat mast
    glBegin(GL_QUADS);
    glColor3ub(100, 50, 0);
    glVertex2f(-0.21f, -0.70f);
    glVertex2f(-0.20f, -0.70f);
    glVertex2f(-0.20f, -0.40f);
    glVertex2f(-0.21f, -0.40f);
    glEnd();

    // White sail
    glBegin(GL_TRIANGLES);
    glColor3ub(255, 255, 255);
    glVertex2f(-0.20f, -0.40f);
    glVertex2f(-0.20f, -0.66f);
    glVertex2f(0.00f, -0.66f);
    glEnd();

    // Person on the boat
    boatPerson();
}


// GRASS BELOW THE RIVER

void grassBelowRiver()
{
    glBegin(GL_QUADS);
    glColor3ub(0, 160, 0);
    glVertex2f(-1.0f, -0.90f);
    glVertex2f(1.0f, -0.90f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(-1.0f, -1.0f);
    glEnd();
}


// HOUSE

void house()
{
    // House stair
    glBegin(GL_QUADS);
    glColor3ub(192, 192, 192);
    glVertex2f(0.3f, -0.22f);
    glVertex2f(0.3f, -0.25f);
    glVertex2f(0.9f, -0.25f);
    glVertex2f(0.9f, -0.22f);
    glEnd();

    // House body
    glBegin(GL_QUADS);
    glColor3ub(255, 221, 153);
    glVertex2f(0.35f, 0.1);
    glVertex2f(0.35f, -0.22f);
    glVertex2f(0.85f, -0.22f);
    glVertex2f(0.85f, 0.1f);
    glEnd();

    // House roof
    glBegin(GL_POLYGON);
    glColor3ub(255, 64, 25);
    glVertex2f(0.5f, 0.3f);
    glVertex2f(0.3f, 0.1f);
    glVertex2f(0.9f, 0.1f);
    glVertex2f(0.7f, 0.3f);
    glEnd();

    // Door
    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.54f, 0.05);
    glVertex2f(0.54f, -0.22f);
    glVertex2f(0.66f, -0.22f);
    glVertex2f(0.66f, 0.05);
    glEnd();

    // Window 1
    glBegin(GL_QUADS);
    glColor3ub(64, 64, 64);
    glVertex2f(0.4f, 0.03);
    glVertex2f(0.4f, -0.13f);
    glVertex2f(0.5f, -0.13f);
    glVertex2f(0.5f, 0.03);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.42f, 0.03);
    glVertex2f(0.42f, -0.13f);
    glVertex2f(0.43f, -0.13f);
    glVertex2f(0.43f, 0.03);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.47f, 0.03);
    glVertex2f(0.47f, -0.13f);
    glVertex2f(0.48f, -0.13f);
    glVertex2f(0.48f, 0.03);
    glEnd();

    // Window 2
    glBegin(GL_QUADS);
    glColor3ub(64, 64, 64);
    glVertex2f(0.7f, 0.03);
    glVertex2f(0.7f, -0.13f);
    glVertex2f(0.8f, -0.13f);
    glVertex2f(0.8f, 0.03);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.72f, 0.03);
    glVertex2f(0.72f, -0.13f);
    glVertex2f(0.73f, -0.13f);
    glVertex2f(0.73f, 0.03);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.77f, 0.03);
    glVertex2f(0.77f, -0.13f);
    glVertex2f(0.78f, -0.13f);
    glVertex2f(0.78f, 0.03);
    glEnd();
}


// TREES

void trees()
{
    // Right tree
    glBegin(GL_POLYGON);
    glColor3ub(153, 102, 0);
    glVertex2f(0.94f, 0.38f);
    glVertex2f(0.93f, 0.38f);
    glVertex2f(0.92f, 0.28f);
    glVertex2f(0.92f, -0.17f);
    glVertex2f(0.96f, -0.17f);
    glVertex2f(0.96f, 0.27f);
    glEnd();

    // Leaf 1
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(0.94f, 0.38f);
    glVertex2f(0.77f, 0.38f);
    glVertex2f(0.72f, 0.27f);
    glEnd();

    // Leaf 2
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(0.94f, 0.38f);
    glVertex2f(0.85f, 0.59f);
    glVertex2f(0.72f, 0.57f);
    glEnd();

    // Leaf 3
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(1.0f, 0.7f);
    glVertex2f(0.94f, 0.6f);
    glVertex2f(0.94f, 0.38f);
    glEnd();

    // Leaf 4
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(1.0f, 0.5f);
    glVertex2f(0.94f, 0.38f);
    glVertex2f(1.0f, 0.4f);
    glEnd();

    // Left tree
    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-.85f, 0.05);
    glVertex2f(-.85f, -0.3f);
    glVertex2f(-0.8f, -0.3f);
    glVertex2f(-0.8f, 0.05);
    glEnd();

    // Leaf 1
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(-0.83f, 0.25f);
    glVertex2f(-1.0f, 0.05f);
    glVertex2f(-0.65f, 0.05f);
    glEnd();

    // Leaf 2
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(-0.83f, 0.35f);
    glVertex2f(-0.96f, 0.15f);
    glVertex2f(-0.69f, 0.15f);
    glEnd();

    // Leaf 3
    glBegin(GL_TRIANGLES);
    glColor3ub(0, 179, 60);
    glVertex2f(-0.83f, 0.45f);
    glVertex2f(-0.91f, 0.3f);
    glVertex2f(-0.75f, 0.3f);
    glEnd();
}


// FENCES

void fences()
{
    // Right fence
    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.75f, -0.44);
    glVertex2f(0.75f, -0.46f);
    glVertex2f(1.0f, -0.46f);
    glVertex2f(1.0f, -0.44f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.75f, -0.38);
    glVertex2f(0.75f, -0.4f);
    glVertex2f(1.0f, -0.4f);
    glVertex2f(1.0f, -0.38f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.79f, -0.35);
    glVertex2f(0.79f, -0.5f);
    glVertex2f(0.81f, -0.5f);
    glVertex2f(0.81f, -0.35f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.86f, -0.35);
    glVertex2f(0.86f, -0.5f);
    glVertex2f(0.88f, -0.5f);
    glVertex2f(0.88f, -0.35f);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(0.93f, -0.35);
    glVertex2f(0.93f, -0.5f);
    glVertex2f(0.95f, -0.5f);
    glVertex2f(0.95f, -0.35f);
    glEnd();

    // Left fence
    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-0.75f, -0.44);
    glVertex2f(-0.75f, -0.46);
    glVertex2f(-1.0f, -0.46);
    glVertex2f(-1.0f, -0.44);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-0.75f, -0.38);
    glVertex2f(-0.75f, -0.4f);
    glVertex2f(-1.0f, -0.4f);
    glVertex2f(-1.0f, -0.38);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-0.79f, -0.35);
    glVertex2f(-0.79f, -0.5f);
    glVertex2f(-0.81f, -0.5f);
    glVertex2f(-0.81f, -0.35);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-0.86f, -0.35);
    glVertex2f(-0.86f, -0.5f);
    glVertex2f(-0.88f, -0.5f);
    glVertex2f(-0.88f, -0.35);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(153, 102, 0);
    glVertex2f(-0.93f, -0.35);
    glVertex2f(-0.93f, -0.5f);
    glVertex2f(-0.95f, -0.5f);
    glVertex2f(-0.95f, -0.35);
    glEnd();
}


// UPDATE BOAT

void updateBoat(int value)
{
    if (position < -1.0f)
        position = 1.5f;

    position -= speed * 0.5;

    glutPostRedisplay();
    glutTimerFunc(100, updateBoat, 0);
}


// UPDATE BIRD

void updateBird(int value)
{
    if (birdPosition > 1.15f)
        birdPosition = -1.0f;

    birdPosition += birdSpeed;

    glutPostRedisplay();
    glutTimerFunc(100, updateBird, 0);
}


// UPDATE ANIMATION

void updateAnimation(int value)
{
    // Windmill rotation
    if (rainyDay)
        w += 5.0f;
    else
        w += 2.0f;

    if (w >= 360.0f)
        w = 0.0f;

        // Shovel swing: slow lift, fast strike down
    shovelPhase += 0.015f;
    if (shovelPhase >= 1.0f)
        shovelPhase -= 1.0f;

    GLfloat lift;
    if (shovelPhase < 0.7f)
        lift = shovelPhase / 0.7f;                 // raising slowly
    else
        lift = 1.0f - (shovelPhase - 0.7f) / 0.3f; // striking down fast

    shovelAngle = -80.0f * lift;   // negative = rotate upward

    // Cloud 1
    cloudPosition1 -= cloudSpeed;

    if (cloudPosition1 < -1.5f)
        cloudPosition1 = 1.5f;

    // Cloud 2
    cloudPosition2 -= cloudSpeed;

    if (cloudPosition2 < -1.5f)
        cloudPosition2 = 1.5f;

    // Rain animation
    if (rainyDay)
    {
        rainPosition -= rainSpeed;

        if (rainPosition <= -0.5f)
        {
            rainPosition += 0.5f;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, updateAnimation, 0);
}


// NIGHT SKY LIGHT

void skyLight()
{
    glBegin(GL_QUADS);

    glColor3ub(5, 10, 40);

    glVertex2f(-1.0f, 1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(1.0f, -0.15f);
    glVertex2f(-1.0f, -0.15f);

    glEnd();
}


// MOON

void moon()
{
    GLfloat x = 0.60f;
    GLfloat y = 0.70f;
    GLfloat radius = 0.12f;

    int j;
    int triangleAmount = 100;

    // Main moon
    glBegin(GL_TRIANGLE_FAN);

    glColor3ub(255, 255, 210);
    glVertex2f(x, y);

    for (j = 0; j <= triangleAmount; j++)
    {
        glVertex2f(
            x + radius * cos(j * 2.0f * PI / triangleAmount),
            y + radius * sin(j * 2.0f * PI / triangleAmount)
        );
    }

    glEnd();

    // Dark part to create crescent shape
    glBegin(GL_TRIANGLE_FAN);

    glColor3ub(5, 10, 40);

    glVertex2f(x + 0.06f, y + 0.05f);

    for (j = 0; j <= triangleAmount; j++)
    {
        glVertex2f(
            x + 0.06f + radius * cos(j * 2.0f * PI / triangleAmount),
            y + 0.05f + radius * sin(j * 2.0f * PI / triangleAmount)
        );
    }

    glEnd();
}


// STARS

void stars()
{
    glPointSize(3.0f);

    glBegin(GL_POINTS);

    glColor3ub(255, 255, 255);

    glVertex2f(-0.85f, 0.85f);
    glVertex2f(-0.65f, 0.95f);
    glVertex2f(-0.40f, 0.82f);
    glVertex2f(-0.15f, 0.92f);
    glVertex2f(0.10f, 0.80f);
    glVertex2f(0.35f, 0.94f);
    glVertex2f(0.85f, 0.88f);

    glVertex2f(-0.90f, 0.65f);
    glVertex2f(-0.70f, 0.55f);
    glVertex2f(-0.45f, 0.68f);
    glVertex2f(-0.20f, 0.58f);
    glVertex2f(0.05f, 0.65f);
    glVertex2f(0.35f, 0.55f);
    glVertex2f(0.90f, 0.62f);

    glVertex2f(-0.80f, 0.35f);
    glVertex2f(-0.55f, 0.42f);
    glVertex2f(-0.30f, 0.30f);
    glVertex2f(0.15f, 0.40f);
    glVertex2f(0.40f, 0.32f);
    glVertex2f(0.80f, 0.40f);

    glVertex2f(-0.95f, 0.95f);
    glVertex2f(-0.50f, 0.90f);
    glVertex2f(-0.05f, 0.72f);
    glVertex2f(0.25f, 0.85f);
    glVertex2f(0.75f, 0.95f);
    glVertex2f(-0.75f, 0.75f);
    glVertex2f(-0.35f, 0.50f);
    glVertex2f(0.48f, 0.72f);
    glVertex2f(0.95f, 0.78f);

    glEnd();
}


// DAY DISPLAY

void display1()
{
    rainyDay = false;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);


    // SKY
    sky();

    // SUN
    sun();

    // WINDMILL
    glPushMatrix();
    glTranslatef(-0.5f, 0.1f, 0.0f);
    glScalef(0.5f, 0.5f, 0);
    windmill();
    glPopMatrix();

    // BACKGROUND MOUNTAINS
    mountains();

    // UPPER GRASS
    upperGrass();

    // LIGHT GREEN GRASS STRIP
    lightGreenGrass();

    // PERSON
    person();

    // BROWN RIVER BANK
    brownRiverBank();

    // RIVER
    river();

    // WHITE WATER MARKS
    whiteWaterMarks();

    // GRASS BELOW THE RIVER
    grassBelowRiver();

    // HOUSE
    house();

    // THREE BIRDS
    glPushMatrix();
    glTranslatef(birdPosition, 0.0f, 0.0f);
    birds();
    glPopMatrix();

    // TREES
    trees();

    // FENCES
    fences();

    // BOAT AND PERSON
    glPushMatrix();
    glTranslatef(position, 0.0f, 0.0f);
    boat();
    glPopMatrix();

    // CLOUD 1
    glPushMatrix();
    glTranslatef(0.7f + cloudPosition1, 0.0f, 0.0f);
    cloud();
    glPopMatrix();

    // CLOUD 2
    glPushMatrix();
    glTranslatef(cloudPosition2, 0.0f, 0.0f);
    cloud();
    glPopMatrix();

    glFlush();
}


// NIGHT DISPLAY

void display2()
{
    rainyDay = false;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);


    // NIGHT SKY
    skyLight();

    // STARS
    stars();

    // MOON
    moon();

    // WINDMILL
    glPushMatrix();
    glTranslatef(-0.5f, 0.1f, 0.0f);
    glScalef(0.5f, 0.5f, 0);
    windmill();
    glPopMatrix();

    // BACKGROUND MOUNTAINS
    mountains();

    // UPPER GRASS
    upperGrass();

    // LIGHT GREEN GRASS STRIP
    lightGreenGrass();

    // TWO CHILDREN LOOKING AT THE STARS
    child1();
    child2();

    // BROWN RIVER BANK
    brownRiverBank();

    // RIVER
    river();

    // WHITE WATER MARKS
    whiteWaterMarks();

    // GRASS BELOW THE RIVER
    grassBelowRiver();

    // HOUSE
    house();

    // TREES
    trees();

    // FENCES
    fences();

    glFlush();
}


// RAINY DAY DISPLAY

void display3()
{
    rainyDay = true;

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // RAINY SKY
    rainySky();

    // CLOUD 1
    glPushMatrix();
    glTranslatef(0.7f + cloudPosition1, 0.0f, 0.0f);
    cloud();
    glPopMatrix();

    // CLOUD 2
    glPushMatrix();
    glTranslatef(cloudPosition2, 0.0f, 0.0f);
    cloud();
    glPopMatrix();

    // WINDMILL
    glPushMatrix();
    glTranslatef(-0.5f, 0.1f, 0.0f);
    glScalef(0.5f, 0.5f, 1.0f);
    windmill();
    glPopMatrix();

    // BACKGROUND MOUNTAINS
    mountains();

    // GRASS
    upperGrass();
    lightGreenGrass();
    // Person with umbrella
    personWithUmbrella();

    // RIVER BANK
    brownRiverBank();

    // RIVER
    river();
    whiteWaterMarks();

    // GRASS BELOW RIVER
    grassBelowRiver();

    // HOUSE
    house();

    // TREES
    trees();

    // FENCES
    fences();

    // MOVING BOAT
    glPushMatrix();
    glTranslatef(position, 0.0f, 0.0f);
    boat();
    glPopMatrix();

    // DARK ENVIRONMENT


    // RAINFALL
   // Rain layer 1
glPushMatrix();
glTranslatef(0.0f, rainPosition, 0.0f);
rain();
glPopMatrix();

// Rain layer 2
glPushMatrix();
glTranslatef(0.0f, rainPosition + 0.5f, 0.0f);
rain();
glPopMatrix();

// Rain layer 3
glPushMatrix();
glTranslatef(0.0f, rainPosition - 0.5f, 0.0f);
rain();
glPopMatrix();

// Rain layer 4
glPushMatrix();
glTranslatef(0.0f, rainPosition - 1.0f, 0.0f);
rain();
glPopMatrix();

// Rain layer 5
glPushMatrix();
glTranslatef(0.0f, rainPosition - 1.5f, 0.0f);
rain();
glPopMatrix();

// Rain layer 6
glPushMatrix();
glTranslatef(0.0f, rainPosition - 2.0f, 0.0f);
rain();
glPopMatrix();



    glFlush();
}

// SOUND FUNCTION
void playSound(const char* filename)
{
    // Stop the sound that was playing previously.
    PlaySound(NULL, NULL, 0);

    // Play the selected scene's sound continuously in the background.
    PlaySound(filename, NULL, SND_ASYNC | SND_FILENAME | SND_LOOP);
}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
        case '1':
            glutDisplayFunc(display1);
            playSound("sound1.wav"); // Morning / Day sound
            break;

        case '2':
            glutDisplayFunc(display2);
            playSound("sound2.wav"); // Night sound
            break;

        case '3':
            glutDisplayFunc(display3);
            playSound("sound3.wav"); // Rainy day sound
            break;
    }

    glutPostRedisplay();
}
// MAIN FUNCTION

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitWindowSize(700, 525);

    glutCreateWindow("Village Background");

    glutDisplayFunc(display1);
    playSound("sound1.wav"); // Start with the morning / day sound

    glutKeyboardFunc(keyboard);

    glutTimerFunc(100, updateBoat, 0);
    glutTimerFunc(100, updateBird, 0);
    glutTimerFunc(16, updateAnimation, 0);

    glutMainLoop();

    return 0;
}
