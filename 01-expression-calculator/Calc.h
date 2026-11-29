#ifndef _Calc_h_
#define _Calc_h_
#include "qust.h"
#include "scanner.h"
#include <cmath>
#include <string>

class Calc
{
public:
  Scanner scan;
  queue<Token> Q1;
  stack<char> S2;

  int GetPrior( char Op )
  {
    switch(Op)
    {
    case '(':
      return -2;
    case ')':
      return -1;
    case '+':
    case '-':
      return 0;
    case '*':
    case '/':
    case '%':
      return 1;
    case '^':
      return 2;
    case '@':
      return 3;
    }
    throw error("urecognized operator" + Op);
    return -1;
  }

  void DropOpers( char Op )
  {
    while (!S2.isEmpty() && GetPrior(S2.GetTop()) >= GetPrior(Op))
    {
      char TopOp;
      S2.Pop(&TopOp);
      Q1.Put(TopOp);
    }
  }

  void Parser( void )
  {
    double x;
    enum
    {
      STATE_PREFIX, STATE_SUFFIX, STATE_DONE, STATE_END
    }state = STATE_PREFIX;

    while (state != STATE_END)
      switch (state)
      {
      case STATE_PREFIX:
        if (scan.IsEOTL)
          state = STATE_DONE;
        else if (scan.IsNum())
        {
          scan.ParseNum(&x);
          Q1.Put(x);
          state = STATE_SUFFIX;
        }
        else if (scan.IsOp('-'))
        {
          S2.Push('@');
          scan.ParseOp();
        }
        else if (scan.IsOp())
        {
          char Op;
          scan.ParseOp(&Op);
          if (Op != '(')
            DropOpers(Op);
          if (Op != ')')
            S2.Push(Op);
          else if (!S2.Pop(nullptr))
          {
            throw error("missing (");
          }
        }
        else 
          throw error("wait for number or )");
        break;
      case STATE_SUFFIX:
        if (scan.IsEOTL)
          state = STATE_DONE;
        else if (scan.IsOp())
        {
          char Op;
          scan.ParseOp(&Op);
          if (Op != '(')
            DropOpers(Op);
          if (Op != ')')
            S2.Push(Op);
          else if (!S2.Pop(nullptr))
          {
            throw error("missing (");
          }
          state = STATE_PREFIX;
        }
        else 
          throw error("wait for number or )");
        break;
      case STATE_DONE:
        DropOpers(')');
        if (!S2.isEmpty())
          throw error("missing )");
        state = STATE_END;
        break;
          }
        }
  

  void SetString(std::string &Str)
  {
    scan.ScanString(Str);
  }

  double Eval()
  {
    stack <double> st;
    double A, B, x;
    Token tk;

    while (Q1.Get(&tk))
      {
      if (tk.type == tk.NUM)
      st.Push(tk.value);
      else
      {
          if (tk.op != '@')
            if (!st.Pop(&B))
            {
              throw error("not enough values in stack");
            }
          if (!st.Pop(&A))
            throw error("not enough values in stack");
       switch(tk.op)
        {
        case '+':
          A += B;
          break;
          case '-':
          A -= B;
          break;
          case '*':
          A *= B;
          break;
          case '/':
            if (B == 0)
              throw error("division by zero");
          A /= B;
          break;
          case '%':
          if (B == 0)
            throw error("division by zero");
          A = fmod(A, B);
          break;
          case '^':
          A = pow(A, B);
          break;
          case '@':
            A = -A;
            break;
        }
       st.Push(A);
      }
    }
      double res;
      if (!st.Pop(&res))
        throw error("empty expression");
      if (!st.isEmpty())
        throw error("not enough operands");
      return res;
    }
  };

#endif
