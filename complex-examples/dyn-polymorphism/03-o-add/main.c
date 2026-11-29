// Использование ПП полиморфизма и явной проверки для обобщенных объектов
// На примере операции сложения
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Объект для всего
typedef struct O {} case {} O;
O+{int Int;};         // Целое как объект
O+{double Double;};   // Действительное как объект
O+{char Char;};       // Символ как объект
O+{char* str;};       // Указатель на строку как объект

//==============================================================================
// Общие полиморфные операции для одиночных объектов
//==============================================================================

//------------------------------------------------------------------------------
// Информация о типе объекта. Обобщенная функция
char* TypeInfo<O* o>() {return "Undefined";}
// Информация о типе целочисленного объекта
char* TypeInfo<O.Int* o>() {return "int";}
// Информация о типе действительного объекта
char* TypeInfo<O.Double* o>() {return "double";}
// Информация о типе символьного объекта
char* TypeInfo<O.Char* o>() {return "char";}
// Информация о типе строкового объекта
char* TypeInfo<O.str* o>() {return "str";}

//------------------------------------------------------------------------------
// Обобщенный вывод значения объекта с использованием ПП полиморфизма
void Print<O* o>() {printf("Empty object");}
// Вывод целочисленного объекта
void Print<O.Int* o>() {printf("%d", o->Int);}
// Вывод действительного объекта
void Print<O.Double* o>() {printf("%le", o->Double);}
// Вывод символьного объекта
void Print<O.Char* o>() {printf("%c", o->Char);}
// Вывод строкового объекта
void Print<O.str* o>() {printf("%s", o->str);}

//==============================================================================
// Операции для которых нецелесообразно использовать динамический полиморфизм
// из-за разреженности таблицы параметрический отношений
//==============================================================================

//------------------------------------------------------------------------------
// Проверка типов может в принципе идти напрямую путем сравнения обобщенного
// объекта с конкретной специализацией. Это позволяет сформировать набор
// сравнений только на нужные объекты. Сравнение идет путем сопоставления
// признаков без прямой проверки типов.
// У всех объектов одного типа признаки совпадают
//------------------------------------------------------------------------------
// Проверка на обобщенный (пустой) объект
// Можно сравнить сам с собой для получения его индекса
// Для обобщения он должен быть равен 0
_Bool isO(O* o) {
  return get_spec_var_index(o) == 0;
}
// Проверка, что объект целочисленный
_Bool isIntO(O* o) {
  return get_spec_var_index(o) == get_subtype_index(O.Int);
}
// Проверка, что объект действительный
_Bool isDoubleO(O* o) {
  return get_spec_var_index(o) == get_subtype_index(O.Double);
}

//------------------------------------------------------------------------------
// Операции сложения могут быть только целое с целым и действительное с
// действительным. В начале прямые обработчики
//------------------------------------------------------------------------------
// Суммирование целого с целым с порождением обобщенного
O* AddIntInt(O.Int* o1, O.Int* o2) {
  O.Int* r = create_spec(O.Int);
  r->Int = o1->Int + o2->Int;
  return r;
}
// Суммирование действительного с действительным с порождением обобщенного
O* AddDoubleDouble(O.Double* o1, O.Double* o2) {
  O.Double *r = create_spec(O.Double);
  r->Double = o1->Double + o2->Double;
  return r;
}
// Суммирование  с использованием мультиметода
O* Add<O* o1, O* o2>(){return create_spec(O);}
O* Add<O.Int* o1, O.Int* o2>(){return AddIntInt(o1, o2);}
O* Add<O.Double* o1, O.Double* o2>(){return AddDoubleDouble(o1, o2);}

// Суммирование с использованием информации о типах
O* Add2(O* o1, O* o2) {
  if(!strcmp(TypeInfo<o1>(),"int") && !strcmp(TypeInfo<o2>(), "int")) {
    return AddIntInt((O.Int*)o1, (O.Int*)o2);
  }
  if(!strcmp(TypeInfo<o1>(),"double") && !strcmp(TypeInfo<o2>(), "double")) {
    return AddDoubleDouble((O.Double*)o1, (O.Double*)o2);
  }
  return create_spec(O);
}

