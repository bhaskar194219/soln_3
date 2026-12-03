/*
Define an input operator (>>) that reads monetary amounts with
currency denominations, such as USD1.23 and DKK5.00, into a Money
variable. Also define a corresponding output operator (<<).

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cmath>
using std::abs;

//is 1 DKK is $0.15, or 15 cents , we will keep everything in dollars only

inline void error (const std::string& s) {
    throw std::runtime_error (s);
}

class Money {
//rounding rule, 0.1 to 0.4 round down, 0.5 or more round up
private: 
    long int cents;
    bool USD = false;
    bool DKK = false;

public:
    bool is_usd() const {return USD;}
    bool is_dkk() const {return DKK;}
    Money(): cents{0} {}; //default constructor
    double get_amt() const;
    Money (const std::string& s, double amt); //constructor
    Money (long int c): cents{c}, USD{true} {};
    long int get_cents () const {return cents;}
    void set_amt (const std::string& s, double amt);
};

Money::Money(const std::string& s, double amt) {
    //we take input in cents, multiply by 100 and round and store
    if(s != "$" && s != "DKK") error("Invalid currency");
    if (s == "DKK") {amt *= .15; DKK = true; } 
    else USD = true;
    double actual_cents =  amt*100;
    long int rounded_cents = std::round(actual_cents); //rounds down
    //No rounding this time, we take exact values only
    
    if ( abs(actual_cents - rounded_cents) > 0.0001) { // > 0, to account for floating point imprecision
        error("Amount cannot be exactly represented as cents.");
    }

    cents = rounded_cents;
}

void Money::set_amt(const std::string& s, double amt) {
    // This creates a brand new Money object using your safe constructor, 
    // and overwrites the current object (*this) with it!
    *this = Money(s, amt);
}

double Money::get_amt() const {
    if (USD) return cents/100.0;
    else  return cents/15.0; //1 kroner is 15 cents, so 1 cent is 1/15 kroner

}

//for input stream, just write istream

std::istream& operator>> (std::istream& is,  Money& m) {
    double amt;

    char c1, c2, c3;
    // Read exactly 3 characters, then read the double!, otherwise if no spaces left, it will read it USD1.23 as 1 string
    is >> c1 >> c2 >> c3 >> amt;

    // Standard practice: if the user typed garbage, stop immediately
    if (!is) return is; 

    // Combine the 3 chars into a string
    std::string s = {c1, c2, c3};

    if (s != "USD" && s != "DKK") error("Bad input\n");
    if (s == "USD") s = "$";
    
    m.set_amt(s, amt);
    return is;
}

std::ostream& operator<< (std::ostream& os, const Money& m) {
    
       
    //1 cent = 1/15 kroner
    if (m.is_usd()) {
        double d = m.get_amt();
        long int leftover_cents = m.get_cents()%100;
        long int dollars = static_cast<long int>(d);  
        os << '$';
        if (dollars == 0 && leftover_cents < 0) {
             os << '-';
            } 
        os << dollars << '.' ;
        (abs(leftover_cents) >= 10) ? (os << abs(leftover_cents)) : (os << '0' << abs(leftover_cents));
        }

    else if (m.is_dkk()) {
        double dkk = m.get_amt(); //equivalent kroner
        long int integer_part = static_cast<long int>(dkk);
        long int leftover = (dkk - static_cast<double>(integer_part))*100;
        os << "DKK";
        if (integer_part == 0 && leftover < 0) {
            os << '-';
        }
        os << integer_part << '.';
        (abs(leftover) >= 10) ? (os << abs(leftover)) : (os << '0' << abs(leftover));
    }

    
    return os;
}

bool operator== (const Money& m1, const Money& m2) {
    return (m1.get_cents() == m2.get_cents());
}

bool operator!= (const Money& m1, const Money& m2) {
    return (!(m1 == m2));
}

Money operator+ (const Money& m1, const Money& m2) {
    //will keep in usd, if usd and dkk, we prefer usd
    if (m1.is_usd() || m2.is_usd()) return {m1.get_cents() + m2.get_cents()};
    if (m1.is_dkk() && m2.is_dkk()) {
        //if both dkk, return in dkk
        return {"DKK", m1.get_amt() + m2.get_amt()};
    }
    return (static_cast<long int> (0));
}

Money operator- (const Money& m1, const Money& m2) {
    if (m1.is_usd() || m2.is_usd()) return {m1.get_cents() - m2.get_cents()};
    if (m1.is_dkk() && m2.is_dkk()) {
        //if both dkk, return in dkk
        return {"DKK", m1.get_amt() - m2.get_amt()};
    }
    return (static_cast<long int> (0));
}

Money operator* (const Money& m1, double d) {
   if (m1.is_usd()) return {"$", m1.get_amt() * d};
   else return {"DKK", m1.get_amt()*d};
}

Money operator/ (const Money& m1, double d) {
    if (d == 0) error("Dividing by zero");
     if (m1.is_usd()) return { "$",m1.get_amt() /d};
     else return { "DKK",m1.get_amt() /d};
}
int main () {
    return 0;
}