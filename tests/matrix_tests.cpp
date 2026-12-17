// проверяет матричные операции, чтение, вывод, определитель, обратную матрицу и решатели
#include "MatrixLibrary.hpp"

#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

TEST(MatrixTest, RejectsInvalidRowsAndIndices)
{
    const Matrix matrix({{1, 2}, {3, 4}});

    EXPECT_THROW(Matrix({{1, 2}, {3}}), std::invalid_argument);
    EXPECT_THROW(matrix.GetElement(2, 0), std::out_of_range);
}

TEST(MatrixTest, ComputesWithRectangularMatrices)
{
    const Matrix first({{1, 2, 3}, {4, 5, 6}});
    const Matrix second({{2, 0, 1}, {3, 1, 2}});
    const Matrix transposed = second.Transpose();
    const Matrix product = first.Multiply(transposed);

    EXPECT_DOUBLE_EQ(first.Add(second).GetElement(1, 2), 8.0);
    EXPECT_DOUBLE_EQ(first.Subtract(second).GetElement(0, 0), -1.0);
    EXPECT_DOUBLE_EQ(first.Scale(0.5).GetElement(1, 1), 2.5);
    EXPECT_EQ(transposed.GetRowCount(), 3u);
    EXPECT_EQ(transposed.GetColumnCount(), 2u);
    EXPECT_DOUBLE_EQ(product.GetElement(0, 0), 5.0);
    EXPECT_DOUBLE_EQ(product.GetElement(1, 1), 29.0);
    EXPECT_DOUBLE_EQ(first.GetElement(1, 1), 5.0);
    EXPECT_THROW(first.Multiply(second), std::invalid_argument);
}

TEST(MatrixTest, ArithmeticOperatorsUseMatrixOperations)
{
    const Matrix first({{1, 2, 3}, {4, 5, 6}});
    const Matrix second({{2, 0, 1}, {3, 1, 2}});
    const Matrix transposed = second.Transpose();

    EXPECT_DOUBLE_EQ((first + second).GetElement(1, 2), 8.0);
    EXPECT_DOUBLE_EQ((first - second).GetElement(0, 0), -1.0);
    EXPECT_DOUBLE_EQ((first * transposed).GetElement(1, 1), 29.0);
    EXPECT_DOUBLE_EQ((first * 0.5).GetElement(1, 1), 2.5);
    EXPECT_DOUBLE_EQ((0.5 * first).GetElement(1, 1), 2.5);
    EXPECT_THROW((first * second), std::invalid_argument);
}

TEST(MatrixTest, ReadsConsecutiveMatricesFromStream)
{
    std::istringstream input("2 3\n1 2.5 3\n4 5 -6\n1 1 7");
    const Matrix first = Matrix::Read(input);
    Matrix second({{0}});

    ASSERT_TRUE(input >> second);
    EXPECT_EQ(first.GetRowCount(), 2u);
    EXPECT_EQ(first.GetColumnCount(), 3u);
    EXPECT_DOUBLE_EQ(first.GetElement(0, 1), 2.5);
    EXPECT_DOUBLE_EQ(first.GetElement(1, 2), -6.0);
    EXPECT_DOUBLE_EQ(second.GetElement(0, 0), 7.0);
}

TEST(MatrixTest, RejectsMalformedInputWithoutChangingMatrix)
{
    Matrix matrix({{9}});
    std::istringstream truncated("2 2\n1 2 3");
    std::istringstream fractionalSize("1 1.5\n7");
    std::istringstream negativeSize("-1 2");
    std::istringstream malformedValue("1 1\n7abc");

    truncated >> matrix;
    EXPECT_TRUE(truncated.fail());
    EXPECT_EQ(matrix.GetRowCount(), 1u);
    EXPECT_EQ(matrix.GetColumnCount(), 1u);
    EXPECT_DOUBLE_EQ(matrix.GetElement(0, 0), 9.0);
    EXPECT_THROW(Matrix::Read(fractionalSize), std::invalid_argument);
    EXPECT_THROW(Matrix::Read(negativeSize), std::invalid_argument);
    EXPECT_THROW(Matrix::Read(malformedValue), std::invalid_argument);
}

TEST(MatrixTest, IdentityPreservesMatrixWhenMultiplied)
{
    const Matrix matrix({{1, 2, 3}, {4, 5, 6}});
    const Matrix result = matrix.Multiply(Matrix::Identity(3));

    for (std::size_t row = 0; row < matrix.GetRowCount(); ++row)
    {
        for (std::size_t column = 0; column < matrix.GetColumnCount(); ++column)
            EXPECT_DOUBLE_EQ(result.GetElement(row, column), matrix.GetElement(row, column));
    }
    EXPECT_THROW(Matrix::Identity(0), std::invalid_argument);
}

TEST(MatrixTest, PrintsToProvidedStream)
{
    const Matrix matrix({{1, 2}, {3, 4}});
    std::ostringstream output;

    matrix.print_matrix("A", output);

    EXPECT_EQ(output.str(), "A\n1 2 \n3 4 \n\n");
}

