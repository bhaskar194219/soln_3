/*
Implement a row(i) member function that returns a vector that is a
copy of the ith row. Implement a column(i) member function that
returns a vector that is a copy of the ith column

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <initializer_list>
#include <algorithm>

using std::cout;
using std::cin;
using std::vector;
using std::string;

//Matrix multiplication, multiply with integer, initializer_list

inline void error (const string& s) {
    throw std::runtime_error(s);
}

class Matrix {
private:
    int rows = 1;
    int columns = 1;
    vector<double> values;
public:
   
    Matrix(int r, int c); //Constructing using dimensions
    Matrix(std::initializer_list<std::initializer_list<double>> list); //Constructing using initializer list
    Matrix(): rows{1}, columns{1}, values(1, 0.0) {} //Default constructor


    int get_rows () const {return rows;}
    int get_columns () const {return columns;}  

    double& operator() (int row, int col); 
    double operator()(int row, int col) const;
    Matrix& operator= (const Matrix& m1);
    bool operator== (const Matrix& m1) const;
    bool operator!= (const Matrix& m1) const;
    Matrix operator+ (const Matrix& m1) const;
    Matrix operator- (const Matrix& m1) const;
    Matrix operator* (const Matrix& m1) const;
    Matrix operator+= (const Matrix& m1);
    Matrix operator* (int n) const;
    vector <double> row (int i) const;
    vector <double> col (int i) const;


    // Declare the stream operators as friends
    friend std::ostream& operator<< (std::ostream& os, const Matrix& m1);
    friend std::istream& operator>> (std::istream& is, Matrix& m1);
};

vector <double> Matrix::row (int i) const{
    vector<double> row_copy;
    for(int k = 0; k < columns; k++) {
        row_copy.push_back((*this)(i, k));
    }
    return row_copy;
}

vector <double> Matrix::col (int i) const {
    vector<double> col_copy;
    for (int k = 0; k < rows; k++) {
        col_copy.push_back((*this)(k, i));
    }
    return col_copy;
} 

Matrix Matrix::operator*(int n) const {
    Matrix C = (*this);
    for(double& d: C.values) {
        d *= n;
    }
    return C;
}

Matrix Matrix::operator+=(const Matrix& m1) {
    (*this) = (*this) + m1;
    return *this;
}

Matrix Matrix::operator*(const Matrix& m1) const {
    /*
    The number of columns in the 1st matrix must equal the number of rows in the 2nd matrix.
    The resulting Matrix C will have the size (m, n) (rows of the 1st, columns of the 2nd).
    */
    if (columns != m1.rows) error("Incompatible for multiplication");
    Matrix C (rows, m1.columns);
    int r =  rows;
    int c = m1.columns;

    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            //Another loop to calculate result
            C (i, j) = 0;
            for (int z = 0; z < columns; z++ ){
                //1st matrix is (*this)
                C(i, j) += (*this) (i, z) * m1(z, j);
            }
        }
    }
    return C;
}

Matrix::Matrix(std::initializer_list<std::initializer_list<double>> list) {
    int m_rows = list.size(), m_cols = 0;

    auto row_ptr = list.begin(); //Points to 1st element
    m_cols = (*row_ptr).size();

    for (const auto& row: list) { //In place of type, we wrote "auto", because that's shorter than naming actual types
        if (row.size() != m_cols) error("Inconsistent column width");
        for (const auto&col: row) {
            values.push_back(static_cast<double>(col));
        }
    }
    rows = m_rows; columns = m_cols;
}

std::istream& operator>> (std::istream& is, Matrix& m1) {
    for (int i = 0; i < m1.get_rows()*m1.get_columns(); i++) {
        is >> m1.values[i];
    }
    return is;
}


std::ostream& operator<< (std::ostream& os, const Matrix& m1) {
    for (int i = 0; i < m1.rows*m1.columns; i++) {
        if (i != 0 && i%m1.columns == 0) os << "\n";
        os << m1.values[i] << ' ';
    }
    os << "\n\n";
    return os;
}

double Matrix::operator()(int row, int col) const {
    if (row >= rows || col >= columns || row < 0 || col < 0) error("Invalid position selected");
    return values[row * columns + col];
}

Matrix Matrix::operator- (const Matrix& m1) const {
    if (rows != m1.get_rows() || columns != m1.get_columns()) error("Incompatible dimensions\n");
    Matrix sum(rows, columns);
    for (int i = 0; i < rows*columns; i++) {
        sum.values[i] = values[i] -  m1.values[i];
    }
    return sum;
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
    Matrix a{{1,0,0}, {0,1,0}, {0,0,1}};
    Matrix b{{1,2,3}, {3,2,1}, {4,5,6}};
    
    vector<double> b2 = b.row(2);
    vector<double> a1 = a.col(0);
    for (double a: b2) {
        cout << a << ' ';
    }
    cout << '\n';
    for (double b4: a1) {
        cout << b4 << ' ';
    }
    cout << '\n';


    return 0;
}