// Суммирование с использованием прямой проверки типов
O* Add3(O* o1, O* o2) {
  if(isIntO(o1) && isIntO(o2)) {
    return AddIntInt((O.Int*)o1, (O.Int*)o2);
  }
  if(isDoubleO(o1) && isDoubleO(o2)) {
    return AddDoubleDouble((O.Double*)o1, (O.Double*)o2);
  }
  return create_spec(O);
}

//------------------------------------------------------------------------------
//  Функция целочисленного сложения через обобщенные аргументы
O* AddIntIntO(O* o1, O* o2) {
  return AddIntInt((O.Int*)o1, (O.Int*)o2);
}

//  Функция сложения действительных чисел через обобщенные аргументы
O* AddDoubleDoubleO(O* o1, O* o2) {
  return AddDoubleDouble((O.Double*)o1, (O.Double*)o2);
}

//------------------------------------------------------------------------------
// Построение простого демонстрационного словаря
typedef struct Pair {int key; O*(*f)(O* o1, O* o2);} Pair;
typedef struct Map {Pair p[2];} Map;
// Алгоритм заполения словаря для сложения технически можно разнести
void CreateMap(Map* m) {
  // Добавление в словарь информации о целочисленном сложении
  struct O.Int i;
  int key = spec_index_cmp(&i, &i);
  m->p[0].key = key + (key << 8); // будет достаточно
  m->p[0].f = AddIntIntO;
  // Добавление в словарь информации о сложении действительных чисел
  O.Double d;
  key = spec_index_cmp(&d, &d);
  m->p[1].key = key + (key << 8); // будет достаточно
  m->p[1].f = AddDoubleDoubleO;
}
// Суммирование с использованием словаря для выбора обработчика
O* Add4(Map* m, O* o1, O* o2) {
  for(int i = 0; i <2; ++i) {
    if(m->p[i].key ==
              (spec_index_cmp(o1, o1)) + (spec_index_cmp(o2, o2) << 8)) {
      return m->p[i].f(o1, o2);
    }
  }
  return create_spec(O);
}

//------------------------------------------------------------------------------
int main() {
  Map m;
  CreateMap(&m);
  O*o ;
  O* X[10];
  O.Int i0; i0.Int = 10;  X[0] = &i0; Print<X[0]>(); printf("\n");
  O.Int i1; i1.Int = 32;  X[1] = &i1; Print<X[1]>(); printf("\n");

  o = Add<X[0], X[1]>();      Print<o>(); printf("\n");  free(o);
  o = Add2(X[0], X[1]);       Print<o>(); printf("\n");  free(o);
  o = Add3(X[0], X[1]);       Print<o>(); printf("\n");  free(o);
  o = Add4(&m, X[0], X[1]);   Print<o>(); printf("\n");  free(o);

  O.Double d0; d0.Double = 2.71; X[2] = &d0; Print<X[2]>(); printf("\n");
  O.Double d1; d1.Double = 3.14; X[3] = &d1; Print<X[3]>(); printf("\n");

  o = Add<X[2], X[3]>();      Print<o>(); printf("\n");  free(o);
  o = Add2(X[2], X[3]);       Print<o>(); printf("\n");  free(o);
  o = Add3(X[2], X[3]);       Print<o>(); printf("\n");  free(o);
  o = Add4(&m, X[2], X[3]);   Print<o>(); printf("\n");  free(o);

  o = Add<X[1], X[2]>();      Print<o>(); printf("\n");  free(o);
  o = Add2(X[3], X[0]);       Print<o>(); printf("\n");  free(o);
  o = Add3(X[3], X[1]);       Print<o>(); printf("\n");  free(o);
  o = Add4(&m, X[0], X[3]);   Print<o>(); printf("\n");  free(o);

  return 0;
}