
#include "Matrices.h"
#include <stdexcept>

// Matrix constructor
Matrices::Matrix::Matrix(int _rows, int _cols)
{
    rows = _rows;
    cols = _cols;

    a.resize(rows, vector<double>(cols, 0.0));
}

// Matrix addition
Matrices::Matrix Matrices::operator+(const Matrix& a, const Matrix& b)
{
    if (a.getRows() != b.getRows() ||
        a.getCols() != b.getCols())
    {
        throw invalid_argument("Matrix dimensions do not match.");
    }

    Matrix result(a.getRows(), a.getCols());

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < a.getCols(); j++)
        {
            result(i, j) = a(i, j) + b(i, j);
        }
    }

    return result;
}

// Matrix multiplication
Matrices::Matrix Matrices::operator*(const Matrix& a, const Matrix& b)
{
    if (a.getCols() != b.getRows())
    {
        throw invalid_argument("Invalid matrix dimensions.");
    }

    Matrix result(a.getRows(), b.getCols());

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < b.getCols(); j++)
        {
            for (int k = 0; k < a.getCols(); k++)
            {
                result(i, j) += a(i, k) * b(k, j);
            }
        }
    }

    return result;
}

// Matrix equality
bool Matrices::operator==(const Matrix& a, const Matrix& b)
{
    if (a.getRows() != b.getRows() ||
        a.getCols() != b.getCols())
    {
        return false;
    }

    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < a.getCols(); j++)
        {
            if (a(i, j) != b(i, j))
                return false;
        }
    }

    return true;
}

// Matrix inequality
bool Matrices::operator!=(const Matrix& a, const Matrix& b)
{
    return !(a == b);
}

// Output matrix
ostream& Matrices::operator<<(ostream& os, const Matrix& a)
{
    for (int i = 0; i < a.getRows(); i++)
    {
        for (int j = 0; j < a.getCols(); j++)
        {
            os << a(i, j);

            if (j < a.getCols() - 1)
                os << " ";
        }

        os << endl;
    }

    return os;
}

// Rotation matrix
Matrices::RotationMatrix::RotationMatrix(double theta)
    : Matrix(2, 2)
{
    (*this)(0, 0) = cos(theta);
    (*this)(0, 1) = -sin(theta);
    (*this)(1, 0) = sin(theta);
    (*this)(1, 1) = cos(theta);
}

// Scaling matrix
Matrices::ScalingMatrix::ScalingMatrix(double scale)
    : Matrix(2, 2)
{
    (*this)(0, 0) = scale;
    (*this)(0, 1) = 0;
    (*this)(1, 0) = 0;
    (*this)(1, 1) = scale;
}

// Translation matrix
Matrices::TranslationMatrix::TranslationMatrix(
    double xShift, double yShift, int nCols)
    : Matrix(2, nCols)
{
    for (int j = 0; j < nCols; j++)
    {
        (*this)(0, j) = xShift;
        (*this)(1, j) = yShift;
    }
}
