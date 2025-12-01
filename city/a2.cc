#include <GL/glut.h>
#include <cstdlib>

#include "camera.h"
#include "car.h"
#include "city.h"
#include "lights.h"
#include "scene.h"

// GLUT callbacks
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    applyView();
    drawGround();
    drawRoadStrips();
    drawBuildings();
    drawTrafficLights();
    drawCar();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    windowW = w;
    windowH = h ? h : 1;
    glViewport(0, 0, windowW, windowH);
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'w' || key == 'W') carScale *= 1.05f;
    if (key == 's' || key == 'S') carScale /= 1.05f;
    if (key == 'r' || key == 'R') {
        carX = nearestRoad(0.0f);
        carY = nearestRoad(0.0f);
        carHeading = 0.0f;
        headingIndex = 0;
    }
    glutPostRedisplay();
}

void special(int key, int, int) {
    switch (key) {
        case GLUT_KEY_UP:    tryMove(CAR_STEP); break;
        case GLUT_KEY_DOWN:  tryMove(-CAR_STEP); break;
        case GLUT_KEY_LEFT:  turn(-90.0f); break;
        case GLUT_KEY_RIGHT: turn(90.0f); break;
        case GLUT_KEY_F1:    viewMode = 1; break;
        case GLUT_KEY_F2:    viewMode = 2; break;
        case GLUT_KEY_F3:    viewMode = 3; break;
        case GLUT_KEY_F4:    viewMode = 4; break;
    }
    glutPostRedisplay();
}

void timer(int) {
    updateLights(0.033f);
    glutPostRedisplay();
    glutTimerFunc(33, timer, 0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowW, windowH);
    glutCreateWindow("City Drive");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.06f, 0.08f, 1.0f);

    initRoadPositions();
    initBuildings();
    initLights();
    snapToIntersection();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);
    glutTimerFunc(33, timer, 0);

    glutMainLoop();
    return 0;
}
