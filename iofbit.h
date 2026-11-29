#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>


struct ofbit
 {
   std::fstream &BitF;
   unsigned char Accum;
   int BitPos;
   ofbit( std:: fstream &F ) :
     BitF(F), Accum(0), BitPos(7)
   {
   }

   void WriteBit( int Bit )
   {
     Accum |= ( Bit << BitPos--);
       if (BitPos < 0)
         BitF.write((const char *)&Accum, 1), Accum = 0, BitPos = 7;
   }

   void WriteBitClose( void )
   {
     if (BitPos < 7)
       BitF.write((const char *)&Accum, 1);
   }
 };

struct ifbit
{
  std::fstream &BitF;
  unsigned char Accum;
  int BitPos;

  ifbit( std::fstream &F ) : BitF(F), Accum(0), BitPos(-1)
  {
  }

  int ReadBit( void )
  {
    if (BitPos < 0)
      BitF.read((char *)&Accum, 1), BitPos = 7;
    return (Accum >> BitPos--) & 1;
  }
};

