#ifndef __container__
#define __container__

//==============================================================================
// container.h - содержит тип данных,
// представляющий простейший контейнер
//==============================================================================
#include "figure.h"

//------------------------------------------------------------------------------
enum {max_len = 100}; // максимальная длина

// Простейший контейнер на основе одномерного массива
typedef struct Container {
  int len; // текущая длина
  // "Интерфейс" непосредственно в массиве. Основы подключаются динамически
  Figure cont[max_len];
} Container;

//------------------------------------------------------------------------------
void ContainerInit(Container *c);   // инициализация контейнера

void ContainerClear(Container *c); // очистка контейнера от элементов

void ContainerIn(Container* c, FILE* ifst); // ввод содержимого контейнера

void ContainerOut(Container *c, FILE* ofst); // вывод содержимого контейнера

void ContainerPerimeterOut(Container *c, FILE* ofst); // вывод периметров фигур

void ContainerAreaOut(Container *c, FILE* ofst); // вывод площадей фигур

#endif // __container__