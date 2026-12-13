#ifndef __figure_decorator__
#define __figure_decorator__

//==============================================================================
// figure-triangle.h - описание специализации фигуры как треугольника
//==============================================================================

#include "figure.h"


//| typedef struct Decorator {
//|     unsigned int color; // цвет фигуры
//|     Figure* f; // указатель на подключаемую фигуру
//| } Decorator;
#include "ppc-const-Figure.pph"

//------------------------------------------------------------------------------
// Фигура - декоратор

//| Figure + { Decorator decor; };


#endif // __figure_decorator__
