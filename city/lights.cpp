#include "lights.h"
#include "scene.h"
#include <GL/glut.h>

static LightState nextState(LightState s) {
    if (s == LightState::Green) return LightState::Yellow;
    if (s == LightState::Yellow) return LightState::Red;
    return LightState::Green;
}

static float stateDuration(LightState s) {
    switch (s) {
        case LightState::Green: return GREEN_TIME;
        case LightState::Yellow: return YELLOW_TIME;
        case LightState::Red: return RED_TIME;
    }
    return GREEN_TIME;
}

static void drawTrafficLight(const TrafficLight& l) {
    glPushMatrix();
    glTranslatef(l.x, l.y, 0.0f);
    glRotatef(l.orientation, 0.0f, 0.0f, 1.0f);

    // Pole
    glColor3f(0.2f, 0.2f, 0.22f);
    box(0.10f, 0.10f, l.height);

    // Head
    glTranslatef(0.0f, 0.0f, l.height + 0.10f);
    glColor3f(0.12f, 0.12f, 0.12f);
    box(0.22f, 0.16f, 0.20f);

    auto bulb = [](float r, float g, float b, float offset) {
        glColor3f(r, g, b);
        glPushMatrix();
        glTranslatef(0.0f, offset, 0.0f);
        glutSolidSphere(0.06f, 16, 16);
        glPopMatrix();
    };

    bool redOn = l.state == LightState::Red;
    bool yellowOn = l.state == LightState::Yellow;
    bool greenOn = l.state == LightState::Green;

    bulb(redOn ? 0.9f : 0.25f, redOn ? 0.2f : 0.15f, 0.2f, 0.05f);
    bulb(yellowOn ? 0.95f : 0.25f, yellowOn ? 0.8f : 0.15f, 0.2f, 0.0f);
    bulb(greenOn ? 0.2f : 0.15f, greenOn ? 0.85f : 0.25f, greenOn ? 0.2f : 0.15f, -0.05f);

    glPopMatrix();
}

void drawTrafficLights() {
    for (const auto& l : lights) {
        drawTrafficLight(l);
    }
}

void initLights() {
    lights.clear();

    // Place lights at 4 nearby intersections around the city center for visibility
    int centers[] = {4, 5};
    float cornerOffset = ROAD_WIDTH * 0.6f;

    for (int cx : centers) {
        for (int cy : centers) {
            // Two lights per intersection, facing diagonally to the crossroads
            TrafficLight l1{};
            l1.x = roadPositions[cx] - cornerOffset;
            l1.y = roadPositions[cy] + cornerOffset;
            l1.height = 1.4f;
            l1.orientation = 45.0f;
            l1.state = LightState::Green;
            l1.timer = 0.0f;
            lights.push_back(l1);

            TrafficLight l2{};
            l2.x = roadPositions[cx] + cornerOffset;
            l2.y = roadPositions[cy] - cornerOffset;
            l2.height = 1.4f;
            l2.orientation = -135.0f;
            l2.state = LightState::Red;
            l2.timer = 0.0f;
            lights.push_back(l2);
        }
    }
}

void updateLights(float dt) {
    for (auto& l : lights) {
        l.timer += dt;
        if (l.timer >= stateDuration(l.state)) {
            l.timer = 0.0f;
            l.state = nextState(l.state);
        }
    }
}
