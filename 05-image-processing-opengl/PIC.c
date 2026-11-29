#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "PIC.H"

int PicCreate( PIC *P, int NewWidth, int NewHeight )
{
  P->Pixels = malloc(NewWidth * NewHeight * sizeof(RGB));
  if (P->Pixels != NULL)
  {
    P->W = NewWidth;
    P->H = NewHeight;
    return 1;
  }
  return 0;
}

/* File format: 2 bytes width, 2 bytes height, then W * H pixels (3 bytes each) */
int PicLoad( PIC *P, char *filename )
{
  unsigned short width = 0, height = 0;
  FILE *file = fopen(filename, "rb");

  if (file == NULL)
    return 0;

  if (fread(&width, 2, 1, file) != 1 || fread(&height, 2, 1, file) != 1)
  {
    fclose(file);
    return 0;
  }
  if (!PicCreate(P, width, height))
  {
    fclose(file);
    return 0;
  }
  if (fread(P->Pixels, sizeof(RGB), width * height, file) != (size_t)width * height)
  {
    PicFree(P);
    fclose(file);
    return 0;
  }
  fclose(file);
  return 1;
}

int PicSave( PIC *P, char *filename )
{
  unsigned short width = (unsigned short)P->W, height = (unsigned short)P->H;
  FILE *file = fopen(filename, "wb");

  if (file == NULL)
  {
    printf("Error: cannot open file \"%s\" for writing\n", filename);
    return 0;
  }
  fwrite(&width, 2, 1, file);
  fwrite(&height, 2, 1, file);
  fwrite(P->Pixels, sizeof(RGB), P->W * P->H, file);
  fclose(file);
  return 1;
}

void PicDraw( PIC *P, int X0, int Y0 )
{
  int x, y;

  for (y = 0; y < P->H; y++)
    for (x = 0; x < P->W; x++)
      PutPixel(X0 + x, Y0 + y,
        P->Pixels[x + y * P->W][2],
        P->Pixels[x + y * P->W][1],
        P->Pixels[x + y * P->W][0]);
}

int PicGet( PIC *P, int X, int Y, int C )
{
  X = (X + P->W) % P->W;
  Y = (Y + P->H) % P->H;
  return P->Pixels[X + Y * P->W][C];
}

void PicFree( PIC *P )
{
  if (P->Pixels != NULL)
    free(P->Pixels);
  P->W = P->H = 0;
  P->Pixels = NULL;
}
