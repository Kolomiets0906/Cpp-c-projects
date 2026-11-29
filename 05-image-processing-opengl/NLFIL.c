#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "PIC.H"
#define WIDTH 256
#define HEIGHT 256

 void Swap( byte *A, byte *B )
{
  byte tmp = *A;
  *A = *B;
  *B = tmp;
}

 int Partition( byte *Array, int low, int high)
 {
   byte p = Array[low];
   int i = low;
   int j = high;
   while ( i < j )
   {
     while ( Array[i] <= p && i <= high - 1 )
     {
       i++;
     }
     while ( Array[j] > p && j >= low + 1 )
     {
       j--;
     }
     if ( i < j )
     {
       Swap(&Array[i], &Array[j]);
     }
   }
   Swap( &Array[low], &Array[j] );
   return j;
 }



  void QuickSort( byte *Array, int low, int high )
 {
   int MiddleIndex;
   if ( low >= high )
   {
     return;
   }
   MiddleIndex = Partition( Array, low, high );
   QuickSort( Array, low, MiddleIndex - 1 );
   QuickSort( Array, MiddleIndex + 1, high );
  }

   
void MainQuickSort( byte *Array, int ArrayLength)
 {
   QuickSort( Array, 0, ArrayLength - 1);
 }

void PicFilterRoberts( PIC *PDest, PIC *PSrc, double alpha )
{
  int x, y, c, A, B, C, D;
  int out;
  for( y = 0; y < PSrc->H; y++ )
  {
    for( x = 0; x < PSrc->W; x++ )
    { 
      for( c = 0; c < 3 ; c++ )
      { 
       A = PicGet( PSrc, x, y, c );
       B = PicGet( PSrc, x + 1, y, c );
       C = PicGet( PSrc, x, y + 1, c );
       D = PicGet( PSrc, x + 1, y + 1, c );
      out = alpha * ( abs(A - D) + abs(B - C));
      if (out > 255) 
        out = 255;
       PDest->Pixels[y * PDest->W + x][c] = out;
      }
    }
  }
}

void PicFilterSobel( PIC *PDest, PIC *PSrc, double alpha )
{
  int x, y, c, A, B, C, D, E, F, G, H, f, g;
  byte out;
  for( y = 0; y < PSrc->H; y++ )
  {
    for( x = 0; x < PSrc->W; x++ )
    { 
      for( c = 0; c < 3 ; c++ )
      { 
       A = PicGet( PSrc, x - 1, y - 1, c );
       B = PicGet( PSrc, x, y - 1, c );
       C = PicGet( PSrc, x + 1, y - 1, c );
       D = PicGet( PSrc, x - 1, y, c );
       E = PicGet( PSrc, x + 1, y, c );
       F = PicGet( PSrc, x - 1, y + 1, c );
       G = PicGet( PSrc, x, y + 1, c );
       H = PicGet( PSrc, x + 1, y + 1, c );
       f = ( A + 2 * B + C ) - ( F + 2 * G + H );
       g = ( A + 2 * D + F ) - ( C + 2 * E + H );
       /*out = alpha * floor(sqrt( f * f + g * g ));
       if (out > 255) 
        out = 255;
        */
       PDest->Pixels[y * PDest->W + x][c] = Clamp( alpha * sqrt( f * f + g * g ), 0, 255 );
      }
    }
  }
}


void PicFilterMedian( PIC *PDest, PIC *PSrc, int N )
{
  int k, x, c, i, j, y;
  byte *A;
  if (( A = malloc(N * N)) == NULL)
    return;
  
  for( y = 0; y < PSrc->H; y++ )
  {
    for( x = 0; x < PSrc->W; x++ )
    { 
      for( c = 0; c < 3 ; c++ )
      {
        k = 0;
        for ( i = 0; i < N; i++ )
          for ( j = 0; j < N; j++ )
            A[k++] = PicGet( PSrc, x - N / 2 + j, y - N / 2 + i, c );
        MainQuickSort( A, N * N);
        PDest->Pixels[y * PDest->W + x][c] = A[N * N / 2];

      }
    }
  }
    free(A);
}