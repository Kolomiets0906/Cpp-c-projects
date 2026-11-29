#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "PIC.H"
#define WIDTH 256
#define HEIGHT 256

void LutApply( PIC *PicDest, PIC *PicSrc, byte *LUT)
{
  int x,y,c;
  for (y = 0; y < PicDest->H; y++)
    for (x = 0; x < PicDest->W; x++)
      for (c = 0; c < 3; c++)
        PicDest->Pixels[x + y * PicDest->W][c] = LUT[PicSrc->Pixels[x + y * PicSrc->W][c]];
}

void LUTSetCopy(byte *LUT)
{
  int i;
  for (i = 0; i < 256; i++)
    LUT[i] = i;
}

void LUTSetNegative(byte *LUT)
{
  int i;
  for (i = 0; i < 256; i++)
    LUT[i] = 255 - i;
}

int Clamp(int X, int A, int B)
{
  if (X < A)
    return A;
  if (X > B)
    return B;
  return X;
}

void LUTSetBrightness(byte *LUT, int Di)
{
  int i;
  for(i = 0; i < 256; i++)
    LUT[i] = Clamp(i + Di, 0, 255);
}

void LUTSetContrast(byte *LUT, int A, int B)
{
  int i;
  for (i = 0; i < 256; i++)
    LUT[i] = Clamp(255 * (i - A) / (B - A), 0, 255);
}

void LUTSetGamma(byte *LUT, double Gamma)
{
   int i;
  for (i = 0; i < 256; i++)
    LUT[i] = (byte)(255.0 * pow(i/ 255.0, 1.0/ Gamma));
}

void LUTSetPoster( byte *LUT, int levels)
{
  int i;
  int idx;

  double step = 255.0 / (levels - 1);
  if (levels < 2)
  {
  for (i = 0; i < 256; i++)
    {
      LUT[i] = i; 
    }
  return;
}
  for (i = 0; i < 256; i++)
  {
   idx = (int)floor((i / 255.0) * (levels - 1) + 0.5);
   LUT[i] = (byte)floor(idx * step);
  }
}


void LUTSetAutoContrast( byte *LUT, PIC *P )
{
  int A = 255, B = 0;
  int val = 0;
  int x, y, c;
   for (y = 0; y < P->H; y++)
   {
      for (x = 0; x < P->W; x++)
      {
        for (c = 0; c < 3; c++)
        {
          val = P->Pixels[y * P->W + x][c];
          if (val < A )
            A = val;
          if (val > B)
            B = val;
        }
      }
   }
   LUTSetContrast(LUT, A, B);
}
