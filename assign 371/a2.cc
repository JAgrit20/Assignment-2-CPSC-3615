#include <GL/glut.h>
#include <cstdlib>

float scaleAmt = 1.0f;
float rotX = 0.0f;
float rotY = 0.0f;
float rotZ = 0.0f;
float moveX = 0.0f;
float moveZ = 0.0f;


void box(float sx, float sy, float sz) {
    glPushMatrix();
    glScalef(sx, sy, sz);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawBody() {
    glColor3f(0.9f, 0.9f, 0.2f); //red color for the body
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.11f);
    box(0.6f, 0.9f, 0.22f);
    glPopMatrix();

    glColor3f(0.2f, 0.2f, 0.2f); //black color for the frame
    glPushMatrix();
    glTranslatef(0.0f, 0.48f, 0.10f);
    box(0.6f, 0.06f, 0.12f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, -0.48f, 0.10f);
    box(0.6f, 0.06f, 0.12f);
    glPopMatrix();

    glColor3f(0.9f, 0.9f, 0.5f); //yellow color for the windows
    glPushMatrix();
    glTranslatef(-0.18f, 0.47f, 0.18f);
    box(0.08f, 0.01f, 0.06f);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.18f, 0.47f, 0.18f);
    box(0.08f, 0.01f, 0.06f);
    glPopMatrix();
}

void drawFrame() {
    float t = 0.03f; //thickness of the frame
    float halfW = 0.55f * 0.5f; //half width of the frame
    float halfL = 0.60f * 0.5f; //half length of the frame
    float zBase = 0.22f; //base of the frame
    float zTop = 0.50f; //top of the frame

    glColor3f(0.15f, 0.15f, 0.18f); //gray color for the frame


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

void drawWindows() {
    float halfW = 0.55f * 0.5f;
    float halfL = 0.60f * 0.5f;
    float zBase = 0.22f + 0.03f;
    float zTop = 0.50f - 0.03f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.4f, 0.7f, 0.95f, 0.35f); //blue color for the windows with transparency

    float yF = halfL - 0.015f; //half length of the windows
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

void drawWheel() {
    glColor3f(0.1f, 0.1f, 0.1f); //black color for the wheel
    glPushMatrix();
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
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

void drawWheels() {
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
    drawBody();
    drawFrame();
    drawWindows();
    drawWheels();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(-1.0, -1.0, 2.0, 0.0, 0.0, 0.0, 0.0, 0.0, 1.0);

    glTranslatef(moveX, 0.0f, moveZ);
    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);
    glScalef(scaleAmt, scaleAmt, scaleAmt);

    drawCar();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    if (key == 27) std::exit(0);
    if (key == 'w' || key == 'W') scaleAmt *= 1.05f;
    if (key == 's' || key == 'S') scaleAmt /= 1.05f;
    if (key == 'x' || key == 'X') rotX += 0.5f;
    if (key == 'y' || key == 'Y') rotY += 0.5f;
    if (key == 'z' || key == 'Z') rotZ += 0.5f;
    glutPostRedisplay();
}

void special(int key, int, int) {
    float d = 0.05f;
    if (key == GLUT_KEY_LEFT) moveX -= d;
    if (key == GLUT_KEY_RIGHT) moveX += d;
    if (key == GLUT_KEY_UP) moveZ += d;
    if (key == GLUT_KEY_DOWN) moveZ -= d;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(900, 900);
    glutCreateWindow("a2");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.05f, 0.06f, 0.08f, 1.0f);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(special);

    glutMainLoop();
    return 0;
}
 
