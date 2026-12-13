//==============================================================================
// figures-input.c - функция содания ввода всех альтернативных фигур.
//==============================================================================

#include <stdio.h>
#include <stdlib.h>
#include "rectangle.h"
#include "triangle.h"

//------------------------------------------------------------------------------
// Ввод параметров одной из фигур из файла
Figure* FigureCreate(FILE* ifst) {
  Figure *sp;
  struct Figure.rect *spr;
  struct Figure.trian *spt;
  int k = 0;
  fscanf(ifst, "%d", &(k));
  switch(k) {
  case 1:
    spr = create_spec(Figure.rect);
    spr->rect = malloc(sizeof(Rectangle));
    sp = spr;
    break;
  case 2:
    spt = create_spec(Figure.trian);
    spt->trian = malloc(sizeof(Triangle));
    sp = spt;
    break;
  default:
    return 0;
  }
  FigureIn<sp>(ifst);
  return sp;
}
