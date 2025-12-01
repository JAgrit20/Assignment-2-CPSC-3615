#include "scene.h"
#include <GL/glut.h>
#include <cmath>

// Constants
const float PI = 3.14159265f;
const int ROAD_COUNT = 10;
const float CELL_SIZE = 2.0f;
const float ROAD_WIDTH = 0.8f;
const float CITY_HALF = ((ROAD_COUNT - 1) * CELL_SIZE) * 0.5f;

const float CAR_STEP = 0.25f;
const float CAR_HALF_W = 0.35f;
const float CAR_HALF_L = 0.45f;
const float WHEEL_RADIUS = 0.06f;

const float GREEN_TIME = 4.0f;
const float YELLOW_TIME = 1.5f;
const float RED_TIME = 4.0f;

// Global scene data
std::vector<float> roadPositions;
std::vector<Building> buildings;
std::vector<TrafficLight> lights;

// Car state
float carX = 0.0f, carY = 0.0f;
float carHeading = 0.0f;
int headingIndex = 0;
float carScale = 1.0f;
float wheelAngle = 0.0f;

// View state
int viewMode = 1;
int windowW = 900, windowH = 900;

// Helpers
float degToRad(float deg) { return deg * PI / 180.0f; }

float nearestRoad(float v) {
    float best = roadPositions.empty() ? 0.0f : roadPositions.front();
    float bestDist = std::abs(v - best);
    for (float r : roadPositions) {
        float d = std::abs(v - r);
        if (d < bestDist) {
            best = r;
            bestDist = d;
        }
    }
    return best;
}

bool insideCity(float x, float y) {
    float limit = CITY_HALF;
    return x > -limit && x < limit && y > -limit && y < limit;
}

bool collidesWithBuildings(float x, float y) {
    for (const auto& b : buildings) {
        float dx = std::abs(x - b.x);
        float dy = std::abs(y - b.y);
        if (dx < (b.w * 0.5f + CAR_HALF_W) && dy < (b.d * 0.5f + CAR_HALF_L)) {
            return true;
        }
    }
    return false;
}

bool collidesWithLights(float x, float y) {
    const float lightFootprint = 0.2f;
    for (const auto& l : lights) {
        float dx = std::abs(x - l.x);
        float dy = std::abs(y - l.y);
        if (dx < (lightFootprint + CAR_HALF_W * 0.5f) &&
            dy < (lightFootprint + CAR_HALF_L * 0.5f)) {
            return true;
        }
    }
    return false;
}

float wheelDeltaForDistance(float dist) {
    float circumference = 2.0f * PI * WHEEL_RADIUS;
    return (dist / circumference) * 360.0f;
}

void box(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}
