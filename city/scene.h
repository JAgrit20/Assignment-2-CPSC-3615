#pragma once

#include <vector>

// Constants
extern const float PI;
extern const int ROAD_COUNT;       // 10 x 10 grid of roads
extern const float CELL_SIZE;      // distance between parallel roads
extern const float ROAD_WIDTH;     // each road is wider than the car
extern const float CITY_HALF;      // half-size of the city extent

extern const float CAR_STEP;
extern const float CAR_HALF_W;
extern const float CAR_HALF_L;
extern const float WHEEL_RADIUS;

extern const float GREEN_TIME;
extern const float YELLOW_TIME;
extern const float RED_TIME;

// Types
struct Building {
    float x, y;      // center on ground plane
    float w, d, h;   // width (x), depth (y), height (z)
    float r, g, b;   // color
    int type;        // shape variation
};

enum class LightState { Green, Yellow, Red };

struct TrafficLight {
    float x, y;
    float height;
    float orientation; // degrees around vertical axis
    LightState state;
    float timer;
};

// Global scene data
extern std::vector<float> roadPositions;
extern std::vector<Building> buildings;
extern std::vector<TrafficLight> lights;

// Car state
extern float carX, carY;
extern float carHeading;
extern int headingIndex; // 0:+Y, 1:+X, 2:-Y, 3:-X
extern float carScale;
extern float wheelAngle;

// View state
extern int viewMode;
extern int windowW, windowH;

// Helpers
float degToRad(float deg);
float nearestRoad(float v);
bool insideCity(float x, float y);
bool collidesWithBuildings(float x, float y);
bool collidesWithLights(float x, float y);
float wheelDeltaForDistance(float dist);
void box(float sx, float sy, float sz);
