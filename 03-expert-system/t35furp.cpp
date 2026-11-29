/* Kolomiets Milana, 10-3, 10.10.2025 */
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include <conio.h>
#include "furp.h"

  

void main( void )
{
  int run = 1;
  tree ExSys;
  std::string inputfile = "bagcok";

  while (run) 
  {
    printf( "\n"
      "0 - exit\n"
      "1 - Session \n"
      "2 - Draw tree\n"
      "3 - save\n" 
      "4 - load\n" );

     switch (_getch()) 
    {
    case '0':
      run = 0;
      break;
    case '1':
     ExSys.Session();
      break;
    case '2':
     ExSys.DrawTree();
     break;
    case '3':
      ExSys.SaveTree(inputfile);
      break;
    case '4':
      ExSys.LoadTree(inputfile);
      break;

}
  }
}