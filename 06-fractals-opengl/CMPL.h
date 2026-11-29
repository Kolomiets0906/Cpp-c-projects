typedef struct
{
  double Re, Im;
} CMPL;

CMPL Set( double A, double B );
CMPL Add( CMPL A, CMPL B);
CMPL Mul( CMPL A, CMPL B);
double Abs( CMPL A );
void displayMandelbrot(void);
void Reshape( int w, int h);
void Mouse( int Button, int State, int x, int y);