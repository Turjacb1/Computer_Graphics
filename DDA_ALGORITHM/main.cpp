#include <stdio.h>
#include <math.h>
#include <GL/gl.h>
#include <GL/glut.h>

float x1_val, y1_val, x2_val, y2_val;

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    float dx = x2_val - x1_val;
    float dy = y2_val - y1_val;
    float steps;

    if (fabs(dx) > fabs(dy)) {
        steps = fabs(dx);
    } else {
        steps = fabs(dy);
    }


    float xInc = dx / steps;
    float yInc = dy / steps;

    float x = x1_val;
    float y = y1_val;

    glColor3f(0.0, 1.0, 1.0);
    glPointSize(4.0);
    glBegin(GL_POINTS);

    for (int k = 0; k <= steps; k++) {

        glVertex3f(round(x) / 100.0, round(y) / 100.0, 0.0);
        printf("Point %d: (%.2f, %.2f)\n", k, round(x), round(y));

        x += xInc;
        y += yInc;
    }

    glEnd();
    glFlush();
}

void init(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, 1.0, 0.0, 1.0, -1.0, 1.0);
}

int main(int argc, char** argv) {
    printf("Enter coordinates between 0 and 100 (e.g., 10 20):\n");
    printf("Enter value of X1: ");
    scanf("%f", &x1_val);
    printf("Enter value of Y1: ");
    scanf("%f", &y1_val);
    printf("Enter value of X2: ");
    scanf("%f", &x2_val);
    printf("Enter value of Y2: ");
    scanf("%f", &y2_val);

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("DDA Line Drawing");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
