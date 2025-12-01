#include "car.h"
#include "scene.h"
#include <GL/glut.h>

// Car rendering pieces
static void drawBody() {
    glColor3f(0.9f, 0.2f, 0.2f);

    // Lower hull
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.11f);
    box(0.6f, 0.9f, 0.16f);
    glPopMatrix();

    // Roof shell, leaving window gaps between hull and roof
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.32f);
    box(0.5f, 0.55f, 0.10f);
    glPopMatrix();

    // Pillars framing window holes
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix(); glTranslatef(-0.25f,  0.30f, 0.23f); box(0.06f, 0.10f, 0.20f); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.25f,  0.30f, 0.23f); box(0.06f, 0.10f, 0.20f); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.25f, -0.30f, 0.23f); box(0.06f, 0.10f, 0.20f); glPopMatrix();
    glPushMatrix(); glTranslatef( 0.25f, -0.30f, 0.23f); box(0.06f, 0.10f, 0.20f); glPopMatrix();

    // Small hood/bumper trim
    glColor3f(0.9f, 0.9f, 0.5f);
    glPushMatrix(); glTranslatef(0.0f, 0.47f, 0.14f); box(0.4f, 0.08f, 0.04f); glPopMatrix();
}

static void drawFrame() {
    float t = 0.03f;
    float halfW = 0.55f * 0.5f;
    float halfL = 0.60f * 0.5f;
    float zBase = 0.22f;
    float zTop = 0.50f;

    glColor3f(0.15f, 0.15f, 0.18f);

    glPushMatrix(); glTranslatef(-halfW + t,  halfL - t, (zBase + zTop) * 0.5f); box(t, t, (zTop - zBase)); glPopMatrix();
    glPushMatrix(); glTranslatef( halfW - t,  halfL - t, (zBase + zTop) * 0.5f); box(t, t, (zTop - zBase)); glPopMatrix();
    glPushMatrix(); glTranslatef(-halfW + t, -halfL + t, (zBase + zTop) * 0.5f); box(t, t, (zTop - zBase)); glPopMatrix();
    glPushMatrix(); glTranslatef( halfW - t, -halfL + t, (zBase + zTop) * 0.5f); box(t, t, (zTop - zBase)); glPopMatrix();

    glPushMatrix(); glTranslatef(-halfW + t, 0.0f, zTop - t); box(t, (halfL * 2.0f) - 2.0f * t, t); glPopMatrix();
    glPushMatrix(); glTranslatef( halfW - t, 0.0f, zTop - t); box(t, (halfL * 2.0f) - 2.0f * t, t); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f,  halfL - t, zTop - t); box((halfW * 2.0f) - 2.0f * t, t, t); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, -halfL + t, zTop - t); box((halfW * 2.0f) - 2.0f * t, t, t); glPopMatrix();

    glPushMatrix(); glTranslatef(-halfW + t, 0.0f, zBase + t); box(t, (halfL * 2.0f) - 2.0f * t, t); glPopMatrix();
    glPushMatrix(); glTranslatef( halfW - t, 0.0f, zBase + t); box(t, (halfL * 2.0f) - 2.0f * t, t); glPopMatrix();

    glPushMatrix(); glTranslatef(0.0f,  halfL - t, (zBase + zTop) * 0.5f); box((halfW * 2.0f) - 2.0f * t, t, (zTop - zBase) - 2.0f * t); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, -halfL + t, (zBase + zTop) * 0.5f); box((halfW * 2.0f) - 2.0f * t, t, (zTop - zBase) - 2.0f * t); glPopMatrix();
}

