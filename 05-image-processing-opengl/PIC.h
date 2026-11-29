typedef unsigned char byte;
typedef byte RGB[3];
typedef struct
{
  int W, H;
  RGB *Pixels;
} PIC;

/* Global pictures (defined in T27DPIC.c) */
extern PIC p1, p2;

typedef struct
{
  char *Name;
  int A[3][3], Frac, Bias;
} FILTER;

extern FILTER Filters[];
extern int NumOfFilters;

int PicLoad( PIC *P, char *filename );
void PicDraw( PIC *P, int X0, int Y0 );
int PicGet( PIC *P, int X, int Y, int C );
int PicCreate( PIC *P, int NewW, int NewH );
void PicFree( PIC *P );
void PutPixel( int x, int y, int R, int G, int B );
void keyboard( unsigned char key, int x, int y );
int PicSave( PIC *P, char *filename );
void LutApply( PIC *PicDest, PIC *PicSrc, byte *LUT );
void LUTSetCopy( byte *LUT );
void LUTSetNegative( byte *LUT );
int Clamp( int X, int A, int B );
void LUTSetBrightness( byte *LUT, int Di );
void LUTSetContrast( byte *LUT, int A, int B );
void LUTSetGamma( byte *LUT, double Gamma );
void LUTSetPoster( byte *LUT, int levels );
void LUTSetAutoContrast( byte *LUT, PIC *P );
void PicFilter( PIC *PDest, PIC *PSrc, FILTER *F );
void PicFilterRoberts( PIC *PDest, PIC *PSrc, double alpha );
void PicFilterSobel( PIC *PDest, PIC *PSrc, double alpha );
void Swap( byte *A, byte *B );
int Partition( byte *Array, int low, int high );
void QuickSort( byte *Array, int low, int high );
void MainQuickSort( byte *Array, int ArrayLength );
void PicFilterMedian( PIC *PDest, PIC *PSrc, int N );
