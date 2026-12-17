#include "Matrix.hpp"

#include <charconv>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace
{

// читает целый положительный размер и проверяет, что разобрано всё слово
bool ReadSize(std::istream& input, std::size_t& size)
{
    std::string text;
    if (!(input >> text))
        return false;

    const char* end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, size);
    if (result.ec == std::errc{} && result.ptr == end && size > 0)
        return true;

    input.setstate(std::ios::failbit);
    return false;
}

// читает размеры и затем заполняет строки по порядку
std::vector<std::vector<double>> ReadRows(std::istream& input)
{
    std::size_t rowCount = 0;
    std::size_t columnCount = 0;
    if (!ReadSize(input, rowCount) || !ReadSize(input, columnCount))
        return {};

    std::vector<std::vector<double>> rows;
    for (std::size_t row = 0; row < rowCount; ++row)
    {
        rows.emplace_back();
        for (std::size_t column = 0; column < columnCount; ++column)
        {
            std::string text;
            if (!(input >> text))
                return {};

            std::istringstream number(text);
            number.imbue(input.getloc());
            double value = 0.0;
            if (!(number >> value) || !number.eof())
            {
                input.setstate(std::ios::failbit);
                return {};
            }
            rows.back().push_back(value);
        }
    }
    return rows;
}

}

// проверяет, что в матрице есть элементы и все строки одной длины
Matrix::Matrix(const std::vector<std::vector<double>>& rows) : _rows(rows)
{
    if (GetColumnCount() == 0)
        throw std::invalid_argument("Матрица должна содержать хотя бы одну строку и один столбец");

    for (const auto& row : _rows)
    {
        if (row.size() != GetColumnCount())
            throw std::invalid_argument("Все строки матрицы должны иметь одинаковую длину");
    }
}

// принимает строки в фигурных скобках, в том числе для матрицы-столбца
Matrix::Matrix(std::initializer_list<std::vector<double>> rows)
    : Matrix(std::vector<std::vector<double>>(rows))
{
}

// заполняет нулями матрицу для результата вычислений
Matrix::Matrix(std::size_t rowCount, std::size_t columnCount)
{
    if (rowCount == 0 || columnCount == 0)
        throw std::invalid_argument("Матрица должна содержать хотя бы одну строку и один столбец");
    _rows.resize(rowCount, std::vector<double>(columnCount, 0.0));
}

// ставит единицы на главную диагональ нулевой матрицы
Matrix Matrix::Identity(std::size_t size)
{
    Matrix result(size, size);
    for (std::size_t index = 0; index < size; ++index)
        result._rows[index][index] = 1.0;
    return result;
}

// создаёт матрицу из потока и сообщает об ошибке чтения
Matrix Matrix::Read(std::istream& input)
{
    const auto rows = ReadRows(input);
    if (rows.empty())
        throw std::invalid_argument("Не удалось прочитать размеры или элементы матрицы");
    return Matrix(rows);
}

// заменяет матрицу только после чтения всех элементов
std::istream& operator>>(std::istream& input, Matrix& matrix)
{
    const auto rows = ReadRows(input);
    if (!rows.empty())
        matrix = Matrix(rows);
    return input;
}

// выводит подпись и элементы матрицы в переданный поток
void Matrix::print_matrix(const std::string& label, std::ostream& output) const
{
    output << label << '\n';
    for (const auto& row : _rows)
    {
        for (double value : row)
            output << value << ' ';
        output << '\n';
    }
    output << '\n';
}

std::size_t Matrix::GetRowCount() const
{
    return _rows.size();
}

// берёт длину первой строки, если матрица содержит строки
std::size_t Matrix::GetColumnCount() const
{
    if (_rows.empty()) return 0;
    return _rows.front().size();
}

// проверяет индексы перед чтением элемента
double Matrix::GetElement(std::size_t row, std::size_t column) const
{
    CheckIndices(row, column);
    return _rows[row][column];
}

// проверяет индексы перед записью элемента
void Matrix::SetElement(std::size_t row, std::size_t column, double value)
{
    CheckIndices(row, column);
    _rows[row][column] = value;
}

// прибавляет к копии первой матрицы элементы второй по тем же индексам
Matrix Matrix::Add(const Matrix& other) const
{
    CheckSameSize(other);

    Matrix result(_rows);
    for (std::size_t row = 0; row < GetRowCount(); ++row)
    {
        for (std::size_t column = 0; column < GetColumnCount(); ++column)
            result._rows[row][column] += other._rows[row][column];
    }
    return result;
}

// меняет знак элементов второй матрицы и прибавляет её к первой
Matrix Matrix::Subtract(const Matrix& other) const
{
    CheckSameSize(other);
    return Add(other.Scale(-1.0));
}

// умножает каждый элемент копии матрицы на число
Matrix Matrix::Scale(double factor) const
{
    Matrix result(_rows);
    for (auto& row : result._rows)
    {
        for (double& value : row)
            value *= factor;
    }
    return result;
}

// заполняет ячейки результата суммами произведений строки и столбца
Matrix Matrix::Multiply(const Matrix& other) const
{
    if (GetColumnCount() != other.GetRowCount())
        throw std::invalid_argument("Число столбцов первой матрицы должно совпадать с числом строк второй");

    Matrix result(GetRowCount(), other.GetColumnCount());
    for (std::size_t row = 0; row < result.GetRowCount(); ++row)
    {
        for (std::size_t column = 0; column < result.GetColumnCount(); ++column)
        {
            for (std::size_t index = 0; index < GetColumnCount(); ++index)
                result._rows[row][column] += _rows[row][index] * other._rows[index][column];
        }
    }
    return result;
}

// переносит каждый элемент, меняя индексы строки и столбца местами
Matrix Matrix::Transpose() const
{
    Matrix result(GetColumnCount(), GetRowCount());
    for (std::size_t row = 0; row < GetRowCount(); ++row)
    {
        for (std::size_t column = 0; column < GetColumnCount(); ++column)
            result._rows[column][row] = _rows[row][column];
    }
    return result;
}

Matrix Matrix::operator+(const Matrix& other) const
{
    return Add(other);
}

Matrix Matrix::operator-(const Matrix& other) const
{
    return Subtract(other);
}

Matrix Matrix::operator*(const Matrix& other) const
{
    return Multiply(other);
}

Matrix Matrix::operator*(double factor) const
{
    return Scale(factor);
}

Matrix operator*(double factor, const Matrix& matrix)
{
    return matrix.Scale(factor);
}

// выбрасывает исключение, если индекс выходит за границы матрицы
void Matrix::CheckIndices(std::size_t row, std::size_t column) const
{
    if (row >= GetRowCount() || column >= GetColumnCount())
        throw std::out_of_range("Индекс строки или столбца выходит за границы матрицы");
}

// выбрасывает исключение, если отличаются число строк или число столбцов
void Matrix::CheckSameSize(const Matrix& other) const
{
    if (GetRowCount() != other.GetRowCount() || GetColumnCount() != other.GetColumnCount())
        throw std::invalid_argument("Матрицы должны иметь одинаковые размеры");
}
