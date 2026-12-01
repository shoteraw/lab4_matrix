#pragma once

class Matrix {
public:
    Matrix();
    Matrix(int rows, int cols);
    Matrix(const Matrix& other);
    Matrix& operator=(const Matrix& other);
    ~Matrix();

    int get(int row, int col) const;
    void set(int row, int col, int value);
    void fillRandom();
    void print() const;

private:
    void allocate(int rows, int cols);
    void copyFrom(const Matrix& other);
    void freeMemory();

    int** data_;
    int rows_;
    int cols_;
};
