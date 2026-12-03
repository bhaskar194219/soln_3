/*
Refine the Money class by adding a currency (given as a constructor
argument). Accept a floating-point initializer as long as it can be
exactly represented as a long int. Don’t accept illegal operations. For
example, Money*Money doesn’t make sense, and USD1.23+DKK5.00
makes sense only if you provide a conversion table defining the
conversion factor between U.S. dollars (USD) and Danish kroner
(DKK).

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

double Money::get_amt() const {
    if (USD) return cents/100.0;
    else  return cents/15.0; //1 kroner is 15 cents, so 1 cent is 1/15 kroner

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

/*
/-------------------------------------------------------------------------------------------------------------------------------------------
    Using ai generated main () to test
/-------------------------------------------------------------------------------------------------------------------------------------------
*/

int main () {
    try {
        std::cout << "--- 1. Testing Formatting & Negatives ---\n";
        Money wallet {"$", 12.05};          // Tests single-digit cents (.05)
        Money debt {"$", -1.50};            // Tests standard negative formatting
        Money small_debt {"$", -0.05};      // Tests the tricky "hidden debt" negative formatting
        Money dkk_wallet {"DKK", 100.0};    // Creates 100 Danish Kroner
        
        std::cout << "Wallet: " << wallet << '\n';
        std::cout << "Debt: " << debt << '\n';
        std::cout << "Small Debt: " << small_debt << '\n';
        std::cout << "DKK Wallet: " << dkk_wallet << "\n\n";

        std::cout << "--- 2. Testing Basic Math ---\n";
        Money combined = wallet + debt;
        std::cout << wallet << " + " << debt << " = " << combined << '\n'; 
        
        Money multiplied = wallet * 2;
        std::cout << wallet << " * 2 = " << multiplied << "\n\n"; 

        std::cout << "--- 3. Testing Cross-Currency Math ---\n";
        // 100 DKK is converted to 15.00 USD internally.
        Money international_sum = wallet + dkk_wallet; 
        std::cout << wallet << " + " << dkk_wallet << " = " << international_sum << "\n\n";

        std::cout << "--- 4. Testing Equality ---\n";
        Money fifteen_usd {"$", 15.00};
        if (dkk_wallet == fifteen_usd) {
            std::cout << "Equality works! " << dkk_wallet << " is perfectly equal to " << fifteen_usd << "\n\n";
        }

        std::cout << "--- 5. Testing 'Fractions of a Penny' Error ---\n";
        std::cout << "Attempting to create a Money object with $1.234...\n";
        Money invalid_money {"$", 1.234}; // This should crash!
        
        // If the code reaches here, the error check failed.
        std::cout << "Uh oh, the error check failed!\n"; 

    } catch (const std::runtime_error& e) {
        // This will catch the error from Test 5 and print it gracefully.
        std::cerr << "Error successfully caught: " << e.what() << '\n';
    }

    return 0;
}

