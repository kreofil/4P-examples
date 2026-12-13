//==============================================================================
// container-constr.c - содержит процедуры
// начальной инициализации и очистки (утилизации) контейнера
//==============================================================================

#include <stdlib.h>
#include "container.h"

//------------------------------------------------------------------------------
// Инициализация контейнера
void ContainerInit(Container *c) {
  // Установка пустой специализации
  for(int i = 0; i < max_len; ++i) {
    init_spec(Figure.void, (c->cont +i));
  }
  c->len = 0;
}

//------------------------------------------------------------------------------
// Очистка контейнера от элементов (освобождение памяти)
void ContainerClear(Container *c) {
  for(int i = 0; i < c->len; i++) {
    free((c->cont[i]).void);
  }
  ContainerInit(c);
}

//------------------------------------------------------------------------------
// Ввод содержимого контейнера
void ContainerIn(Container* c, FILE* ifst) {
  Figure* tmp;
  while(!feof(ifst))  {
    FigureCreate(&(c->cont[c->len]), ifst);
    tmp = &(c->cont[c->len]);
    if((void*)(tmp->void) != NULL) {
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
    FigureOut<(Figure*)&(c->cont[i])>(ofst);
  }
}

//------------------------------------------------------------------------------
// Вывод периметров фигур
void ContainerPerimeterOut(Container *c, FILE* ofst) {
  fprintf(ofst, "Perimeters of figures:\n");
  double sum = 0.0;
  for(int i = 0; i < c->len; i++) {
    double p = FigurePerimeter<(Figure*)&(c->cont[i])>();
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
    double a = FigureArea<(Figure*)&(c->cont[i])>();
    fprintf(ofst, "%d: %lf\n" , i, a);
    sum += a;
  }
  fprintf(ofst, "Area sum = %lf\n", sum);
}
