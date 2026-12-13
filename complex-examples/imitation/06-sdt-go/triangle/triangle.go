//------------------------------------------------------------------------------
// triangle.go - содержит описание треугольника

package triangle

import (
    "fmt"
    "os"
    "strconv"
    "math"
)

// треугольник
type Triangle struct {
    // стороны
    a int
    b int
    c int
}

// Ввод параметров треугольника из файла
func (t *Triangle)In(inFile *os.File) error {
    var err error
    _, err = fmt.Fscan(inFile, &t.a)
    _, err = fmt.Fscan(inFile, &t.b)
    _, err = fmt.Fscan(inFile, &t.c)
    return err
}

// Формирование параметров для вывода треугольника в строке
func (t *Triangle)String() string {
    str := "It is Triangle: a = " + strconv.Itoa(t.a) + 
            ", b = " + strconv.Itoa(t.b) + ", c = " + strconv.Itoa(t.c)
    return str
}

// Вычисление периметра треугольника
func (t *Triangle)Perimeter() float64 {
    return float64(t.a + t.b + t.c)
}

// Вычисление площади треугольника
func (t *Triangle)Area() float64 {
    var p = float64(t.a + t.b + t.c) / 2.0
    return math.Sqrt(p * (p - float64(t.a)) * (p - float64(t.b)) * (p - float64(t.c)))
}
