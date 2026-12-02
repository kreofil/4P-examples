//==============================================================================
// figure-color-in.c - Обработчик специализации, осуществляющий
// ввод содержимого фигуры, подключенной к декоратору и декоратора (цвета).
//==============================================================================

#include <stdio.h>
#include "figure-color.h"

//------------------------------------------------------------------------------
// Прототип функции ввода прямоугольника
void RectangleIn(Rectangle* r, FILE* ifst);
// Прототип функции ввода треугольника
void TriangleIn(Triangle* t, FILE* ifst);

//------------------------------------------------------------------------------
// Обобщенная функция ввода фигуры с цветом
// void ColoredIn<Color* f>(FILE* ifst) = 0; //{}
// Обработчик специализации, осуществлющий ввод прямоугольника с цветом
void ColoredIn<Color.rect* f>(FILE* ifst) {
    RectangleIn(&(f->rect), ifst);
}
// Обработчик специализации, осуществлющий ввод треугольника с цветом
void ColoredIn<Color.trian* f>(FILE* ifst) {
    TriangleIn(&(f->trian), ifst);
}

//------------------------------------------------------------------------------
// Ввод цветной (декорируемой) фигуры
void FigureIn<Figure.color* d>(FILE* ifst) {
    // В начале вводятся параметры подключенной фигуры
    // FigureIn<&(d->@.@)>(ifst);
    struct Color* dfp = (struct Color*)(&d->color);
    ColoredIn<dfp>(ifst);
    // Затем вводится содержимое декоратора (цвет)
    fscanf(ifst, "%x", &(d->color.color));
}

//------------------------------------------------------------------------------
// Обобщенная функция создания декорируемой фигуры по признаку из файла
Figure* CreateDecoratedFigure<Color* f>(int k) = 0;
// {
//     return NULL;
// }

// Обработчик специализации, создающий декорируемый прямоугольник
Figure* CreateDecoratedFigure<Color.rect* f>(int k) {
    return create_spec(Figure.color.rect);
}

// Обработчик специализации, создающий декорируемый прямоугольник
Figure* CreateDecoratedFigure<Color.trian* f>(int k) {
    return create_spec(Figure.color.trian);
}

//------------------------------------------------------------------------------
// Создание цветного прямоугольника по признаку из файла
Figure* FigureCreateUseInputTag<Input.color_rect *pFig>(int k) {
    if(k == 1) {
        // printf("k = %d: It is Color Rectangle\n", k);
        return create_spec(Figure.color.rect);
    } else {
        return NULL;
    }
}

//------------------------------------------------------------------------------
// Создание цветного треугольника по признаку из файла
Figure* FigureCreateUseInputTag<Input.color_trian *pFig>(int k) {
    if(k == 2) {
        // printf("k = %d: It is Color Triangle\n", k);
        return create_spec(Figure.color.trian);
    } else {
        return NULL;
    }
}
