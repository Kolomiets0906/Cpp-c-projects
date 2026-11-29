#include <stdio.h>
#include <glut.h>
#include <stdlib.h>
#include <math.h>
#include "PIC.H"
#define WIDTH 256
#define HEIGHT 256
FILTER Filters[] = {
  { "Copy", {{0, 0, 0}, {0, 1, 0}, {0, 0, 0}}, 1, 0},
  { "Negate", {{0, 0, 0}, {0, -1, 0}, {0, 0, 0}}, 1, 255},
  { "Blur Box", {{1, 1, 1}, {1, 1, 1}, {1, 1, 1}}, 9, 0},
  { "Small Blur box", {{0, 1, 0}, {1, 1, 1}, {0, 1, 0}}, 5, 0},
  { "Gauss Blur", {{1, 2, 1}, {2, 4, 2}, {1, 2, 1}}, 16, 0},
  { "Hi-pass big", {{-1, -1, -1}, {-1, 9, -1}, {-1, -1, -1}}, 1, 0},
  { "Hi-pass small", {{0, -1, 0}, {-1, 5, -1}, {0, -1, 0}}, 1, 0},
  { "Laplass big", {{-1, -1, -1}, {-1, 8, -1}, {-1, -1, -1}}, 1, 128},
  { "Laplass small", {{0, -1, 0}, {-1, 4, -1}, {0, -1, 0}}, 1, 128},
  { "Embossing small NW", {{-1, 0, 0}, {0, 1, 0}, {0, 0, 0}}, 1, 128},
  { "Embossing big NW", {{-1, -1, -1},
                          {-1, 2, 1}, 
                          {-1, 1, 1}}, 1, 128},
  { "Embossing big NE", {{-1, -1, -1}, 
                         {1, 2, -1}, 
                          {1, 1, -1}}, 1, 128},
  { "Embossing big E", {{1, -1, -1},
                       {1, 2, -1},
                       {1, -1, -1}}, 1, 128},
  { "Embossing big SE", {{1, 1, -1},
                         {1, 2, -1}, 
                         {-1, -1, -1}}, 1, 128}
};
  
#define N_FILTERS (sizeof(Filters) / sizeof(Filters[0]))
int NumOfFilters = N_FILTERS;

void PicFilter( PIC *PDest, PIC *PSrc, FILTER *F )
{
  int i, j, x, y, c, sum;
  int out;
  for( y = 0; y < PSrc->H; y++ )
  {
    for( x = 0; x < PSrc->W; x++ )
    { 
      for( c = 0; c < 3 ; c++ )
      { 
        sum = 0;
        for( j = 0; j <= 2 ; j++ ) 
        { 
          for( i = 0; i <= 2; i++ )
          { 
            
            sum += F->A[j][i] * PicGet(PSrc, x - 1 + i, y - 1 + j, c);
           }
        }
            PDest->Pixels[y * PDest->W + x][c] = Clamp(sum / F->Frac + F->Bias, 0, 255);
         
      
    }
  }
}
}


        
        
      
    
  


