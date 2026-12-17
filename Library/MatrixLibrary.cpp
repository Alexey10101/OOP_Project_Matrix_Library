#include "MatrixLibrary.hpp"

#include <ostream>
#include <sstream>

// вызывает переданный решатель и выводит найденные неизвестные
void ShowSolution(const std::string& label, const ILinearSolver& solver,
                  const Matrix& coefficients, const Matrix& rightPart, std::ostream& output)
{
    solver.Solve(coefficients, rightPart).print_matrix(label, output);
}

// встроенная функция демонстрации основных операций библиотеки
void RunDemo(std::ostream& output)
{
    std::istringstream input("2 3\n1 2 3\n4 5 6\n");
    const Matrix first = Matrix::Read(input);
    const Matrix second({{2, 0, 1}, {3, 1, 2}});

    first.print_matrix("Матрица A", output);
    second.print_matrix("Матрица B", output);
    (first + second).print_matrix("Сумма A + B", output);
    const Matrix transposed = second.Transpose();
    transposed.print_matrix("Транспонированная матрица B", output);
    (first * transposed).print_matrix("Произведение A на транспонированную матрицу B", output);

    const Matrix coefficients({{0, 2, 1}, {1, -2, -3}, {2, 3, 1}});
    const Matrix rightPart({{3}, {0}, {7}});
    coefficients.print_matrix("Матрица коэффициентов", output);
    rightPart.print_matrix("Столбец свободных членов", output);
    output << "Определитель: " << Determinant(coefficients) << "\n\n";
    Inverse(coefficients).print_matrix("Обратная матрица", output);

    const GaussianSolver gaussian;
    const GaussJordanSolver gaussJordan;
    ShowSolution("Решение методом Гаусса", gaussian, coefficients, rightPart, output);
    ShowSolution("Решение методом Гаусса — Жордана", gaussJordan, coefficients, rightPart, output);
}