static void drawWindows() {
    float halfW = 0.55f * 0.5f;
    float halfL = 0.60f * 0.5f;
    float zBase = 0.22f + 0.03f;
    float zTop = 0.50f - 0.03f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.4f, 0.7f, 0.95f, 0.35f);

    float yF = halfL - 0.015f;
    glBegin(GL_QUADS);
    glVertex3f(-halfW + 0.05f, yF, zBase);
    glVertex3f( halfW - 0.05f, yF, zBase);
    glVertex3f( halfW - 0.05f, yF, zTop);
    glVertex3f(-halfW + 0.05f, yF, zTop);
    glEnd();

    float yR = -halfL + 0.015f;
    glBegin(GL_QUADS);
    glVertex3f(-halfW + 0.05f, yR, zBase);
    glVertex3f(-halfW + 0.05f, yR, zTop);
    glVertex3f( halfW - 0.05f, yR, zTop);
    glVertex3f( halfW - 0.05f, yR, zBase);
    glEnd();

    float xL = -halfW + 0.015f;
    float xR =  halfW - 0.015f;

    glBegin(GL_QUADS);
    glVertex3f(xL,  halfL - 0.05f, zBase);
    glVertex3f(xL, -halfL + 0.05f, zBase);
    glVertex3f(xL, -halfL + 0.05f, zTop);
    glVertex3f(xL,  halfL - 0.05f, zTop);
    glEnd();

    glBegin(GL_QUADS);
    glVertex3f(xR,  halfL - 0.05f, zBase);
    glVertex3f(xR,  halfL - 0.05f, zTop);
    glVertex3f(xR, -halfL + 0.05f, zTop);
    glVertex3f(xR, -halfL + 0.05f, zBase);
    glEnd();

    glDisable(GL_BLEND);
}

static void drawWheel() {
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(wheelAngle, 1.0f, 0.0f, 0.0f);
    glutSolidTorus(0.025f, 0.06f, 16, 24);
    glColor3f(0.8f, 0.8f, 0.85f);
    glutSolidTorus(0.005f, 0.02f, 12, 18);
    glPushMatrix();
    glRotatef(45.0f, 0.0f, 0.0f, 1.0f);
    box(0.002f, 0.06f, 0.06f);
    glRotatef(90.0f, 0.0f, 0.0f, 1.0f);
    box(0.002f, 0.06f, 0.06f);
    glPopMatrix();
    glPopMatrix();
}

static void drawWheels() {
    float x = 0.25f;
    float yFront = 0.30f;
    float yBack = -0.30f;
    float z = 0.06f;

    glPushMatrix(); glTranslatef(-x,  yFront, z); drawWheel(); glPopMatrix();
    glPushMatrix(); glTranslatef( x,  yFront, z); drawWheel(); glPopMatrix();
    glPushMatrix(); glTranslatef(-x,  yBack,  z); drawWheel(); glPopMatrix();
    glPushMatrix(); glTranslatef( x,  yBack,  z); drawWheel(); glPopMatrix();
}

void drawCar() {
    glPushMatrix();
    glTranslatef(carX, carY, 0.0f);
    glRotatef(carHeading, 0.0f, 0.0f, 1.0f);
    glScalef(carScale, carScale, carScale);
    drawBody();
    drawFrame();
    drawWindows();
    drawWheels();
    glPopMatrix();
}

void snapToIntersection() {
    carX = nearestRoad(carX);
    carY = nearestRoad(carY);
}

void tryMove(float distance) {
    float forwardX = 0.0f, forwardY = 0.0f;
    switch (headingIndex % 4) {
        case 0: forwardY = 1.0f; break;
        case 1: forwardX = 1.0f; break;
        case 2: forwardY = -1.0f; break;
        case 3: forwardX = -1.0f; break;
    }

    float newX = carX + forwardX * distance;
    float newY = carY + forwardY * distance;

    if (headingIndex % 2 == 0) {
        newX = nearestRoad(carX);
    } else {
        newY = nearestRoad(carY);
    }

    if (!insideCity(newX, newY)) return;
    if (collidesWithBuildings(newX, newY)) return;
    if (collidesWithLights(newX, newY)) return;

    carX = newX;
    carY = newY;
    wheelAngle += wheelDeltaForDistance(distance);
}

void turn(float delta) {
    snapToIntersection();
    int step = (delta > 0.0f) ? 1 : -1;
    headingIndex = (headingIndex + step + 4) % 4;
    carHeading = static_cast<float>(headingIndex * 90);
}
