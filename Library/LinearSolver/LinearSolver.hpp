#pragma once

#include "../Matrix/Matrix.hpp"

// задаёт общий интерфейс для решения квадратной системы
class ILinearSolver
{
public:
    virtual ~ILinearSolver() = default;

    // принимает матрицу коэффициентов и столбец свободных членов
    virtual Matrix Solve(const Matrix& coefficients, const Matrix& rightPart) const = 0;
};

// решает систему методом Гаусса с обратной подстановкой
class GaussianSolver : public ILinearSolver
{
public:
    Matrix Solve(const Matrix& coefficients, const Matrix& rightPart) const override;
};

// решает систему методом Гаусса-Жордана
class GaussJordanSolver : public ILinearSolver
{
public:
    Matrix Solve(const Matrix& coefficients, const Matrix& rightPart) const override;
};

double Determinant(const Matrix& matrix);
Matrix Inverse(const Matrix& matrix);
