#pragma once

#include <cstddef>
#include <initializer_list>
#include <iosfwd>
#include <string>
#include <vector>

// хранит прямоугольную матрицу и выполняет операции над ней
class Matrix
{
public:
    explicit Matrix(const std::vector<std::vector<double>>& rows);
    explicit Matrix(std::initializer_list<std::vector<double>> rows);
    static Matrix Identity(std::size_t size);
    static Matrix Read(std::istream& input);

    std::size_t GetRowCount() const;
    std::size_t GetColumnCount() const;
    double GetElement(std::size_t row, std::size_t column) const;
    void SetElement(std::size_t row, std::size_t column, double value);

    Matrix Add(const Matrix& other) const;
    Matrix Subtract(const Matrix& other) const;
    Matrix Scale(double factor) const;
    Matrix Multiply(const Matrix& other) const;
    Matrix Transpose() const;
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(const Matrix& other) const;
    Matrix operator*(double factor) const;
    void print_matrix(const std::string& label, std::ostream& output) const;

private:
    Matrix(std::size_t rowCount, std::size_t columnCount);
    void CheckIndices(std::size_t row, std::size_t column) const;
    void CheckSameSize(const Matrix& other) const;

    std::vector<std::vector<double>> _rows;
};

Matrix operator*(double factor, const Matrix& matrix);
std::istream& operator>>(std::istream& input, Matrix& matrix);