namespace
{

void CheckSolution(const ILinearSolver& solver)
{
    const Matrix coefficients({{0, 2, 1}, {1, -2, -3}, {2, 3, 1}});
    const Matrix rightPart({{3}, {0}, {7}});
    const Matrix solution = solver.Solve(coefficients, rightPart);

    ASSERT_EQ(solution.GetRowCount(), 3u);
    ASSERT_EQ(solution.GetColumnCount(), 1u);
    EXPECT_NEAR(solution.GetElement(0, 0), 1.0, 1e-12);
    EXPECT_NEAR(solution.GetElement(1, 0), 2.0, 1e-12);
    EXPECT_NEAR(solution.GetElement(2, 0), -1.0, 1e-12);
    const Matrix rebuilt = coefficients.Multiply(solution);
    for (std::size_t row = 0; row < rightPart.GetRowCount(); ++row)
        EXPECT_NEAR(rebuilt.GetElement(row, 0), rightPart.GetElement(row, 0), 1e-12);
}

}

TEST(LinearSolverTest, GaussianSolvesSystemWithRowSwap)
{
    CheckSolution(GaussianSolver());
}

TEST(LinearSolverTest, GaussJordanSolvesSystemWithRowSwap)
{
    CheckSolution(GaussJordanSolver());
}

TEST(LinearSolverTest, RejectsInvalidDimensionsAndSystemsWithoutUniqueSolution)
{
    const GaussianSolver gaussian;
    const GaussJordanSolver gaussJordan;
    const Matrix singular({{1, 2}, {2, 4}});
    const Matrix rightPart({{2}, {3}});

    EXPECT_THROW(gaussian.Solve(singular, rightPart), std::domain_error);
    EXPECT_THROW(gaussJordan.Solve(singular, rightPart), std::domain_error);
    EXPECT_THROW(gaussian.Solve(rightPart, rightPart), std::invalid_argument);
    EXPECT_THROW(gaussJordan.Solve(singular, singular), std::invalid_argument);
}

TEST(LinearSolverTest, AcceptsRowsWithDifferentScales)
{
    const Matrix coefficients({{1e-20, 0}, {0, 1e20}});
    const Matrix rightPart({{2e-20}, {3e20}});
    const Matrix solution = GaussianSolver().Solve(coefficients, rightPart);

    EXPECT_NEAR(solution.GetElement(0, 0), 2.0, 1e-12);
    EXPECT_NEAR(solution.GetElement(1, 0), 3.0, 1e-12);
}

TEST(DeterminantTest, AccountsForRowSwapAndSingularity)
{
    EXPECT_NEAR(Determinant(Matrix({{0, 2, 1}, {1, -2, -3}, {2, 3, 1}})), -7.0, 1e-12);
    EXPECT_DOUBLE_EQ(Determinant(Matrix({{1, 2}, {2, 4}})), 0.0);
    EXPECT_DOUBLE_EQ(Determinant(Matrix({{1e-20, 0}, {0, 1e20}})), 1.0);
    EXPECT_THROW(Determinant(Matrix({{1, 2, 3}, {4, 5, 6}})), std::invalid_argument);
}

TEST(DeterminantTest, KeepsSmallNonZeroDeterminant)
{
    const double diagonal = 1.0 + 1e-13;
    const Matrix matrix({{1, 1}, {1, diagonal}});

    EXPECT_DOUBLE_EQ(Determinant(matrix), diagonal - 1.0);
}

TEST(InverseTest, MultipliesToIdentityAfterRowSwap)
{
    const Matrix coefficients({{0, 2, 1}, {1, -2, -3}, {2, 3, 1}});
    const Matrix inverse = Inverse(coefficients);
    const Matrix leftProduct = coefficients * inverse;
    const Matrix rightProduct = inverse * coefficients;
    const Matrix expected = Matrix::Identity(3);

    for (std::size_t row = 0; row < expected.GetRowCount(); ++row)
    {
        for (std::size_t column = 0; column < expected.GetColumnCount(); ++column)
        {
            EXPECT_NEAR(leftProduct.GetElement(row, column), expected.GetElement(row, column), 1e-12);
            EXPECT_NEAR(rightProduct.GetElement(row, column), expected.GetElement(row, column), 1e-12);
        }
    }
    EXPECT_DOUBLE_EQ(Inverse(Matrix({{4}})).GetElement(0, 0), 0.25);
}

TEST(InverseTest, RejectsSingularAndRectangularMatrices)
{
    EXPECT_THROW(Inverse(Matrix({{1, 2}, {2, 4}})), std::domain_error);
    EXPECT_THROW(Inverse(Matrix({{1, 2, 3}, {4, 5, 6}})), std::invalid_argument);
}

TEST(MatrixLibraryTest, RunsDemoThroughPublicHeader)
{
    std::ostringstream output;
    RunDemo(output);
    const std::string text = output.str();
    const std::string expectedSolution = "\n1 \n2 \n-1 \n";

    EXPECT_NE(text.find("Определитель: -7"), std::string::npos);
    EXPECT_NE(text.find("Обратная матрица"), std::string::npos);
    EXPECT_NE(text.find("Решение методом Гаусса" + expectedSolution), std::string::npos);
    EXPECT_NE(text.find("Решение методом Гаусса — Жордана" + expectedSolution), std::string::npos);
}
