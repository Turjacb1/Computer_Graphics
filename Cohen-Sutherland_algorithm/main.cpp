

#include <windows.h>
#include <GL/glut.h>
#include <iostream>
#include <cmath>

using namespace std;


const float X_MIN = 100;
const float Y_MIN = 100;
const float X_MAX = 400;
const float Y_MAX = 300;


float xStart = 50, yStart = 150;
float xEnd = 450, yEnd = 350;


const int INSIDE = 0;  // 0000
const int LEFT   = 1;  // 0001
const int RIGHT  = 2;  // 0010
const int BOTTOM = 4;  // 0100
const int TOP    = 8;  // 1000



int computeCode(float x, float y)
{
    int code = INSIDE;

    if (x < X_MIN)
        code |= LEFT;

    else if (x > X_MAX)
        code |= RIGHT;

    if (y < Y_MIN)
        code |= BOTTOM;

    else if (y > Y_MAX)
        code |= TOP;

    return code;
}



bool cohenSutherlandClip(float &x1, float &y1, float &x2, float &y2)
{
    int code1 = computeCode(x1, y1);
    int code2 = computeCode(x2, y2);

    bool accept = false;

    while (true)
    {

        if ((code1 | code2) == 0)
        {
            accept = true;
            break;
        }


        else if (code1 & code2)
        {
            break;
        }


        else
        {
            int codeOut;
            float x, y;


            if (code1 != 0)
                codeOut = code1;
            else
                codeOut = code2;


            if (codeOut & TOP)
            {
                x = x1 + (x2 - x1) * (Y_MAX - y1) / (y2 - y1);

                y = Y_MAX;
            }
            else if (codeOut & BOTTOM)
            {
                x = x1 + (x2 - x1) * (Y_MIN - y1) / (y2 - y1);

                y = Y_MIN;
            }
            else if (codeOut & RIGHT)
            {
                y = y1 + (y2 - y1) *(X_MAX - x1) / (x2 - x1);

                x = X_MAX;
            }
            else if (codeOut & LEFT)
            {
                y = y1 + (y2 - y1) * (X_MIN - x1) / (x2 - x1);

                x = X_MIN;
            }


            if (codeOut == code1)
            {
                x1 = x;
                y1 = y;

                code1 = computeCode(x1, y1);
            }
            else
            {
                x2 = x;
                y2 = y;

                code2 = computeCode(x2, y2);
            }
        }
    }

    return accept;
}



void drawLine(float x1, float y1,
              float x2, float y2)
{
    glBegin(GL_LINES);

        glVertex2f(x1, y1);
        glVertex2f(x2, y2);

    glEnd();
}



void display()
{
    glClear(GL_COLOR_BUFFER_BIT);


    glColor3f(1.0, 1.0, 1.0);

    glLineWidth(2.0);

    glBegin(GL_LINE_LOOP);

        glVertex2f(X_MIN, Y_MIN);
        glVertex2f(X_MAX, Y_MIN);
        glVertex2f(X_MAX, Y_MAX);
        glVertex2f(X_MIN, Y_MAX);

    glEnd();



    glColor3f(1.0, 0.0, 0.0);

    glLineWidth(2.0);

    drawLine(xStart, yStart, xEnd, yEnd);



    float cx1 = xStart;
    float cy1 = yStart;

    float cx2 = xEnd;
    float cy2 = yEnd;



    if (cohenSutherlandClip(cx1, cy1, cx2, cy2))
    {

        glColor3f(0.0, 1.0, 0.0);

        glLineWidth(4.0);

        drawLine(cx1, cy1, cx2, cy2);
    }

    glFlush();
}



void init()
{
    glClearColor(0.0, 0.0, 0.0, 1.0);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, 500, 0, 400);
}



int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(600, 500);

    glutInitWindowPosition(100, 100);

    glutCreateWindow("Cohen-Sutherland Line Clipping");

    init();

    glutDisplayFunc(display);

    glutMainLoop();

    return 0;
}
