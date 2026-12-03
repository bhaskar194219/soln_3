/*
Design and implement a rational number class, Rational. A rational
number has two parts: a numerator and a denominator, for example,
5/6 (five-sixths, also known as approximately .83333). Look up the
definition if you need to. Provide assignment, addition, subtraction,
multiplication, division, and equality operators. Also, provide a
conversion to double. Why would people want to use a Rational
class?

*/
#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}


long long int GCD (long long int m,long long int n)
{ long long int r;
if (m==0 && n==0) return 0;
else if (m==0 && n!=0) return n;
else if (m!=0 && n==0) return m;
else if (m!=0 && n!=0) {
for (;;) {
r=m%n;
if (r==0) { return n;}
else if (r!=0) { m=n; n=r; } } } 
return 1;}


class Rational {
private:
    long long int numerator;
    long long int denominator; //can't be 0

public: 
    Rational(long long int num, long long int den);
    bool is_valid(long long int num, long long int den) const;
    long long int find_num () const {return numerator;}
    long long int find_den() const {return denominator;}
    operator double() const {
        return static_cast<double>(numerator) / denominator;
    }
    
};

Rational::Rational(long long int num, long long int den) {
    if (!is_valid(num, den)) error("Invalid input\n");

    // Fix signs: If denominator is negative, flip both signs
    if (den < 0) {
        num = -num;
        den = -den;
    }
    
    // Simplify using your GCD logic immediately!
    long long int gcd = GCD(std::abs(num), std::abs(den));
    numerator = num / gcd;
    denominator = den / gcd;

}

bool Rational::is_valid (long long int num, long long int den) const {
    return (den != 0);
}

bool operator== (const Rational& r1,const Rational& r2) {
    return (r1.find_num() == r2.find_num() && r1.find_den() == r2.find_den());
}

bool operator!= (const Rational& r1, const Rational& r2) {
    return (!(r1 == r2));
}



Rational operator+ (const Rational& r1, const Rational& r2) {
    long long int final_num = 0, final_den = 0;
    
    final_num = r1.find_num()*r2.find_den() + r2.find_num()*r1.find_den();
    final_den = r1.find_den()*r2.find_den();

    return{final_num, final_den};

}


Rational operator- (const Rational& r1, const Rational& r2) {
    long long int final_num = 0, final_den = 0;
    
    final_num = r1.find_num()*r2.find_den() - r2.find_num()*r1.find_den();
    final_den = r1.find_den()*r2.find_den();


    return{final_num, final_den};

}

Rational operator* (const Rational& r1, const Rational& r2) {
    long long int final_num = 0, final_den = 0;
    
    final_num = r1.find_num()*r2.find_num();
    final_den = r1.find_den()*r2.find_den();


    return{final_num, final_den};

}

Rational operator/ (const Rational& r1, const Rational& r2) {
    long long int final_num = 0, final_den = 0;
    
    final_num = r1.find_num()*r2.find_den();
    final_den = r1.find_den()*r2.find_num();

    return{final_num, final_den};

}

//We may want to use this to ensure we are dealing with rational numbers only, and for avoiding loss of precision due to floating point variables

int main () {

    return 0;
}