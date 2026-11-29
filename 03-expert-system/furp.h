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


#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>

struct tree
{
  struct node
  {
    std::string Text;
    node *No, *Yes;
    node( const std::string &NewText, node *NewN = nullptr, node *NewY = nullptr ) :
      Text(NewText), No(NewN), Yes(NewY)
    {
    }
    ~node( void )
    {
      delete No;
      delete Yes;
    }
  } *Root;
  
   void Session( void )
{
    node **T = &Root;
 
   
    if (*T == nullptr)
    {
        Root = new node("Piggy");
  }
     

  while (true)
  {
      std::cout << (*T)->Text << "?";
      unsigned char key = _getch();
      std::cout << (key == 'Y' || key == 'y' ? " Yes\n" : " No\n");
      if ((*T)->Yes != nullptr)
          key == 'Y' || key == 'y' ? (T = &(*T)->Yes) : (T = &(*T)->No);
      else
      {
          if (key != 'Y' && key != 'y')
          {
              std::string Ans, Qst;
              std::cout << "enter a new definition";
              std::getline(std::cin, Qst);
              std::cout << "enter the right answer";
              std::getline(std::cin, Ans);
              *T = new node(Qst, *T, new node(Ans));
          }
          else
              return;


      }

  }

}

   tree(void) : Root(nullptr)
   {
   }
   ~tree(void)
   {
       delete Root;
   }
   void Clear(void)
   {
       delete Root;
       Root = nullptr;
   }

 /* Prints the tree turned on its side: "Yes" branch on top, "No" branch below,
    every level is shifted by 3 spaces */
 void DrawTree( node *T, int Level )
 {
   if (T != nullptr)
   {
     DrawTree(T->Yes, Level + 1);
     std::cout << std::string(Level * 3, ' ') << T->Text << std::endl;
     DrawTree(T->No, Level + 1);
   }
 }
 void DrawTree( void )
 {
   DrawTree(Root, 0);
 }

   static void SaveTreeRec( std::fstream &F, node *T )
   {
     if ( T == nullptr )
       return;

     uint16_t len = uint16_t(T->Text.length());
     F.write((const char *)&len, 2);
     F.write(T->Text.c_str(), len);

     char has_left_branch = T->No != nullptr;
     char has_right_branch = T->Yes != nullptr;
     F.write(&has_left_branch, 1);
     F.write(&has_right_branch, 1);

     SaveTreeRec(F, T->No);
     SaveTreeRec(F, T->Yes);
   }

  bool SaveTree( const std::string &FileName )
  {
    std::fstream F(FileName, std::ios::out | std::ios::binary);
    if (!F.is_open())
      return false;

    SaveTreeRec(F, Root);

    F.close();
    return true;
  }

  static void LoadTreeRec( std::fstream &F, node **T )
   {
     uint16_t len;
     F.read((char *)&len, 2);
     if (F.gcount() < 2)
       return;
     std::string txt(len, ' ');
     F.read(&txt[0], len);

     char has_left_branch;
     char has_right_branch;
     F.read(&has_left_branch, 1);
     F.read(&has_right_branch, 1);

     *T = new node(txt);

     if (has_left_branch)
       LoadTreeRec(F, &(*T)->No);
     if (has_right_branch)
       LoadTreeRec(F, &(*T)->Yes);
   }

   int LoadTree( const std::string &FileName )
  {
    std::fstream F(FileName, std::ios::in | std::ios::binary);
    if (!F.is_open())
      return false;

    Clear();
    LoadTreeRec(F, &Root);

    F.close();
    return true;
  }
  
};
