#include "city.h"
#include "scene.h"
#include <GL/glut.h>
#include <algorithm>

void drawGround() {
    glColor3f(0.10f, 0.16f, 0.11f);
    glBegin(GL_QUADS);
    glVertex3f(-CITY_HALF - 1.0f, -CITY_HALF - 1.0f, -0.01f);
    glVertex3f( CITY_HALF + 1.0f, -CITY_HALF - 1.0f, -0.01f);
    glVertex3f( CITY_HALF + 1.0f,  CITY_HALF + 1.0f, -0.01f);
    glVertex3f(-CITY_HALF - 1.0f,  CITY_HALF + 1.0f, -0.01f);
    glEnd();
}

void drawRoadStrips() {
    float halfRoad = ROAD_WIDTH * 0.5f;
    glColor3f(0.15f, 0.15f, 0.16f);

    for (float y : roadPositions) {
        glBegin(GL_QUADS);
        glVertex3f(-CITY_HALF, y - halfRoad, 0.0f);
        glVertex3f( CITY_HALF, y - halfRoad, 0.0f);
        glVertex3f( CITY_HALF, y + halfRoad, 0.0f);
        glVertex3f(-CITY_HALF, y + halfRoad, 0.0f);
        glEnd();
    }

    for (float x : roadPositions) {
        glBegin(GL_QUADS);
        glVertex3f(x - halfRoad, -CITY_HALF, 0.002f);
        glVertex3f(x + halfRoad, -CITY_HALF, 0.002f);
        glVertex3f(x + halfRoad,  CITY_HALF, 0.002f);
        glVertex3f(x - halfRoad,  CITY_HALF, 0.002f);
        glEnd();
    }

    glColor3f(0.95f, 0.9f, 0.3f);
    float dash = 0.8f, gap = 0.5f, markHalf = 0.05f;
    for (float y : roadPositions) {
        for (float x = -CITY_HALF; x < CITY_HALF; x += dash + gap) {
            glBegin(GL_QUADS);
            glVertex3f(x, y - markHalf, 0.003f);
            glVertex3f(std::min(x + dash, CITY_HALF), y - markHalf, 0.003f);
            glVertex3f(std::min(x + dash, CITY_HALF), y + markHalf, 0.003f);
            glVertex3f(x, y + markHalf, 0.003f);
            glEnd();
        }
    }
    for (float x : roadPositions) {
        for (float y = -CITY_HALF; y < CITY_HALF; y += dash + gap) {
            glBegin(GL_QUADS);
            glVertex3f(x - markHalf, y, 0.003f);
            glVertex3f(x + markHalf, y, 0.003f);
            glVertex3f(x + markHalf, std::min(y + dash, CITY_HALF), 0.003f);
            glVertex3f(x - markHalf, std::min(y + dash, CITY_HALF), 0.003f);
            glEnd();
        }
    }
}

static void drawBuildingShape(const Building& b) {
    glPushMatrix();
    glTranslatef(b.x, b.y, b.h * 0.5f);
    glColor3f(b.r, b.g, b.b);

    switch (b.type % 3) {
        case 0:
            box(b.w, b.d, b.h);
            break;
        case 1:
            box(b.w, b.d, b.h * 0.8f);
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, b.h * 0.7f);
            box(b.w * 0.65f, b.d * 0.65f, b.h * 0.35f);
            glPopMatrix();
            break;
        case 2:
            box(b.w * 0.6f, b.d, b.h * 0.7f);
            glPushMatrix();
            glTranslatef(0.0f, 0.0f, b.h * 0.35f);
            box(b.w, b.d * 0.6f, b.h * 0.7f);
            glPopMatrix();
            break;
    }

    glPopMatrix();
}

void drawBuildings() {
    for (const auto& b : buildings) {
        drawBuildingShape(b);
    }
}

void initRoadPositions() {
    roadPositions.clear();
    for (int i = 0; i < ROAD_COUNT; ++i) {
        float coord = (i - (ROAD_COUNT - 1) * 0.5f) * CELL_SIZE;
        roadPositions.push_back(coord);
    }
}

void initBuildings() {
    buildings.clear();
    int added = 0;
    for (int ix = 0; ix < ROAD_COUNT - 1 && added < 30; ++ix) {
        for (int iy = 0; iy < ROAD_COUNT - 1 && added < 30; ++iy) {
            if ((ix + iy) % 2 == 0 || (ix * 3 + iy) % 4 == 0) {
                Building b{};
                b.x = (roadPositions[ix] + roadPositions[ix + 1]) * 0.5f;
                b.y = (roadPositions[iy] + roadPositions[iy + 1]) * 0.5f;
                b.w = 0.8f + 0.15f * ((ix + 2 * iy) % 3);
                b.d = 0.8f + 0.12f * ((2 * ix + iy) % 3);
                b.h = 0.9f + 0.3f * ((ix + iy) % 4 + 1);
                b.r = 0.25f + 0.05f * (ix % 4);
                b.g = 0.35f + 0.04f * (iy % 5);
                b.b = 0.45f + 0.03f * ((ix + iy) % 6);
                b.type = (ix + iy) % 3;
                buildings.push_back(b);
                ++added;
            }
        }
    }
}
