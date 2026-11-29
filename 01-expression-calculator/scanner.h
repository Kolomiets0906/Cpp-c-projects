/* Kolomiets Milana, 10-3, 10.09.2025 */
#ifndef _scanner_h_
#define _scanner_h_
#include "qust.h"


  class Token
{
    public:
    enum tok_type {
      NUM, OP
    }type;
    char op;
    double value;

  Token()
  {
  }

  Token(char NewOp) : type(OP), op(NewOp)
  {
  }
  Token(double NewNum) : type(NUM), value(NewNum)
  {
  }

  void Print(std::ostream &C = std::cout)
  {
    if (type == OP)
      C << "0: " << op;
    else if (type == NUM)
      C << "x: " << value;
    else 
      C << "<uknown token>";
  } 
};
  
  inline std::ostream & operator <<( std::ostream &C, Token &tok )
  {
    tok.Print(C);
    return C;
  }
 
  class Scanner
  {
  public:
     Token CurTok;
     bool IsEOTL = true;
     queue<Token> TokList;

     void NextTok( void )
     {
       if (IsEOTL)
         throw error("unexpected end of tokens");
       if (!TokList.Get(&CurTok))
         IsEOTL = true;
     }

    void ScanString( std::string &Str)
  {
    int i = 0;
    char substr;
    double num;
   while ( i < Str.size())
    {
      substr = Str[i];
      if (substr >= '0' && substr <= '9')
      {
        num = 0;
        while (i < Str.size() && Str[i] >= '0' && Str[i] <= '9')
        {
            num = 10 * num + (Str[i] - '0');
            i++;
          }
         substr = Str[i];
         if (substr == '.')
         {
           i++;
           double denum = 10;
           while (i < Str.size() && (Str[i] >= '0' && Str[i] <= '9'))
           {
             num+= (Str[i] - '0') / denum;
             denum *= 10;
             i++;
           }
         }
        Token tk(num);
        TokList.Put(tk);
        substr = Str[--i];

        }
      else if (substr == '+' ||substr == '-' ||substr == '/' ||substr == '^' ||substr == '*' ||substr == '%' || substr == ')' ||substr == '(' )
      {
        Token tk(substr);
        TokList.Put(tk);
      }
      
      else if (substr != ' ')
      {               
        throw error("error" + substr);
      }
      i++;
    }
    IsEOTL = false;
    NextTok();
    }
    
    bool IsOp( void )
    {
      return !IsEOTL && CurTok.type == Token::OP;
    }

    bool IsOp( char Op )
    {
      return IsOp() && CurTok.op == Op;
    }

    void ParseOp( void )
    {
      if(!IsOp())
        throw error("expected operator");
      NextTok();
    }

    void ParseOp( char Op )
    {
      if (!IsOp(Op))
        throw error("expected operator: " + Op);
      NextTok();
    }

    void ParseOp( char *Op )
    {
      if (!IsOp())
        throw error("expected operator");
      if (Op != nullptr)
        *Op = CurTok.op;
      NextTok();
    }

   bool IsNum( void )
   {
     return !IsEOTL && CurTok.type == Token::NUM;
   }

   void ParseNum( void )
   {
     if(!IsNum())
        throw error("expected operator");
      NextTok();
   }

   void ParseNum( double *x )
   {
     if (!IsNum())
        throw error("expected operator");
      if (x != nullptr)
        *x = CurTok.value;
      NextTok();
   }


};
  #endif
  