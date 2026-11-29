/* Debug memory allocation support */ 
#ifndef NDEBUG 
# define _CRTDBG_MAP_ALLOC
# include <crtdbg.h> 
# define SetDbgMemHooks() \
  _CrtSetDbgFlag(_CRTDBG_LEAK_CHECK_DF | _CRTDBG_CHECK_ALWAYS_DF | \
  _CRTDBG_ALLOC_MEM_DF | _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG))
static class __Dummy 
{ 
public: 
  /* Class constructor */
  __Dummy( void ) 
  { 
    SetDbgMemHooks(); 
  } /* End of '__Dummy' constructor */
} __oops;

#endif /* _DEBUG */ 

#ifdef _DEBUG 
# ifdef _CRTDBG_MAP_ALLOC 
# define new new(_NORMAL_BLOCK, __FILE__, __LINE__) 
# endif /* _CRTDBG_MAP_ALLOC */ 
#endif /* _DEBUG */
#include "iofbit.h"

struct huf
{
  int Freq[256];

  void CountFreq( std::fstream &f )
  {
    for ( int i = 0; i < 256; i++)
      Freq[i] = 0;
    unsigned char ch;
    while (!f.eof())
    {
      f.read((char *)&ch, 1);
      if (f.gcount() == 0)
        break;
      Freq[ch]++;
    }
  }

  void Stat( const std::string &Filename )
  {
    std::fstream f(Filename, std::ios::in | std::ios::binary);
    if (!f.is_open())
      return;
    CountFreq(f);
    for (int i = 0; i < 256; i++)
    std::cout << (i < 32 ? '.' : (char)i) << "\t" << Freq[i] << std::endl;
    f.close();
  }

  struct node
  {
    int Freq;
    unsigned char Ch;
    node *Left, *Right;
    node( unsigned char NewCh, int NewFreq, node *L = nullptr, node *R = nullptr ) :
    Ch(NewCh), Freq(NewFreq), Left(L), Right(R)
  {
  }
  ~node( void )
  {
    delete Left;
    delete Right;
  }
  };
  node *Nodes[256];
  int NodesSize = 0;

  void Place( char Ch, int Freq, node *Left, node *Right )
  {
    if (NodesSize >= 255)
      return;
    int j = NodesSize - 1;
    while ( j>= 0 && Nodes[j]->Freq < Freq )
      Nodes[j + 1] = Nodes[j], j--;
    Nodes[j + 1] = new node(Ch, Freq, Left, Right);
    NodesSize++;
  }
  
 void BuildForest()
 {
   for (int i = 0; i < 256; i++)
     if (Freq[i] > 0)
       Place(i, Freq[i], nullptr, nullptr);
 }

 void CollapseForest()
 {
   while (NodesSize > 1)
   {
     node *Last = Nodes[NodesSize - 1];
     node *Prelast = Nodes[NodesSize - 2];
     Nodes[NodesSize - 1] = nullptr;
     Nodes[NodesSize - 2] = nullptr;
     NodesSize -= 2;
     Place(' ', Last->Freq + Prelast->Freq, Prelast, Last);
   }
 }

 struct code
 {
   int Code[47], len;
 }NewCodes[256], CurCode;

 void BuildNewCodes( node *T )
 {
   if (T == nullptr)
     return;
   if (T->Left == nullptr)
   {
     NewCodes[T->Ch] = CurCode;
     return;
   }
   CurCode.Code[CurCode.len] = 0;
   CurCode.len++;
   BuildNewCodes(T->Left);
   CurCode.len--;

   CurCode.Code[CurCode.len] = 1;
   CurCode.len++;
   BuildNewCodes(T->Right);
   CurCode.len--;
 }

 void BuildNewCodes( void )
 {
   CurCode.len = 0;
   for (code &c : NewCodes)
     c.len = 0;
   BuildNewCodes(Nodes[0]);
 }

 double GetCompRatio( void )
 {
   int total = Nodes[0]->Freq * 8;
   int compress = 0;
   for (int ch = 0; ch < 256; ch++)
     compress+= Freq[ch] * NewCodes[ch].len;
   return (double)total / compress;
 }
 
 void Compress( const std::string &OutFilename, const std::string &InFilename )
 {
    std::fstream fin(InFilename, std::ios::in | std::ios::binary);
    std::fstream fout(OutFilename, std::ios::out | std::ios::binary);

   CountFreq(fin);
   BuildForest();
   CollapseForest();
   BuildNewCodes();

   fin.close();
   fin.open(InFilename, std::ios::in | std::ios::binary);

   fout.write((char *)Freq, 256 * 4);

   ofbit ofb(fout);

   unsigned char ch;
   while (!fin.eof())
   {
     fin.read((char *)&ch, 1);
     if (fin.gcount() == 0)
       break;

     for ( int i = 0; i < NewCodes[ch].len; i++)
       ofb.WriteBit(NewCodes[ch].Code[i]);
   }
   ofb.WriteBitClose();
   fout.close();
   fin.close();
   //node *T = nullptr;
 }
 
 
 void Decompress( const std::string &OutFilename, const std::string &InFilename )
 {
   std::fstream fin(InFilename, std::ios::in | std::ios::binary);
   std::fstream fout(OutFilename, std::ios::out | std::ios::binary);

   fin.read((char *)Freq, 256 * 4);
    BuildForest();
    CollapseForest();

    ifbit ifb(fin);
    node *T = Nodes[0];
    int n = T->Freq;
    while (n > 0)
      if (T->Right == nullptr)
      {
        fout.write((const char *)&T->Ch, 1);
        T = Nodes[0];
        n--;
      }
      else 
        if (ifb.ReadBit() == 1)
          T = T->Right;
        else
          T = T->Left;
   fout.close();
   fin.close();
 }

 void showCodes( void )
 {
   for (int i = 0; i < 256; i++)
   {
     if (NewCodes[i].len != 0)
     {
       std::cout << (char)i << ' ';
       for(int j = 0; j < NewCodes[i].len; j++)
         std::cout << NewCodes[i].Code[j];
         std::cout << std::endl;
     }
     }
 }
  huf( void )
  {
    for ( int i = 0; i < NodesSize; i++ )
      Nodes[i] = nullptr;
  }
  ~huf( void )
  {
    for ( int i = 0; i < NodesSize; i++ )
      delete Nodes[i];
  }
};
