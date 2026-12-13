//==============================================================================
// figures-input.c - функция содания ввода всех альтернативных фигур.
//==============================================================================

#include <stdio.h>
#include <stdlib.h>
#include "rectangle.h"
#include "triangle.h"

//------------------------------------------------------------------------------
// Ввод параметров одной из фигур из файла
void FigureCreate(Figure* f, FILE* ifst) {
  int k = 0;
  fscanf(ifst, "%d", &(k));
  switch(k) {
  case 1:
    init_spec(Figure.rect, f);
    ((Figure.rect*)f)->rect = malloc(sizeof(Rectangle));
    break;
  case 2:
    init_spec(Figure.trian, f);
    ((Figure.trian*)f)->trian = malloc(sizeof(Rectangle));
    break;
  default:
    printf("Figures Input: Incorrect input of figure\n");
    exit(9);
  }
  FigureIn<(Figure*)f>(ifst);
}
