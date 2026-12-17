#include "LinearSolver.hpp"

#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>
#include <vector>

namespace
{

constexpr double PIVOT_TOLERANCE = 1e-12;

// приводит матрицу к треугольному виду и возвращает знак перестановок или 0
int ReduceToUpperTriangular(Matrix& matrix, double tolerance)
{
    const std::size_t size = matrix.GetRowCount();
    const std::size_t columns = matrix.GetColumnCount();
    std::vector<double> rowScales(size, 0.0);
    for (std::size_t row = 0; row < size; ++row)
    {
        for (std::size_t column = 0; column < columns; ++column)
        {
            const double value = matrix.GetElement(row, column);
            if (!std::isfinite(value))
                throw std::invalid_argument("Для вычислений нужны конечные числа");
            if (column < size)
                rowScales[row] = std::max(rowScales[row], std::abs(value));
        }
    }

    int sign = 1;
    for (std::size_t pivot = 0; pivot < size; ++pivot)
    {
        // сравниваем кандидатов с учётом масштаба каждой строки
        std::size_t bestRow = pivot;
        double bestRatio = 0.0;
        for (std::size_t row = pivot; row < size; ++row)
        {
            if (rowScales[row] == 0.0)
                continue;
            const double ratio = std::abs(matrix.GetElement(row, pivot)) / rowScales[row];
            if (ratio > bestRatio)
            {
                bestRow = row;
                bestRatio = ratio;
            }
        }
        if (bestRatio <= tolerance)
            return 0;

        if (bestRow != pivot)
        {
            for (std::size_t column = pivot; column < columns; ++column)
            {
                const double value = matrix.GetElement(pivot, column);
                matrix.SetElement(pivot, column, matrix.GetElement(bestRow, column));
                matrix.SetElement(bestRow, column, value);
            }
            std::swap(rowScales[pivot], rowScales[bestRow]);
            sign = -sign;
        }

        const double diagonal = matrix.GetElement(pivot, pivot);
        for (std::size_t row = pivot + 1; row < size; ++row)
        {
            const double factor = matrix.GetElement(row, pivot) / diagonal;
            matrix.SetElement(row, pivot, 0.0);
            for (std::size_t column = pivot + 1; column < columns; ++column)
            {
                const double value = matrix.GetElement(row, column);
                matrix.SetElement(row, column, value - factor * matrix.GetElement(pivot, column));
            }
        }
    }
    return sign;
}

// ставит столбцы правой части справа от матрицы коэффициентов
Matrix JoinColumns(const Matrix& coefficients, const Matrix& rightPart)
{
    const std::size_t size = coefficients.GetRowCount();
    const std::size_t rightColumns = rightPart.GetColumnCount();
    std::vector<std::vector<double>> rows(size, std::vector<double>(size + rightColumns));
    for (std::size_t row = 0; row < size; ++row)
    {
        for (std::size_t column = 0; column < size; ++column)
            rows[row][column] = coefficients.GetElement(row, column);
        for (std::size_t column = 0; column < rightColumns; ++column)
            rows[row][size + column] = rightPart.GetElement(row, column);
    }
    return Matrix(rows);
}

// проверяет размеры системы и выполняет прямой ход
Matrix PrepareSystem(const Matrix& coefficients, const Matrix& rightPart)
{
    const std::size_t size = coefficients.GetRowCount();
    if (size == 0 || coefficients.GetColumnCount() != size)
        throw std::invalid_argument("Матрица коэффициентов должна быть квадратной");
    if (rightPart.GetRowCount() != size || rightPart.GetColumnCount() != 1)
        throw std::invalid_argument("Свободные члены должны образовывать столбец нужной высоты");

    Matrix system = JoinColumns(coefficients, rightPart);
    if (ReduceToUpperTriangular(system, PIVOT_TOLERANCE) == 0)
        throw std::domain_error("Система не имеет единственного решения с заданной точностью");
    return system;
}

// зануляет элементы над диагональю и возвращает правые столбцы
Matrix ReduceToIdentity(Matrix& system, Matrix result)
{
    const std::size_t size = system.GetRowCount();
    const std::size_t columns = system.GetColumnCount();
    for (std::size_t pivot = size; pivot > 0;)
    {
        --pivot;
        const double diagonal = system.GetElement(pivot, pivot);
        for (std::size_t column = size; column < columns; ++column)
        {
            const double value = system.GetElement(pivot, column) / diagonal;
            if (!std::isfinite(value))
                throw std::overflow_error("Результат вычислений выходит за диапазон double");
            system.SetElement(pivot, column, value);
            result.SetElement(pivot, column - size, value);
        }
        system.SetElement(pivot, pivot, 1.0);
        // столбцы слева в ведущей строке нулевые, а столбцы справа уже обработаны
        for (std::size_t row = 0; row < pivot; ++row)
        {
            const double factor = system.GetElement(row, pivot);
            for (std::size_t column = size; column < columns; ++column)
            {
                const double value = system.GetElement(row, column);
                system.SetElement(row, column, value - factor * system.GetElement(pivot, column));
            }
            system.SetElement(row, pivot, 0.0);
        }
    }
    return result;
}

}

// находит неизвестные обратной подстановкой снизу вверх
Matrix GaussianSolver::Solve(const Matrix& coefficients, const Matrix& rightPart) const
{
    const Matrix system = PrepareSystem(coefficients, rightPart);
    const std::size_t size = system.GetRowCount();
    Matrix solution(rightPart);
    for (std::size_t row = size; row > 0;)
    {
        --row;
        double value = system.GetElement(row, size);
        for (std::size_t column = row + 1; column < size; ++column)
            value -= system.GetElement(row, column) * solution.GetElement(column, 0);
        solution.SetElement(row, 0, value / system.GetElement(row, row));
    }
    return solution;
}

// убирает коэффициенты над диагональю и получает ответ из правой части
Matrix GaussJordanSolver::Solve(const Matrix& coefficients, const Matrix& rightPart) const
{
    Matrix system = PrepareSystem(coefficients, rightPart);
    return ReduceToIdentity(system, rightPart);
}

// перемножает диагональные элементы с учётом перестановок строк
double Determinant(const Matrix& matrix)
{
    const std::size_t size = matrix.GetRowCount();
    if (size == 0 || matrix.GetColumnCount() != size)
        throw std::invalid_argument("Определитель вычисляется для квадратной матрицы");

    Matrix triangular(matrix);
    const int sign = ReduceToUpperTriangular(triangular, 0.0);
    if (sign == 0)
        return 0.0;

    double result = sign;
    for (std::size_t index = 0; index < size; ++index)
        result *= triangular.GetElement(index, index);
    return result;
}

// преобразует расширенную матрицу [A | I] и возвращает её правую часть
Matrix Inverse(const Matrix& matrix)
{
    const std::size_t size = matrix.GetRowCount();
    if (size == 0 || matrix.GetColumnCount() != size)
        throw std::invalid_argument("Обратная матрица вычисляется для квадратной матрицы");

    Matrix identity = Matrix::Identity(size);
    Matrix system = JoinColumns(matrix, identity);
    if (ReduceToUpperTriangular(system, PIVOT_TOLERANCE) == 0)
        throw std::domain_error("Матрица необратима с заданной точностью");
    return ReduceToIdentity(system, std::move(identity));
}
