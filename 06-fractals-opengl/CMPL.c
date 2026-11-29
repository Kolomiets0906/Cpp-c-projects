/* Kolomiets Milana, 9-3, group A */
#include <math.h>
#include "CMPL.H"

CMPL Set( double A, double B )
{
  CMPL tmp;
  tmp.Re = A;
  tmp.Im = B;
  return tmp;
}

CMPL Add( CMPL A, CMPL B)
{
  CMPL number;
  number.Re = A.Re + B.Re;
  number.Im = A.Im + B.Im;
  return number;
}

CMPL Mul( CMPL A, CMPL B)
{
  CMPL number = Set(A.Re * B.Re - A.Im * B.Im, A.Re * B.Im + A.Im * B.Re);
  return number;
}

double Abs( CMPL A )
{
  return sqrt(A.Re * A.Re + A.Im * A.Im);
}
