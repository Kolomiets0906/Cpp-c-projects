/* Kolomiets Milana, 10-3, 10.09.2025 */
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include "qust.h"
#include "scanner.h"
#include "Calc.h"

void main()
{
  Calc clc;
  std::string Str;
  SetDbgMemHooks();
  //std::string Str = "2 + 3";
  std::getline(std::cin, Str);
  clc.SetString(Str);
  clc.scan.TokList.Display();
  clc.Parser();
  clc.Q1.Display();
  std::cout << "Result: " << clc.Eval() << std::endl;

  /*std::string Str;
  Scanner S;
  std::cout << "input the expression";
  std::getline(std::cin, Str);
  S.ScanString(Str);
  S.TokList.Display();
  */
}

