#ifndef __rectangle__
#define __rectangle__

//------------------------------------------------------------------------------
// rectangle.h - содержит описание класса прямоугольника,
// порожденного от базового класса Figure
//------------------------------------------------------------------------------

// Требуется описание интерфейсов
#include "figure.h"
#include "inout.h"
#include "calc.h"

//------------------------------------------------------------------------------
// прямоугольник
class Rectangle: public InOut, public Figure, public Calc {
  int x, y; // ширина, высота
public:
  // переопределяем интерфейс класса
  virtual void In(std::ifstream &ifst);     // ввод данных из файла
  virtual void Out(std::ofstream &ofst);    // вывод данных в файл
  virtual void Out();    // вывод данных в консоль
  virtual double Perimeter();               // вычисление периметра
  virtual double Area();                    // вычисление площади
  Rectangle(): x{0}, y{0} {} // создание без инициализации.
  virtual ~Rectangle() {}
};

#endif // __rectangle__