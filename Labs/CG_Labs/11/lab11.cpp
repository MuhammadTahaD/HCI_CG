#include <GL/glut.h>
#include <iostream>
#include <vector>
#include <cmath>
#include <algorithm>

using namespace std;

// Window dimensions
const int WIDTH = 900;
const int HEIGHT = 650;

// Structure for 2D points
struct Point {
    float x, y;
};

// --------------------------------------------------
// MIDPOINT CIRCLE ALGORITHM
// --------------------------------------------------

void plot8Points(int xc, int yc, int x, int y) {
    glBegin(GL_POINTS);

    glVertex2i(xc + x, yc + y);
    glVertex2i(xc - x, yc + y);
    glVertex2i(xc + x, yc - y);
    glVertex2i(xc - x, yc - y);

    glVertex2i(xc + y, yc + x);
    glVertex2i(xc - y, yc + x);
    glVertex2i(xc + y, yc - x);
    glVertex2i(xc - y, yc - x);

    glEnd();
}

void midpointCircle(int xc, int yc, int radius) {
    int x = 0;
    int y = radius;
    int p = 1 - radius;

    plot8Points(xc, yc, x, y);

    while (x < y) {
        x++;

        if (p < 0) {
            p += 2 * x + 1;
        }
        else {
            y--;
            p += 2 * (x - y) + 1;
        }

        plot8Points(xc, yc, x, y);
    }
}

// --------------------------------------------------
// POLYGON FILLING USING SCANLINE ALGORITHM
// --------------------------------------------------

void fillPolygon(vector<Point> vertices, float r, float g, float b,
                 bool scanlineColors = false) {

    float ymin = vertices[0].y;
    float ymax = vertices[0].y;

    for (int i = 1; i < vertices.size(); i++) {
        ymin = min(ymin, vertices[i].y);
        ymax = max(ymax, vertices[i].y);
    }

    glBegin(GL_LINES);

    for (int y = (int)ymin; y <= (int)ymax; y++) {

        vector<float> intersections;

        for (int i = 0; i < vertices.size(); i++) {

            Point p1 = vertices[i];
            Point p2 = vertices[(i + 1) % vertices.size()];

            if ((p1.y <= y && p2.y > y) ||
                (p2.y <= y && p1.y > y)) {

                float x = p1.x +
                    (y - p1.y) * (p2.x - p1.x) /
                    (p2.y - p1.y);

                intersections.push_back(x);
            }
        }

        sort(intersections.begin(), intersections.end());

        if (scanlineColors) {
            glColor3f(
                0.5f + 0.5f * sin(y * 0.05f),
                0.5f + 0.5f * sin(y * 0.04f + 2),
                0.5f + 0.5f * sin(y * 0.03f + 4)
            );
        }
        else {
            glColor3f(r, g, b);
        }

        for (int i = 0; i + 1 < intersections.size(); i += 2) {
            glVertex2f(intersections[i], y);
            glVertex2f(intersections[i + 1], y);
        }
    }

    glEnd();
}

// --------------------------------------------------
// TEXT LABELS
// --------------------------------------------------

void drawText(float x, float y, const char* text) {
    glColor3f(1, 1, 1);
    glRasterPos2f(x, y);

    for (int i = 0; text[i] != '\0'; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
    }
}

// --------------------------------------------------
// TASK 4: HOUSE USING TRIANGLES
// --------------------------------------------------

void drawHouse() {

    // House body split into two triangles
    fillPolygon({
        {80, 80}, {230, 80}, {230, 220}
    }, 0.2, 0.6, 0.9);

    fillPolygon({
        {80, 80}, {230, 220}, {80, 220}
    }, 0.2, 0.6, 0.9);

    // Roof split into two triangles
    fillPolygon({
        {55, 220}, {155, 330}, {155, 220}
    }, 0.9, 0.2, 0.2);

    fillPolygon({
        {155, 220}, {155, 330}, {255, 220}
    }, 0.9, 0.2, 0.2);

    // Door
    fillPolygon({
        {130, 80}, {180, 80}, {180, 160}, {130, 160}
    }, 0.5, 0.3, 0.1);

    // Window
    fillPolygon({
        {90, 155}, {120, 155}, {120, 185}, {90, 185}
    }, 1.0, 1.0, 0.2);
}

// --------------------------------------------------
// TASK 6: FIVE-POINT STAR USING FIVE TRIANGLES
// --------------------------------------------------

void drawStar() {

    const float PI = 3.14159265f;

    float cx = 650;
    float cy = 160;

    float outerRadius = 120;
    float innerRadius = 48;

    float colors[5][3] = {
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.5, 1.0},
        {1.0, 0.5, 0.0},
        {0.8, 0.0, 1.0}
    };

    for (int i = 0; i < 5; i++) {

        float angle = (-90 + i * 72) * PI / 180.0f;

        float leftAngle = angle - (36 * PI / 180.0f);
        float rightAngle = angle + (36 * PI / 180.0f);

        Point tip = {
            cx + outerRadius * cos(angle),
            cy + outerRadius * sin(angle)
        };

        Point left = {
            cx + innerRadius * cos(leftAngle),
            cy + innerRadius * sin(leftAngle)
        };

        Point right = {
            cx + innerRadius * cos(rightAngle),
            cy + innerRadius * sin(rightAngle)
        };

        fillPolygon({
            tip, left, right
        }, colors[i][0], colors[i][1], colors[i][2]);
    }
}

// --------------------------------------------------
// DISPLAY FUNCTION
// --------------------------------------------------

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    // TASK 1: Fixed center and radius circle
    glColor3f(0, 1, 0);
    midpointCircle(100, 500, 55);

    drawText(35, 420, "Task 1: Fixed Circle");

    // TASK 2: Multiple circles with different radii/colors

    glColor3f(1, 0, 0);
    midpointCircle(280, 500, 35);

    glColor3f(0, 0.5, 1);
    midpointCircle(380, 500, 55);

    glColor3f(1, 1, 0);
    midpointCircle(510, 500, 75);

    drawText(280, 390, "Task 2: Multiple Circles");

    // TASK 3: Five concentric circles

    int cx = 750;
    int cy = 500;

    float colors[5][3] = {
        {1, 0, 0},
        {0, 1, 0},
        {0, 0, 1},
        {1, 1, 0},
        {1, 0, 1}
    };

    for (int i = 0; i < 5; i++) {
        glColor3f(colors[i][0], colors[i][1], colors[i][2]);
        midpointCircle(cx, cy, 90 - i * 15);
    }

    drawText(675, 390, "Task 3: Concentric Circles");

    // TASK 4: House using filled triangles

    drawHouse();
    drawText(100, 40, "Task 4: Polygon Filling - House");

    // TASK 5: Different colors for scanlines

    fillPolygon({
        {350, 80}, {520, 80}, {520, 260}, {350, 260}
    }, 0, 0, 0, true);

    drawText(350, 40, "Task 5: Colored Scanlines");

    // TASK 6: Colored five-point star

    drawStar();
    drawText(580, 20, "Task 6: Five-Triangle Star");

    glFlush();
    glutSwapBuffers();
}

// --------------------------------------------------
// MAIN FUNCTION
// --------------------------------------------------

void init() {

    glClearColor(0.05, 0.05, 0.05, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, WIDTH, 0, HEIGHT);

    glPointSize(2);
}

int main(int argc, char** argv) {

    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DOUBLE);

    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Computer Graphics Lab 11");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}