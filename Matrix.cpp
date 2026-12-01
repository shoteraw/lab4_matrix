#include "Matrix.h"

#include <cstdlib>
#include <iostream>
#include <stdexcept>

Matrix::Matrix() : data_(nullptr), rows_(0), cols_(0) {}

Matrix::Matrix(int rows, int cols) : data_(nullptr), rows_(0), cols_(0)
{
    if (rows < 0 || cols < 0) {
        throw std::invalid_argument("Matrix dimensions cannot be negative");
    }
    if (rows == 0 || cols == 0) {
        return;
    }

    allocate(rows, cols);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            data_[i][j] = 0;
        }
    }
}

Matrix::Matrix(const Matrix& other) : data_(nullptr), rows_(0), cols_(0)
{
    copyFrom(other);
}

Matrix& Matrix::operator=(const Matrix& other)
{
    if (this == &other) {
        return *this;
    }

    freeMemory();
    copyFrom(other);
    return *this;
}

Matrix::~Matrix()
{
    freeMemory();
}

int Matrix::get(int row, int col) const
{
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    return data_[row][col];
}

void Matrix::set(int row, int col, int value)
{
    if (row < 0 || row >= rows_ || col < 0 || col >= cols_) {
        throw std::out_of_range("Matrix index is out of range");
    }
    data_[row][col] = value;
}

void Matrix::fillRandom()
{
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            data_[i][j] = std::rand() % 100;
        }
    }
}

void Matrix::print() const
{
    if (data_ == nullptr) {
        std::cout << "(empty matrix)\n";
        return;
    }

    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            std::cout << data_[i][j] << ' ';
        }
        std::cout << '\n';
    }
}

void Matrix::allocate(int rows, int cols)
{
    data_ = new int*[rows];
    for (int i = 0; i < rows; ++i) {
        data_[i] = new int[cols];
    }
    rows_ = rows;
    cols_ = cols;
}

void Matrix::copyFrom(const Matrix& other)
{
    if (other.data_ == nullptr || other.rows_ == 0 || other.cols_ == 0) {
        return;
    }

    allocate(other.rows_, other.cols_);
    for (int i = 0; i < rows_; ++i) {
        for (int j = 0; j < cols_; ++j) {
            data_[i][j] = other.data_[i][j];
        }
    }
}

void Matrix::freeMemory()
{
    if (data_ != nullptr) {
        for (int i = 0; i < rows_; ++i) {
            delete[] data_[i];
        }
        delete[] data_;
    }

    data_ = nullptr;
    rows_ = 0;
    cols_ = 0;
}
