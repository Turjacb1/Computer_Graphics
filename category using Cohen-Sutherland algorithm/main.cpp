
#include <GL/glut.h>
#include <iostream>

using namespace std;


const int MAX_LINES = 100;


float xmin, ymin, xmax, ymax;


struct Line {
    float x1, y1, x2, y2;
    int code1, code2;
    int result;
};


Line lines[MAX_LINES];

int n;


const int INSIDE = 0;
const int TOP    = 8;
const int BOTTOM = 4;
const int RIGHT  = 2;
const int LEFT   = 1;


int computeCode(float x, float y)
{
    int code = INSIDE;

    if (y > ymax)
        code |= TOP;

    if (y < ymin)
        code |= BOTTOM;

    if (x > xmax)
        code |= RIGHT;

    if (x < xmin)
        code |= LEFT;

    return code;
}


int classifyLine(int a, int b)
{
    if (a == 0 && b == 0) {
        cout << "Line is visible" << endl;
        return 0;
    }
    else if ((a & b) == 0) {
        cout << "Line is clipping candidate" << endl;
        return 1;
    }
    else {
        cout << "Line is not visible" << endl;
        return 2;
    }
}


void drawAxes()
{
    glColor3f(0.5f, 0.5f, 0.5f);
    glLineWidth(1.0f);

    glBegin(GL_LINES);

        // X-axis
        glVertex2f(-400, 0);
        glVertex2f(400, 0);

        // Y-axis
        glVertex2f(0, -300);
        glVertex2f(0, 300);

    glEnd();
}


void drawClippingWindow()
{
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(2.0f);

    glBegin(GL_LINE_LOOP);

        glVertex2f(xmin, ymin);
        glVertex2f(xmax, ymin);
        glVertex2f(xmax, ymax);
        glVertex2f(xmin, ymax);

    glEnd();
}


void drawLines()
{
    for (int i = 0; i < n; i++) {


        if (lines[i].result == 0)
            glColor3f(0.0f, 0.7f, 0.0f);


        else if (lines[i].result == 1)
            glColor3f(1.0f, 0.5f, 0.0f);


        else
            glColor3f(1.0f, 0.0f, 0.0f);

        glLineWidth(2.0f);

        glBegin(GL_LINES);

            glVertex2f(lines[i].x1, lines[i].y1);
            glVertex2f(lines[i].x2, lines[i].y2);

        glEnd();
    }
}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT);


    drawAxes();


    drawClippingWindow();


    drawLines();

    glFlush();
}


void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-400, 400, -300, 300);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


int main(int argc, char** argv)
{

    cout << "Enter lower left corner coordinate:" << endl;

    cout << "Enter xmin: ";
    cin >> xmin;

    cout << "Enter ymin: ";
    cin >> ymin;

    cout << "Enter upper right corner coordinate:" << endl;

    cout << "Enter xmax: ";
    cin >> xmax;

    cout << "Enter ymax: ";
    cin >> ymax;


    if (!cin || xmin >= xmax || ymin >= ymax || xmin < -400 || xmax > 400 || ymin < -300 || ymax > 300) {

        cout << "Invalid clipping window!" << endl;
        return 1;
    }


    cout << "Enter number of lines: ";
    cin >> n;

    if (!cin || n < 1 || n > MAX_LINES) {
        cout << "Invalid number of lines!" << endl;
        return 1;
    }


    for (int i = 0; i < n; i++) {

        cout << "\nLine " << i + 1 << endl;

        cout << "Enter starting point x coordinate: ";
        cin >> lines[i].x1;

        cout << "Enter starting point y coordinate: ";
        cin >> lines[i].y1;

        cout << "Enter ending point x coordinate: ";
        cin >> lines[i].x2;

        cout << "Enter ending point y coordinate: ";
        cin >> lines[i].y2;

        if (!cin) {
            cout << "Invalid line input!" << endl;
            return 1;
        }


        lines[i].code1 = computeCode(lines[i].x1, lines[i].y1);

        lines[i].code2 = computeCode(lines[i].x2, lines[i].y2);

        cout << "First endpoint code: "<< lines[i].code1 << endl;

        cout << "Second endpoint code: "<< lines[i].code2 << endl;


        lines[i].result = classifyLine(lines[i].code1, lines[i].code2);
    }


    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(800, 600);
    glutInitWindowPosition(100, 100);

    glutCreateWindow("Cohen-Sutherland Line Classification");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
