/*
Try your solution to exercise 2 with some "Number"s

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
    Number operator/ (const Number& b) const;
    Number operator% (const Number& b) const;
    Number& operator+= (const Number& b) {
        val += b.get_val();
        return *this;
    }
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

template <Numeric T, Numeric U>
auto operator* (const Number<T>& a, const Number<U>& b) {
    using common_type = decltype(a.get_val()*b.get_val());
    return (Number<common_type> (a.get_val()*b.get_val()));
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


template <typename T, typename U>
auto get_sum (const vector<T>& vt,const vector<U>& vu) { //auto since we can't really know beforehand what will T*U result in, it could be double, but operator overloading also exists, so yeah
    if (vt.empty() || vu.empty()) error ("Vectors cannot be empty\n");
    
    using result_type = decltype(vt[0]*vu[0]);

    result_type sum {};

    size_t min = (vt.size() > vu.size()) ? vu.size() : vt.size();

    //May not compile for operators whose * is not defined
        for (size_t i = 0; i < min; i++) { //may throw exception
            sum += vu.at(i)*vt.at(i); //may throw
        }
    
    return sum;
}

int main () {
    vector<Number<int>> vt = {1,2,4};
    vector<Number<double>> vu = {1.0, 2.0, 0.5};
    cout << get_sum(vt, vu) << '\n';

    return 0;
}