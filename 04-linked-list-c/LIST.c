/* Kolomiets Milana, 10-3, 10.09.2025 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "LIST2.H"

void DisplayList( LIST *L )
{
  if (L == NULL)
    printf("<Empty list>\n");
  else
  {
    LIST *Save = L;
    while (L->Prev != NULL)
      L = L->Prev;
    while (L != NULL)
    {
      printf("%s%s", L->Str, L == Save ? "(*)" : "");
      printf((L = L->Next) == NULL ? "\n" : ",");
    }
  }
}

void ShiftNext( LIST **L )
{
  if (*L != NULL && (*L)->Next != NULL)
    *L = (*L)->Next;
}

void ShiftPrev( LIST **L )
{
  if (*L != NULL && (*L)->Prev != NULL)
    *L = (*L)->Prev;
}

int AddToListFront( LIST **L, char *NewStr )
{
  LIST *next = NULL;
  while (*L != NULL)
  {
    next = *L;
    L = &(*L)->Prev;
  }
  if ((*L = malloc(sizeof(LIST))) == NULL)
    return 0;
  strncpy((*L)->Str, NewStr, MAX - 1);
  (*L)->Str[MAX - 1] = 0;
  (*L)->Next = next;
  (*L)->Prev = NULL;
  return 1;
}

int AddToListBack( LIST **L, char *NewStr )
{
  LIST *prev = NULL;
  while (*L != NULL)
  {
    prev = *L;
    L = &(*L)->Next;
  }
  if ((*L = malloc(sizeof(LIST))) == NULL)
    return 0;
  strncpy((*L)->Str, NewStr, MAX - 1);
  (*L)->Str[MAX - 1] = 0;
  (*L)->Next = NULL;
  (*L)->Prev = prev;
  return 1;
}

int DelFromListBack( LIST **L, char *OldData )
{
  LIST *last;

  if (*L == NULL)
    return 0;
  last = *L;
  while (last->Next != NULL)
    last = last->Next;
  if (OldData != NULL)
    strcpy(OldData, last->Str);
  if (last == *L)             /* the current element is deleted: step back */
    *L = last->Prev;
  if (last->Prev != NULL)
    last->Prev->Next = NULL;
  free(last);
  return 1;
}

int DelFromListFront( LIST **L, char *OldData )
{
  LIST *next;

  if (*L == NULL)
    return 0;
  while ((*L)->Prev != NULL)
    *L = (*L)->Prev;
  if (OldData != NULL)
    strcpy(OldData, (*L)->Str);
  next = (*L)->Next;
  free(*L);
  *L = next;
  if (*L != NULL)
    (*L)->Prev = NULL;
  return 1;
}

int AddByPosition( LIST **L, char *NewStr, int Pos )
{
  int index = 0;
  LIST *current;
  LIST *prev = NULL;
  LIST *newNode;

  if (Pos < 0)
    return 0;
  if ((newNode = malloc(sizeof(LIST))) == NULL)
    return 0;

  while (*L != NULL && (*L)->Prev != NULL)
    *L = (*L)->Prev;
  current = *L;
  while (current != NULL && index < Pos)
  {
    prev = current;
    current = current->Next;
    index++;
  }

  strncpy(newNode->Str, NewStr, MAX - 1);
  newNode->Str[MAX - 1] = '\0';
  newNode->Prev = prev;
  newNode->Next = current;

  if (prev != NULL)
    prev->Next = newNode;
  else
    *L = newNode;
  if (current != NULL)
    current->Prev = newNode;
  return 1;
}

int DelByPosition( LIST **L, int Pos )
{
  int index = 0;
  LIST *current;

  if (*L == NULL || Pos < 0)
    return 0;

  while ((*L)->Prev != NULL)
    *L = (*L)->Prev;

  current = *L;
  while (current != NULL && index < Pos)
  {
    current = current->Next;
    index++;
  }
  if (current == NULL)
    return 0;

  if (current->Prev == NULL)
  {
    *L = current->Next;
    if (*L != NULL)
      (*L)->Prev = NULL;
  }
  else
    current->Prev->Next = current->Next;

  if (current->Next != NULL)
    current->Next->Prev = current->Prev;

  free(current);
  return 1;
}

void ClearList( LIST **L )
{
  LIST *OE;

  if (*L == NULL)
    return;
  while ((*L)->Prev != NULL)      /* start from the first element */
    *L = (*L)->Prev;
  while (*L != NULL)
  {
    OE = *L;
    *L = (*L)->Next;
    free(OE);
  }
}
