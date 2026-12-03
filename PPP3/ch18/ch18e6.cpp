/*
Repeat the previous exercise, but with a class Number<T> where T
can be any numeric type. Try adding % to Number and see what
happens when you try to use % for Number<double> and
Number<int>.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <concepts>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <Numeric T>
class Number {
private:
    T val;
public:
    T& get_val () {return val;}; //can modify
    const T& get_val() const {return val;} //read only
    
    Number(): val{0} {} //default constructor
    Number(const T& a): val{a} {} //constructor
    
    Number& operator= (const Number& b);
    Number operator+ (const Number& b) const;
    Number operator- (const Number& b) const;
    Number operator* (const Number& b) const;
    Number operator/ (const Number& b) const;
    Number operator% (const Number& b) const;

};


template<Numeric T>
Number<T> Number<T>::operator% (const Number<T>& b) const {
    Number c;
    T n = b.get_val();
    T a = val;
    if (n == 0) error("Dividing by zero");
    
    c.val +=  a - (n * (static_cast<int>(a/n)) );
    return c;
}

template <Numeric T>
Number<T>& Number<T>::operator= (const Number<T>& b)  {
        val = b.get_val();
        return *this;
    }

template <Numeric T>
Number<T> Number<T>::operator+ (const Number<T>& b) const {
    Number a;
    a.val += b.get_val() + val;
    return a;
}

template <Numeric T>
Number<T> Number<T>::operator- (const Number<T>& b) const {
    Number a;
    a.val += val - b.val;
    return a;
}

template <Numeric T>
Number<T> Number<T>::operator* (const Number<T>& b) const {
    Number a;
    a.val += val*b.get_val();
    return a;
}

template <Numeric T>
Number<T> Number<T>::operator/ (const Number<T>& b) const {
    if (b.get_val() == 0) error("Dividing by zero");
    Number a;
    a.val += val/b.get_val();
    return a;
}

template <Numeric T>
std::istream& operator>> (std::istream& is, Number<T>& a) {
    is >> a.get_val();
    return is;
}

template <Numeric T>
std::ostream& operator<< (std::ostream& os, const Number<T>& a) {
    os << a.get_val();
    return os;
}

int main () {
    Number<double> b = {2.1};
    Number<double> a = {4.3};

    Number<int> a1 = {5};
    Number<int> b1 = {2};

    cout << "a%b: " << a%b << '\n' << "a1%b1: " << a1%b1 << '\n';

 

    return 0;
}