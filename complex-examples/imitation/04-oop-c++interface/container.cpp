//------------------------------------------------------------------------------
// container.cpp - реализация методов контейнера
//------------------------------------------------------------------------------

#include <iostream>
#include "container.h"

//------------------------------------------------------------------------------
// Инициализация контейнера
Container::Container(): len{0} { }

//------------------------------------------------------------------------------
// Очистка контейнера от элементов (освобождение памяти)
void Container::Clear() {
  for(int i = 0; i < len; i++) {
    delete cont[i];
  }
  len = 0;
}

//------------------------------------------------------------------------------
// Ввод содержимого контейнера
void Container::In(std::ifstream &ifst) {
  while(!ifst.eof()) {
    if((cont[len] = Figure::Create(ifst)) != 0) {
      len++;
    }
  }
}

//------------------------------------------------------------------------------
// Вывод содержимого контейнера
void Container::Out(std::ofstream &ofst) {
  ofst << "Container contents " << len << " elements.\n";
  for(int i = 0; i < len; i++) {
    ofst << i << ": ";
    // InOut* pio = dynamic_cast<InOut*>(cont[i]);
    dynamic_cast<InOut*>(cont[i])->Out(ofst);
  }
}

//------------------------------------------------------------------------------
// Вывод содержимого контейнера
void Container::Out() {
  std::cout << "Container contents " << len << " elements.\n";
  for(int i = 0; i < len; i++) {
    std::cout << i << ": ";
    // InOut* pio = dynamic_cast<InOut*>(cont[i]);
    dynamic_cast<InOut*>(cont[i])->Out();
  }
}

//------------------------------------------------------------------------------
// Вывод периметров в файл
void Container::PerimeterOut(std::ofstream &ofst) {
  ofst << "Perimeters of figures:\n";
  auto sum = 0.0;
  for(int i = 0; i < len; i++) {
    auto p = dynamic_cast<Calc*>(cont[i])->Perimeter();
    sum += p;
    ofst << i << ": " << p << "\n";
  }
  ofst << "Perimeters sum = " << sum << "\n";
}

//------------------------------------------------------------------------------
// Вывод площадей в файл
void Container::AreaOut(std::ofstream &ofst) {
  ofst << "Areas of figures:\n";
  auto sum = 0.0;
  for(int i = 0; i < len; i++) {
    auto a = dynamic_cast<Calc*>(cont[i])->Area();
    sum += a;
    ofst << i << ": " << a << "\n";
  }
  ofst << "Area sum = " << sum << "\n";
}
