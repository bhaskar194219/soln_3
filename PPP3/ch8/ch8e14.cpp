/*
Design and implement a Money class for calculations involving
dollars and cents where arithmetic has to be accurate to the last cent
using the 4/5 rounding rule (.5 of a cent rounds up; anything less
than .5 rounds down).
Represent a monetary amount as a number of
cents in a long int, but input and output as dollars and cents, e.g.,
$123.45. Do not worry about amounts that don’t fit into a long int.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cmath>
using std::abs;

inline void error (const std::string& s) {
    throw std::runtime_error (s);
}

class Money {
//rounding rule, 0.1 to 0.4 round down, 0.5 or more round up
private: 
    long int cents;

public:

    Money(): cents{0} {}; //default constructor
    double get_amt() const;
    Money (double amt); //constructor
    Money (long int c): cents{c} {};
    long int get_cents () const {return cents;}

};

Money::Money(double amt) {
    //we take input in cents, multiply by 100 and round and store
    long int int_part = amt*100; //rounds down
    double frac_part = abs(amt*100) - abs(int_part);
    if (frac_part >= 0.5 && amt >= 0 ) int_part++;
    if (frac_part >= 0.5 && amt < 0) int_part--;
    cents = int_part;
}

double Money::get_amt() const {
    return cents/100.0;

}

std::ostream& operator<< (std::ostream& os, const Money& m) {
    double d = m.get_amt();
    long int leftover_cents = m.get_cents()%100;
    long int dollars = static_cast<long int>(d);  
       
    
    os << '$';
    if (dollars == 0 && leftover_cents < 0) {
        os << '-';
    } 
    os << dollars << '.' ;
    (abs(leftover_cents) >= 10) ? (os << abs(leftover_cents)) : (os << '0' << abs(leftover_cents));
    
    return os;
}

bool operator== (const Money& m1, const Money& m2) {
    return (m1.get_cents() == m2.get_cents());
}

bool operator!= (const Money& m1, const Money& m2) {
    return (!(m1 == m2));
}

Money operator+ (const Money& m1, const Money& m2) {
    return {m1.get_cents() + m2.get_cents()};
}

Money operator- (const Money& m1, const Money& m2) {
    return {m1.get_cents() - m2.get_cents()};
}

Money operator* (const Money& m1, double d) {
    return {m1.get_amt() * d};
}

Money operator/ (const Money& m1, double d) {
    if (d == 0) error("Dividing by zero");
    return {m1.get_amt() /d};
}

int main () {
    Money a {static_cast<long int> (-12)};
    Money b {143.64};
    Money c = b - a;
    std::cout << a << ' ' <<  b << ' ' << c << '\n';
    return 0;


}


