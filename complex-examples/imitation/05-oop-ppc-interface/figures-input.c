//==============================================================================
// figures-input.c - функция содания ввода всех альтернативных фигур.
//==============================================================================

#include <stdio.h>
#include "rectangle.h"
#include "triangle.h"

//------------------------------------------------------------------------------
// Ввод параметров одной из фигур из файла
Figure* FigureCreate(FILE* ifst) {
  Figure *sp;
  int k = 0;
  fscanf(ifst, "%d", &(k));
  switch(k) {
  case 1:
    sp = create_spec(Figure.rect);
    break;
  case 2:
    sp = create_spec(Figure.trian);
    break;
  default:
    return 0;
  }
  FigureIn<sp>(ifst);
  return sp;
}
