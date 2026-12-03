/*
1. Define class Matrix to represent a two-dimensional matrix of doubles.
2. A constructor should take two integer arguments specifying the
   number of rows and columns, e.g.,Matrix{3,4} has 3 rows and 4
   columns. 
3. Provide Matrix with operators = (assignment), == (equality),
   [ ] (sub-script), and + (addition of corresponding elements). 
   The subscript operator should take a pairs of indices, e.g., m[2,3] yields
   the element 3 of the 2nd row. 
   Indexing should be zero-based. 
   Range check your indices. 
4. Reject operations on two Matrices with different dimensions. 
5. If your compiler doesn’t allow multiple arguments for [], use ( ) instead. 
6. Store the elements of your Matrix in a single vector.
7. Test Matrix.

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

using std::cout;
using std::cin;
using std::vector;
using std::string;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

class Matrix {
private:
    int rows = 1;
    int columns = 1;
    vector<double> values;
public:
    Matrix(int r, int c);
    Matrix(): rows{1}, columns{1}, values(1, 0.0) {} //Default constructor
    int get_rows () const {return rows;}
    int get_columns () const {return columns;}  
    double& operator() (int row, int col); 
    double operator()(int row, int col) const;
    Matrix& operator= (const Matrix& m1);
    bool operator== (const Matrix& m1) const;
    bool operator!= (const Matrix& m1) const;
    Matrix operator+ (const Matrix& m1) const;
    void print_matrix () const;
};

double Matrix::operator()(int row, int col) const {
    if (row >= rows || col >= columns || row < 0 || col < 0) error("Invalid position selected");
    return values[row * columns + col];
}

void Matrix::print_matrix() const {
    for (int i = 0; i < get_rows()*get_columns(); i++) {
        if (i != 0 && i%columns == 0) cout << "\n";
        cout << values[i] << ' ';
    }
}

Matrix Matrix::operator+ (const Matrix& m1) const {
    if (rows != m1.get_rows() || columns != m1.get_columns()) error("Incompatible dimensions\n");
    Matrix sum(rows, columns);
    for (int i = 0; i < rows*columns; i++) {
        sum.values[i] = values[i] +  m1.values[i];
    }
    return sum;
}

Matrix& Matrix::operator= (const Matrix& m1) {
    values = m1.values;
    rows = m1.get_rows();
    columns = m1.get_columns(); 
    return *this;
}

bool Matrix::operator==(const Matrix& m1) const {
    if (rows != m1.get_rows() || columns != m1.get_columns()) return false;
    for (int i = 0; i < rows*columns;  i++) {
        if (values[i] != m1.values[i]) return false;
    }
    return true;
}

bool Matrix::operator!=(const Matrix& m1) const {
    return (!(*this == m1)); //*this is a self reference
}

double& Matrix::operator()(int row, int col) { //int row, int col, means compiler will read [1,3] for you!
   //NO, you shouldn't use cin here, it will be passed by argument
    if (row >= rows || col >= columns || row < 0 || col < 0 ) error("Invalid position selected");
    //[0,0][0,1][0,2][0,3][1,0][1,1][1,2][1,3][2,0][2,1][2,2][2,3]
    int position = (row)*columns + col;
    return values[position];

}

Matrix::Matrix(int r, int c) {
    if (r < 1 || c < 1) {
        error("Invalid dimensions");
    }
    rows = r;
    columns = c;
    values.resize(rows*columns, 0.0);
}

int main () {
    Matrix a(3,3);
    a(0,0) = 1;
    a(1,1) = 1;
    a(2,2) = 1;
    a.print_matrix();
    
    cout << "\n\n";

    Matrix b(3,3);
    b(0,2) = 2;
    b(2,0) = 5;
    b(2,1) = 3;
    b(1,2) = 7;
    b.print_matrix();

    cout << "\n\n";

    Matrix c = a + b;
    c.print_matrix();

    return 0;
}