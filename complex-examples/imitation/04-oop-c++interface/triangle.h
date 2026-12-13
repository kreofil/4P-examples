#ifndef __triangle__
#define __triangle__

//------------------------------------------------------------------------------
// triangle.h - содержит описание класса треугольника,
// порожденного от базового класса Figure
//------------------------------------------------------------------------------

// Требуется описание класса Figure
#include "figure.h"
#include "inout.h"
#include "calc.h"

//------------------------------------------------------------------------------
// треугольник
class Triangle: public Figure, public InOut, public Calc {
  int a, b, c; // стороны
public:
  // переопределяем интерфейс класса
  virtual void In(std::ifstream &ifst);     // ввод данных из файла
  virtual void Out(std::ofstream &ofst);    // вывод данных в файл
  virtual void Out();    // вывод данных в файл
  virtual double Perimeter();               // вычисление периметра
  virtual double Area();                    // вычисление площади
  Triangle(): a{0}, b{0}, c{0} {} // создание без инициализации.
  virtual ~Triangle() {}
};

#endif // __triangle__

