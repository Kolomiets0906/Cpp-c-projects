/* Kolomiets Milana, 10-3*/
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <string>
#include "huf.h"

int main()
{
  huf hf;
  const char* inname = "orwell.txt";
  const char* outname = "Orwell.huf";
  const char* somename = "orwell.res";
  const char* inname2 = "a.txt";
  /*hf.Stat(fname);
  hf.BuildForest();
  hf.CollapseForest();
  hf.BuildNewCodes();
  double ratio = hf.GetCompRatio(); 
  std::cout << "Compress rating: " << ratio << std::endl; */
  hf.Compress(outname, inname2);
  double ratio = hf.GetCompRatio(); 
  std::cout << "Compress rating: " << ratio << std::endl;
  hf.Decompress(somename, outname);
  hf.showCodes();
}