#pragma once
#include "matrix.h"

class RectangularMatrix : public Matrix {
    public:
        RectangularMatrix(int rows, int columns);
        RectangularMatrix(int rows, int columns, const int* elements);
        RectangularMatrix(const RectangularMatrix& other) = default;
        RectangularMatrix& operator=(const RectangularMatrix& other) = default;

        int getRows() const override;
        int getColumns() const override;
        int getElement(int row, int col) const;
        RectangularMatrix setElement(int row, int col, int value) const;
        RectangularMatrix transpose() const;

    protected:
        virtual void writeTo(std::ostream& out) const override;
        virtual void readFrom(std::istream& in) override;

    private:
        int rows;
        int columns;
        void checkIndex(int row, int col) const;
        using Matrix::operator[];
};

void demonstrateRectangularMatrix();