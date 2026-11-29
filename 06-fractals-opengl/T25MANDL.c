/* Kolomiets Milana, 9-3, group A */
#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "CMPL.H"

static int WIDTH = 800;
static int HEIGHT = 600;
static double X0 = -2.0, Xs = 2.0;
static double Y0 = -2.0, Ys = 2.0;
static CMPL C = { -0.777, 0.27777 };

/* Draw the Julia set (Julia != 0) or the Mandelbrot set (Julia == 0).
 * All points are sent between one glBegin/glEnd pair. */
static void DrawFractal( int Julia )
{
  int ix, iy, i;
  double a, b;
  CMPL c, z;
  float col;

  glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  glBegin(GL_POINTS);
  for (ix = 0; ix < WIDTH; ix++)
    for (iy = 0; iy < HEIGHT; iy++)
    {
      a = X0 + (Xs - X0) * (double)ix / (WIDTH - 1);
      b = Y0 + (Ys - Y0) * (double)iy / (HEIGHT - 1);
      if (Julia)
      {
        c = C;
        z = Set(a, b);
      }
      else
      {
        c = Set(a, b);
        z = Set(0, 0);
      }
      for (i = 0; i < 255; i++)
      {
        z = Add(Mul(z, z), c);
        if (Abs(z) > 2.0)
          break;
      }
      col = (float)i / 255.0f;
      glColor3f(col, col, col);
      glVertex2i(ix, iy);
    }
  glEnd();
  glFlush();
}

void displayJulia( void )
{
  DrawFractal(1);
}

void displayMandelbrot( void )
{
  DrawFractal(0);
}

void Reshape( int w, int h )
{
  WIDTH = w;
  HEIGHT = h;
  glViewport(0, 0, w, h);
  glMatrixMode(GL_PROJECTION);
  glLoadIdentity();
  gluOrtho2D(0, w, 0, h);
  glMatrixMode(GL_MODELVIEW);
}

/* Left button: zoom in, right button: zoom out (around the cursor) */
void Mouse( int Button, int State, int x, int y )
{
  double zoomFactor, a, b, NewWidthX, NewHeightY;

  if (State != GLUT_DOWN)
    return;
  if (Button == GLUT_LEFT_BUTTON)
    zoomFactor = 0.6;
  else if (Button == GLUT_RIGHT_BUTTON)
    zoomFactor = 1.25;
  else
    return;

  a = X0 + (Xs - X0) * (double)x / WIDTH;
  b = Y0 + (Ys - Y0) * (double)(HEIGHT - y) / HEIGHT;
  NewWidthX = (Xs - X0) * zoomFactor;
  NewHeightY = (Ys - Y0) * zoomFactor;
  X0 = a - NewWidthX / 2.0;
  Xs = a + NewWidthX / 2.0;
  Y0 = b - NewHeightY / 2.0;
  Ys = b + NewHeightY / 2.0;
  glutPostRedisplay();
}

int main( int argc, char **argv )
{
  glutInit(&argc, argv);
  glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
  glutInitWindowSize(WIDTH, HEIGHT);
  glutInitWindowPosition(100, 100);
  glutCreateWindow("Julia and Mandelbrot sets");
  /* glutDisplayFunc(displayMandelbrot); */
  glutDisplayFunc(displayJulia);
  glutMouseFunc(Mouse);
  glutReshapeFunc(Reshape);
  glutMainLoop();
  return 0;
}
