#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "PIC.H"
#define WIDTH 256
#define HEIGHT 256

PIC p1, p2;

void PutPixel( int x, int y, int R, int G, int B )
{
  glColor3ub(R, G, B);
  glBegin(GL_POINTS);
  glVertex2i(x, y);
  glEnd();
}

void Display( void )
{
  glClear(GL_COLOR_BUFFER_BIT);
  PicDraw(&p2, 0, 0);
  glFlush();
}

void keyboard( unsigned char key, int x, int y )
{
  if (key == 27)
  {
    exit(0);
  }
  if (key == 'i')
  {
    glutPostRedisplay();
  }
}

int main( int argc, char **argv )
{
  if (PicLoad(&p1, "P26.G24"))
  {
    PicDraw(&p1, 0, 0);
    if (PicCreate(&p2, p1.W, p1.H))
    {
      byte L1[256];
  /* LUTSetNegative(L1);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);

   LUTSetContrast(L1, -50, 305);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);

   LUTSetAutoContrast(L1, &p1);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);

   LUTSetBrightness(L1, -30);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);

   LUTSetGamma(L1, 0.5);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);

   LUTSetPoster(L1, 5);
   LutApply(&p2, &p1, L1);
   PicDraw(&p2, p1.W, 0);
   */
      //PicFilter(&p2, &p1, &Filters[4]);
      //PicFilterRoberts(&p2, &p1, 4.7);
      PicFilterSobel(&p2, &p1, 1.3);
      //PicFilterMedian(&p2, &p1, 11);
      PicDraw(&p2, p1.W, 0);

      glutInit(&argc, argv);
      glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
      glutInitWindowSize(640, 480);
      glutInitWindowPosition(0, 0);
      glutCreateWindow("Image processing");
      gluOrtho2D(0, 640, 480, 0);
      glutDisplayFunc(Display);
      glutKeyboardFunc(keyboard);
      /* the result goes to a separate file, so the source P26.G24 is never overwritten */
      PicSave(&p2, "P26_out.g24");
      glutMainLoop();
      PicFree(&p2);
    }
    PicFree(&p1);
  }
  return 0;
}
