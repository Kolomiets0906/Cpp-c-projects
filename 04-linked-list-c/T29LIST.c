/* Kolomiets Milana, 10-3, 10.09.2025 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LIST2.H"

/* Read a line into Str (at most Max - 1 characters, the rest of the line is dropped) */
void GetStr( char *Str, int Max )
{
  int i = 0;
  int ch;

  while ((ch = getchar()) != '\n' && ch != EOF)
    if (Str != NULL && i < Max - 1)
      Str[i++] = ch;
  if (Str != NULL && i < Max)
    Str[i] = 0;
}

void main( void )
{
  int run = 1;
  int x, i;
  LIST *ListStart = NULL;
  char s[MAX];
  char line[MAX];

  SetDbgMemHooks();
  while (run)
  {
    printf("list working\n"
      "0 - exit\n"
      "1 - Add to list front\n"
      "2 - Delete from begin\n"
      "3 - Add to end\n"
      "4 - Delete from end\n"
      "5 - Add to list Arbitrary\n"
      "6 - Delete By Index\n"
      "7 - Shift prev\n"
      "8 - Shift next\n"
      "9 - Clear the list\n"
      "10 - gremlin test: add 100 random strings\n"
      "11 - gremlin test: delete 100 random positions\n");

    GetStr(line, sizeof line);
    switch (atoi(line))
    {
    case 0:
      run = 0;
      break;
    case 1:
      printf("New string: ");
      GetStr(s, sizeof s);
      printf(AddToListFront(&ListStart, s) ? "Ok\n" : "fail\n");
      DisplayList(ListStart);
      break;
    case 2:
      DelFromListFront(&ListStart, NULL);
      DisplayList(ListStart);
      break;
    case 3:
      printf("New string: ");
      GetStr(s, sizeof s);
      printf(AddToListBack(&ListStart, s) ? "Ok\n" : "fail\n");
      DisplayList(ListStart);
      break;
    case 4:
      DelFromListBack(&ListStart, NULL);
      DisplayList(ListStart);
      break;
    case 5:
      printf("Index: ");
      GetStr(line, sizeof line);
      x = atoi(line);
      printf("New string: ");
      GetStr(s, sizeof s);
      printf(AddByPosition(&ListStart, s, x) ? "Ok\n" : "fail\n");
      DisplayList(ListStart);
      break;
    case 6:
      printf("Index: ");
      GetStr(line, sizeof line);
      x = atoi(line);
      printf(DelByPosition(&ListStart, x) ? "Ok\n" : "fail\n");
      DisplayList(ListStart);
      break;
    case 7:
      ShiftPrev(&ListStart);
      DisplayList(ListStart);
      break;
    case 8:
      ShiftNext(&ListStart);
      DisplayList(ListStart);
      break;
    case 9:
      ClearList(&ListStart);
      DisplayList(ListStart);
      break;
    case 10:
      for (i = 0; i < 100; i++)
      {
        sprintf(s, "%d", rand());
        AddByPosition(&ListStart, s, rand() % 100);
      }
      DisplayList(ListStart);
      break;
    case 11:
      for (i = 0; i < 100; i++)
        DelByPosition(&ListStart, rand() % 100);
      DisplayList(ListStart);
      break;
    }
  }
  ClearList(&ListStart);
}
