
#include <iostream>
#include <vector>
#include <cstdlib>
#include <GL/glut.h>

using namespace std;

// Structure to store a line's endpoints and color
struct Segment {
    int x1, y1, x2, y2;
    float r, g, b;
};

// Store all line segments
vector<Segment> lines;

// Add a line to the vector
void addLine(int x1, int y1, int x2, int y2,
             float r, float g, float b) {

    lines.push_back({x1, y1, x2, y2, r, g, b});
}

// Generalized Bresenham Line Drawing Algorithm
void bresenham(int x1, int y1, int x2, int y2) {

    int dx = abs(x2 - x1);
    int dy = abs(y2 - y1);

    int sx = (x1 < x2) ? 1 : -1;
    int sy = (y1 < y2) ? 1 : -1;

    int error = dx - dy;

    while (true) {

        // Plot the current pixel
        glVertex2i(x1, y1);

        // Stop when endpoint is reached
        if (x1 == x2 && y1 == y2) {
            break;
        }

        int e2 = 2 * error;

        if (e2 > -dy) {
            error -= dy;
            x1 += sx;
        }

        if (e2 < dx) {
            error += dx;
            y1 += sy;
        }
    }
}

// Draw coordinate grid
void drawGrid() {

    glColor3f(0.88f, 0.88f, 0.88f);

    glBegin(GL_LINES);

    for (int x = 0; x <= 800; x += 50) {
        glVertex2i(x, 0);
        glVertex2i(x, 600);
    }

    for (int y = 0; y <= 600; y += 50) {
        glVertex2i(0, y);
        glVertex2i(800, y);
    }

    glEnd();

    // Coordinate axes
    glColor3f(0.3f, 0.3f, 0.3f);

    glBegin(GL_LINES);

    glVertex2i(400, 0);
    glVertex2i(400, 600);

    glVertex2i(0, 300);
    glVertex2i(800, 300);

    glEnd();
}

// Draw text on screen
void drawText(int x, int y, const char* text) {

    glColor3f(0.1f, 0.1f, 0.1f);

    glRasterPos2i(x, y);

    while (*text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *text);
        text++;
    }
}

// Main display function
void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    drawGrid();

    // Draw all stored line segments
    for (const Segment& line : lines) {

        glColor3f(line.r, line.g, line.b);

        glPointSize(4.0f);

        glBegin(GL_POINTS);

        bresenham(
            line.x1, line.y1,
            line.x2, line.y2
        );

        glEnd();
    }

    drawText(20, 570, "Lab 10 - Bresenham Line Drawing");

    glutSwapBuffers();
}

// Task 1: Draw user-input line
void task1() {

    int x1, y1, x2, y2;

    cout << "\n--- TASK 1: USER INPUT LINE ---\n";

    cout << "Enter starting X: ";
    cin >> x1;

    cout << "Enter starting Y: ";
    cin >> y1;

    cout << "Enter ending X: ";
    cin >> x2;

    cout << "Enter ending Y: ";
    cin >> y2;

    addLine(x1, y1, x2, y2, 1.0f, 0.0f, 0.0f);
}

// Task 2: Draw first alphabet (T)
void task2() {

    cout << "\n--- TASK 2: DRAW LETTER T ---\n";

    // Horizontal line
    addLine(100, 450, 300, 450,
            0.0f, 0.0f, 1.0f);

    // Vertical line
    addLine(200, 450, 200, 250,
            0.0f, 0.0f, 1.0f);
}

// Task 3: Draw a closed triangle
void task3() {

    cout << "\n--- TASK 3: DRAW TRIANGLE ---\n";

    // Triangle vertices
    int points[4][2] = {
        {500, 400},
        {400, 150},
        {700, 150},
        {500, 400}
    };

    // Draw each side using Bresenham
    for (int i = 0; i < 3; i++) {

        addLine(
            points[i][0],
            points[i][1],
            points[i + 1][0],
            points[i + 1][1],
            0.0f, 0.7f, 0.0f
        );
    }
}

// Initialize OpenGL
void init() {

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, 800, 0, 600);

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();
}

int main(int argc, char** argv) {

    int choice;

    cout << "=================================\n";
    cout << "  LAB 10 - COMPUTER GRAPHICS\n";
    cout << "  BRESENHAM LINE ALGORITHM\n";
    cout << "=================================\n";

    cout << "\n1. Draw line using user input";
    cout << "\n2. Draw first alphabet (T)";
    cout << "\n3. Draw closed triangle";
    cout << "\n4. Demonstrate all three tasks";

    cout << "\n\nEnter your choice: ";
    cin >> choice;

    switch (choice) {

        case 1:
            task1();
            break;

        case 2:
            task2();
            break;

        case 3:
            task3();
            break;

        case 4:
            task1();
            task2();
            task3();
            break;

        default:
            cout << "Invalid choice!\n";
            return 0;
    }

    // Initialize GLUT
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE | GLUT_RGB
    );

    glutInitWindowSize(800, 600);

    glutInitWindowPosition(100, 100);

    glutCreateWindow(
        "Lab 10 - Bresenham Algorithm"
    );

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
