/*
Define a class Int having a single member of class int. Define                   //ie type int
constructors, assignment, and operators +, −, *, / for it. Test it, and
improve its design as needed (e.g., define operators << and >> for
convenient I/O).

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

class Int {
private:
    int val;
public:
    int& get_val () {return val;}; //can modify
    const int& get_val() const {return val;} //read only
    
    Int(): val{0} {} //default constructor
    Int(const int& a): val{a} {} //constructor
    
    Int& operator= (const Int& b);
    Int operator+ (const Int& b) const;
    Int operator- (const Int& b) const;
    Int operator* (const Int& b) const;
    Int operator/ (const Int& b) const;

};

Int& Int::operator= (const Int& b)  {
        val = b.get_val();
        return *this;
    }

Int Int::operator+ (const Int& b) const {
    Int a;
    a.val += b.get_val() + val;
    return a;
}

Int Int::operator- (const Int& b) const {
    Int a;
    a.val += val - b.val;
    return a;
}

Int Int::operator* (const Int& b) const {
    Int a;
    a.val += val*b.get_val();
    return a;
}

Int Int::operator/ (const Int& b) const {
    if (b.get_val() == 0) error("Dividing by zero");
    Int a;
    a.val += val/b.get_val();
    return a;
}

std::istream& operator>> (std::istream& is, Int& a) {
    is >> a.get_val();
    return is;
}

std::ostream& operator<< (std::ostream& os, const Int& a) {
    os << a.get_val();
    return os;
}

int main () {
    Int a = {21};
    Int b = {2};
    cout << "a: " << a << " b: " << b << " a*b: " << a*b << '\n';
 

    return 0;
}