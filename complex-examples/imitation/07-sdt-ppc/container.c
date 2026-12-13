//==============================================================================
// container-constr.c - содержит процедуры
// начальной инициализации и очистки (утилизации) контейнера
//==============================================================================

#include <stdlib.h>
#include "container.h"

//------------------------------------------------------------------------------
// Инициализация контейнера
void ContainerInit(Container *c) {
  c->len = 0;
}

//------------------------------------------------------------------------------
// Очистка контейнера от элементов (освобождение памяти)
void ContainerClear(Container *c) {
  for(int i = 0; i < c->len; i++) {
    FigureClear<c->cont[i]>();
    free(c->cont[i]);
  }
  ContainerInit(c);
}

//------------------------------------------------------------------------------
// Ввод содержимого контейнера
void ContainerIn(Container* c, FILE* ifst) {
  while(!feof(ifst))  {
    if((c->cont[c->len] = FigureCreate(ifst)) != 0) {
      c->len++;
    }
  }
}

//------------------------------------------------------------------------------
// Вывод содержимого контейнера
void ContainerOut(Container *c, FILE* ofst) {
  fprintf(ofst, "Container contains %d elements.\n", c->len);
  for(int i = 0; i < c->len; i++) {
    fprintf(ofst, "%d: " , i);
    FigureOut<c->cont[i]>(ofst);
  }
}

//------------------------------------------------------------------------------
// Вывод периметров фигур
void ContainerPerimeterOut(Container *c, FILE* ofst) {
  fprintf(ofst, "Perimeters of figures:\n");
  double sum = 0.0;
  for(int i = 0; i < c->len; i++) {
    double p = FigurePerimeter<c->cont[i]>();
    fprintf(ofst, "%d: %lf\n" , i, p);
    sum += p;
  }
  fprintf(ofst, "Perimeter sum = %lf\n", sum);
}

//------------------------------------------------------------------------------
// Вывод площадей фигур
void ContainerAreaOut(Container *c, FILE* ofst) {
  fprintf(ofst, "Areas of figures:\n");
  double sum = 0.0;
  for(int i = 0; i < c->len; i++) {
    double a = FigureArea<c->cont[i]>();
    fprintf(ofst, "%d: %lf\n" , i, a);
    sum += a;
  }
  fprintf(ofst, "Area sum = %lf\n", sum);
}
