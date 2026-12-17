# Реализация библиотеки матричных вычислений и линейной алгебры

Статическая библиотека `matrix` на **C++17**. Публичный заголовок `MatrixLibrary.hpp` подключает матрицы и решатели, а также объявляет `ShowSolution` и `RunDemo`.

## Возможности

- **Матрицы.** Создание из строк, доступ к элементам, сложение, вычитание, умножение, транспонирование и единичная матрица. Операторы `+`, `-` и `*` используют методы `Add`, `Subtract`, `Multiply` и `Scale`. На число можно умножить с обеих сторон.
- **Линейные системы.** `GaussianSolver` и `GaussJordanSolver` решают квадратные системы `Ax = b` с одним столбцом свободных членов.
- **Определитель и обратная матрица.** `Determinant` вычисляет определитель, а `Inverse` возвращает обратную матрицу. `Inverse` выбрасывает `std::invalid_argument` для неквадратной матрицы и `std::domain_error` для необратимой с используемой точностью.
- **Ввод и вывод.** `Matrix::Read` и оператор `>>` читают матрицы из потока. `print_matrix` печатает матрицу, `ShowSolution` печатает решение, а `RunDemo` показывает основные операции на готовом примере.

## Сборка и тесты

Нужны **CMake 3.24 или новее**, компилятор с поддержкой C++17 и Ninja для указанных команд. Запускай их из папки с главным `CMakeLists.txt`.

```powershell
cmake -S . -B build -G Ninja
cmake --build build
ctest --test-dir build --output-on-failure
```

По умолчанию тесты включены. CMake ищет установленный пакет GoogleTest и при необходимости загружает его исходники.

**Сборка только библиотеки**

```powershell
cmake -S . -B build-lib -G Ninja -DBUILD_TESTING=OFF
cmake --build build-lib
```

Этой же опцией можно отключить тесты при подключении проекта через `add_subdirectory`.

## Подключение к своей программе

В `CMakeLists.txt` своего проекта добавь папку библиотеки и свяжи свою цель с `matrix`. Здесь `my_program` — имя цели приложения.

```cmake
add_executable(my_program main.cpp)
add_subdirectory("путь/к/Проект" matrix-build)
target_link_libraries(my_program PRIVATE matrix)
```

В `main.cpp` подключи публичный заголовок. Оба решателя в этом примере возвращают столбец с числами `2` и `3`.

```cpp
#include "MatrixLibrary.hpp"

#include <iostream>

int main()
{
    const Matrix a({{2, 0}, {0, 3}});
    const Matrix b({{4}, {9}});

    const Matrix gauss = GaussianSolver().Solve(a, b);
    const Matrix gaussJordan = GaussJordanSolver().Solve(a, b);

    gauss.print_matrix("Метод Гаусса", std::cout);
    gaussJordan.print_matrix("Метод Гаусса — Жордана", std::cout);
}
```

## Чтение из потока

Сначала укажи число строк и столбцов, затем элементы по строкам. Пробелы и переводы строк можно сочетать. Например, `2 2 4 7 2 6` задаёт матрицу `{{4, 7}, {2, 6}}`. После неё в потоке могут идти другие данные.

```cpp
std::istringstream input("2 2\n4 7\n2 6\n");
const Matrix matrix = Matrix::Read(input);
const Matrix result = matrix * Inverse(matrix);
```

Для `std::istringstream` нужен заголовок `<sstream>`. Можно также передать файловый поток или `std::cin`.

`Matrix::Read` создаёт новую матрицу и выбрасывает `std::invalid_argument` при неправильном вводе. Оператор `input >> matrix` работает с уже созданной матрицей. При ошибке поток получает `failbit`, а значение матрицы сохраняется.

## Структура сборки

- [`CMakeLists.txt`](CMakeLists.txt) задаёт общие настройки и подключает каталоги проекта.
- [`Library/CMakeLists.txt`](Library/CMakeLists.txt) собирает библиотеку `matrix`.
- [`tests/CMakeLists.txt`](tests/CMakeLists.txt) подключает GoogleTest, собирает `matrix_tests` и регистрирует тесты в CTest.
