#ifndef _qust_h_
#define _qust_h_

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





class error : public std::exception
{
public:
  error( const char *ErrorMessage ) : std::exception(ErrorMessage)
  {
  }
};

template<typename type>

class list
{
private:
  class entry
  {
  public:
    type Data;
    entry *Next;
    entry( const type &NewData, entry *NewNext = nullptr ) :
      Data(NewData), Next(NewNext)
    {
    }
  } *Head, *Tail;

public:
  

  void Display( void ) const
{
  if ( isEmpty() )
    std::cout << "empty list" << std::endl;
  else
  {
    entry* CurElement = Head;
    while (CurElement != nullptr)
    {
      std::cout << CurElement->Data << " ";
      CurElement = CurElement->Next;
    }
    std::cout << std::endl;
  }
  }

  void Clear()
  {
    if (!isEmpty())
    {
      entry *CurrentElement = Head;
    while ( CurrentElement !=  nullptr )
    {
      entry *next = CurrentElement->Next;
      delete CurrentElement;
      CurrentElement = next;
  }
    }
  }

  bool isEmpty( void ) const
  {
    return Head == nullptr;
  }

   void AddBack(const type &NewData)
   {
     entry *NewElement = new entry(NewData);
    if ( Head == nullptr )
    {
      Head = Tail = NewElement;
    }
   else
   {
      Tail->Next = NewElement, Tail = NewElement;     
    } 
   }

   void AddFront(const type &NewData)
   {
     entry *NewElement = new entry(NewData);
      if (Head == nullptr)
        Head = Tail = NewElement;
      else
      {
        entry *tmp = Head;
        Head = NewElement;
        Head->Next = tmp;
      }
   }

   bool DelFront(type *OldData = nullptr)
   {
        if (Head == nullptr)
            return false;
        if (OldData != nullptr)
        *OldData = Head->Data;
        entry* tmp = Head;
        Head = Head->Next;
        if (Head == nullptr)
          Tail = nullptr;
        delete tmp;
        return true;
    }

  
   
   list(const list<type> &NewList) : Head(nullptr), Tail(nullptr)
   {
       // entry* L = NewList.Head;
       // while (L != nullptr)
       // {
       //     AddBack(L->Data)
       //         L
       // }
   }

  

   list & operator=(const list<type> &NewList)
   {
     if (this == &NewList)
       return *this;

   }
  
    type& GetHead()
   {
     return Head->Data;
   }

  list( void ) : Head(nullptr), Tail(nullptr)
  {
  }

  ~list( void )
  {
    Clear();
  }

};

template<typename Type> 

class queue : public list<Type>
{
public:

  void Put( const Type &NewData )
  {
    list<Type>::AddBack(NewData);
  }
 
  bool Get( Type *OldData = nullptr )
  {
    return list<Type>::DelFront(OldData);
  }

  queue(void)
  {
  }

};

  template<typename Type>

  class stack : public list<Type>
  {
  public:
    void Push(const Type &NewData)
    {
     list<Type>::AddFront(NewData);
    }

    bool Pop(Type *OldData = nullptr)
    {
     return list<Type>::DelFront(OldData);
    }

    Type& GetTop()
    {
      return list<Type>::GetHead();
    }

  };
#endif 