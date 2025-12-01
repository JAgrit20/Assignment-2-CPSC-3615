#include "camera.h"
#include "scene.h"
#include <GL/glut.h>
#include <cmath>

void applyView() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    float aspect = static_cast<float>(windowW) / static_cast<float>(windowH ? windowH : 1);
    gluPerspective(60.0f, aspect, 0.1f, 200.0f);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float rad = degToRad(carHeading);
    float forwardX = std::sin(rad);
    float forwardY = std::cos(rad);
    float rightX = std::cos(rad);
    float rightY = -std::sin(rad);

    switch (viewMode) {
        case 1: { // default behind view
            float eyeX = carX - forwardX * 3.2f - rightX * 1.0f;
            float eyeY = carY - forwardY * 3.2f - rightY * 1.0f;
            gluLookAt(eyeX, eyeY, 2.4f, carX, carY, 0.4f, 0.0f, 0.0f, 1.0f);
            break;
        }
        case 2: { // overhead
            gluLookAt(carX, carY, 8.0f, carX, carY, 0.0f, 0.0f, 1.0f, 0.0f);
            break;
        }
        case 3: { // side
            float eyeX = carX + rightX * 3.0f;
            float eyeY = carY + rightY * 3.0f;
            gluLookAt(eyeX, eyeY, 1.8f, carX, carY, 0.35f, 0.0f, 0.0f, 1.0f);
            break;
        }
        case 4: { // driver
            float eyeX = carX + forwardX * 0.4f;
            float eyeY = carY + forwardY * 0.4f;
            float centerX = carX + forwardX * 4.0f;
            float centerY = carY + forwardY * 4.0f;
            gluLookAt(eyeX, eyeY, 0.35f, centerX, centerY, 0.25f, 0.0f, 0.0f, 1.0f);
            break;
        }
    }
}
