
#include <GL/glut.h>
#include <iostream>
using namespace std;

const int WIDTH = 800;
const int HEIGHT = 600;

int currentTask = 1;

// Draw a basic triangle
void drawTriangle() {
    glBegin(GL_TRIANGLES);

    glVertex2f(0, 45);
    glVertex2f(-35, -30);
    glVertex2f(35, -30);

    glEnd();
}

// Draw text on screen
void drawText(float x, float y, const char* text) {
    glColor3f(1, 1, 1);
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, text[i]);
    }
}

// Draw triangle with translation
void translatedTriangle(float x, float y,
                        const char* label) {

    glPushMatrix();

    glTranslatef(x, y, 0);

    glColor3f(0.2, 0.8, 1.0);
    drawTriangle();

    glPopMatrix();

    drawText(x - 45, y - 65, label);
}

// TASK 1: TRANSLATION
void task1() {

    drawText(-380, 270, "TASK 1: TRANSLATION");

    translatedTriangle(-300, 200, "Menu");
    translatedTriangle(300, -200, "Play Button");
    translatedTriangle(0, 0, "Logo");
    translatedTriangle(-300, 0, "Back Arrow");
    translatedTriangle(0, 110, "Notification");
}

// TASK 2: SCALING
void task2() {

    drawText(-380, 270, "TASK 2: SCALING");

    // Large triangle
    glPushMatrix();
    glTranslatef(-240, 0, 0);
    glScalef(2.0, 2.0, 1.0);
    glColor3f(1, 0, 0);
    drawTriangle();
    glPopMatrix();

    drawText(-280, -110, "Large Button");

    // Small triangle
    glPushMatrix();
    glTranslatef(-80, 0, 0);
    glScalef(0.5, 0.5, 1.0);
    glColor3f(0, 1, 0);
    drawTriangle();
    glPopMatrix();

    drawText(-120, -80, "Mini Icon");

    // Wide triangle
    glPushMatrix();
    glTranslatef(100, 0, 0);
    glScalef(2.0, 1.0, 1.0);
    glColor3f(0, 0.5, 1);
    drawTriangle();
    glPopMatrix();

    drawText(60, -110, "Wide Arrow");

    // Tall triangle
    glPushMatrix();
    glTranslatef(280, 0, 0);
    glScalef(1.0, 2.0, 1.0);
    glColor3f(1, 1, 0);
    drawTriangle();
    glPopMatrix();

    drawText(240, -110, "Tall Pointer");
}

// TASK 3: ROTATION
void task3() {

    drawText(-380, 270, "TASK 3: ROTATION");

    float angles[4] = {30, 45, 90, 180};

    const char* labels[4] = {
        "30 Degrees",
        "45 Degrees",
        "90 Degrees",
        "180 Degrees"
    };

    float positions[4] = {
        -270, -90, 90, 270
    };

    for (int i = 0; i < 4; i++) {

        glPushMatrix();

        glTranslatef(positions[i], 0, 0);

        glRotatef(angles[i], 0, 0, 1);

        glColor3f(0.2, 0.8, 1.0);
        drawTriangle();

        glPopMatrix();

        drawText(positions[i] - 40, -100, labels[i]);
    }
}

// TASK 4: COMBINED TRANSFORMATIONS
void task4() {

    drawText(-380, 270, "TASK 4: COMBINED TRANSFORMATIONS");

    // First triangle: make it thinner
    glPushMatrix();

    glTranslatef(-100, 0, 0);
    glScalef(0.5, 1.0, 1.0);

    glColor3f(0, 1, 0);
    drawTriangle();

    glPopMatrix();

    // Second triangle: rotate 180 degrees
    glPushMatrix();

    glTranslatef(100, 0, 0);
    glRotatef(180, 0, 0, 1);

    glColor3f(1, 0, 0);
    drawTriangle();

    glPopMatrix();

    drawText(-180, -100, "Original Order");

    // Demonstrate changing transformation order
    // Scale first, then translate
    glPushMatrix();

    glScalef(1.5, 1.0, 1.0);
    glTranslatef(180, 100, 0);

    glColor3f(0, 0.5, 1);
    drawTriangle();

    glPopMatrix();

    // Translate first, then scale
    glPushMatrix();

    glTranslatef(180, -100, 0);
    glScalef(1.5, 1.0, 1.0);

    glColor3f(1, 1, 0);
    drawTriangle();

    glPopMatrix();

    drawText(130, 170, "Scale then Translate");
    drawText(130, -170, "Translate then Scale");
}

// DISPLAY FUNCTION
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    if (currentTask == 1)
        task1();

    else if (currentTask == 2)
        task2();

    else if (currentTask == 3)
        task3();

    else if (currentTask == 4)
        task4();

    drawText(-380, -280,
        "Press 1-4 to switch tasks | ESC to exit");

    glutSwapBuffers();
}

// KEYBOARD FUNCTION
void keyboard(unsigned char key, int x, int y) {

    if (key == 27) {
        exit(0);
    }

    if (key >= '1' && key <= '4') {
        currentTask = key - '0';
        glutPostRedisplay();
    }
}

// INITIALIZATION
void init() {

    glClearColor(0.08, 0.08, 0.08, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-400, 400, -300, 300);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// MAIN FUNCTION
int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Computer Graphics Lab 12");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();

    return 0;
}
