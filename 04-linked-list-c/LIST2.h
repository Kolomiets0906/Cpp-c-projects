#define MAX 100
typedef struct tagLIST LIST;
struct tagLIST
{
  char Str[MAX];
  LIST *Next, *Prev;
};
void DisplayList( LIST *L );
void ShiftNext( LIST **L );
void ShiftPrev( LIST **L );
int AddToListFront( LIST **L, char *NewStr );
int AddToListBack( LIST **L, char *NewStr );
/* OldData is NULL or a buffer of at least MAX chars */
int DelFromListBack( LIST **L, char *OldData );
int DelFromListFront( LIST **L, char *OldData );
int AddByPosition( LIST **L, char *NewStr, int Pos );
int DelByPosition( LIST **L, int Pos );
void ClearList( LIST **L );

/* Debug memory allocation support */
#ifdef _DEBUG
#  define _CRTDBG_MAP_ALLOC
#  include <crtdbg.h>
#  define SetDbgMemHooks() \
     _CrtSetDbgFlag(_CRTDBG_LEAK_CHECK_DF | _CRTDBG_CHECK_ALWAYS_DF | \
       _CRTDBG_ALLOC_MEM_DF | _CrtSetDbgFlag(_CRTDBG_REPORT_FLAG))
#else /* _DEBUG */
#  define SetDbgMemHooks() ((void)0)
#endif /* _DEBUG */
