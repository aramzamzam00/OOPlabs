#pragma once
#include <iosfwd>

enum class SolveMethod { Gauss, Cramer };
enum class SolveStatus {
    Unique, NoSolution, InfiniteSolutions, NotApplicable,
    Unsupported, InvalidInput, NumericalFailure
};

class Matrix {
    public:
        // Конструкторы
        Matrix();
        explicit Matrix(int newDimension);
        Matrix(int newDimension, const int* newElements);

        // Правило пяти
        virtual ~Matrix();
        Matrix(const Matrix& other);
        Matrix(Matrix&& other);
        Matrix& operator=(const Matrix& other);
        Matrix& operator=(Matrix&& other);

        // геттеры сеттеры
        int getDimension() const;
        Matrix setDimension(int newDimension) const;

        const int* getElements() const;
        Matrix setElements(const int* newElements) const;

        int getElement(int row, int col) const;
        Matrix setElement(int row, int col, int value) const;

        // операции
        Matrix transpose() const;
        Matrix add(const Matrix& other) const;
        Matrix multiply(const Matrix& other) const;
        Matrix multiplyByNumber(int number) const;
        char* formatElements() const;

        //Лаба 2
        Matrix operator+(const Matrix& other) const;
        friend Matrix operator-(const Matrix& leftMatrix, const Matrix& rightMatrix);

        int* operator[](int row);
        const int* operator[](int row) const;

        int operator()() const;

        // Лабораторная 3
        void saveBinary(std::ostream& out) const;
        void loadBinary(std::istream& in);

        friend std::ostream& operator<<(std::ostream& out, const Matrix& matrix);
        friend std::istream& operator>>(std::istream& in, Matrix& matrix);

        virtual SolveStatus solve(const Matrix& a, const double* b, int bSize, double* x, int xSize, SolveMethod method) const;
        virtual int getRows() const;
        virtual int getColumns() const;

    protected:
        virtual void writeTo(std::ostream& out) const;
        virtual void readFrom(std::istream& in);
        static void readValues(std::istream& in, Matrix& values, int rows, int columns, bool binary);

    private:
        int dimension;
        int* elements;
};

bool operator==(const Matrix& leftMatrix, const Matrix& rightMatrix);
bool operator!=(const Matrix& leftMatrix, const Matrix& rightMatrix);
std::ostream& operator<<(std::ostream& ostream, const Matrix& matrix);
std::istream& operator>>(std::istream& istream, Matrix& matrix);