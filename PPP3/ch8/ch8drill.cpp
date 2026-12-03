/*
Write Day, Month, and their associated functions as described above.
Complete the final version of Date with default constructor, is_valid(),
Month, Year, etc. Define a Date called today initialized to February 2, 2020.
Then, define a Date called tomorrow and give it a value by copying today
into it and increasing its day by one using add_day(). Finally, output today
and tomorrow.
Your check for a valid date, is_valid(), may be very simple. Feel free to
ignore leap years. However, don’t accept a month that is not in the [1,12]
range or a day of the month that is not in the [1,31] range.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>



inline void error (const std::string& s) {
    throw std::runtime_error (s);
}

enum class Month {
    jan = 1, feb, mar, apr, may, jun, jul, aug, sep, oct, nov, dec 
};

struct Year {
    int our_year;
};

class Date {
public: 
    class Invalid {}; //meant for throwing invalid exception

    Date (Year y1, Month m1, int d1); //y1 is a structure, whose member our_year represents the year, m1 is an enumeration, month::feb etc represent month
                                      //could have done, in private: y = {2008}, d = 18, m = Month::sep or Month{9}
    Date(): y{2008}, m{Month::sep}, d{18} {} //default constructor

    int day () const; //returns day
    Month month() const; //returns month
    Year year() const; //returns year

    bool is_valid() const;
    void add_day(int n);
    bool is_leap() const;

private:
    Year y;
    Month m;
    int d;

};

Date::Date(Year y1, Month m1, int d1):
    y{y1}, m{m1}, d{d1} //The constructor, could do y = y1; m = m1; d = d1; instead in the body of the function
    {   //since the y, m, d are part of Date, the constructor and is_valid can directly access them

        if(!is_valid()) throw Invalid();

    }

int Date::day() const {
    return d;
}

Month Date::month() const {
    return m;
}

Year Date::year() const {
    return y;
}

bool Date::is_leap() const{
    if ((y.our_year%4 == 0 && y.our_year%100 != 0) || (y.our_year%400 == 0) ) return true;
    return false;
}

bool Date::is_valid() const{

    //y, m, d are already here
    if (d > 31 || d < 1 || m > Month::dec || m < Month::jan) return false; //No restriction on year, negative year will be understood as B.C. period
    bool leap = is_leap();
    if ((m == Month::apr || m == Month::jun || m == Month::sep || m == Month::nov) && d > 30) return false;
    if ((leap && m == Month::feb && d > 29) || ((!leap) && m == Month::feb && d > 28)) return false;

    return true;
}

void Date::add_day(int n) {
    //check if day + n > 31,then uh check month and see, but what about absurdly long numbers?
    //make a loop, keep subtracting n, until it becomes 0, on each step, check if it exceeds year, & month

    int mon = static_cast<int>(m);
    
    while (n > 0) {

        int month_days = 0;
        if (m == Month::feb) {month_days = (is_leap()) ? 29: 28;}
        else if (m == Month::apr || m == Month::jun || m == Month::sep || m == Month::nov) month_days = 30;
        else month_days = 31;

        if (n + d > month_days) {
            int diff = (month_days - d); //the days that n will fill
            if (mon + 1 > 12) {
                y.our_year++;
                m = Month::jan;
                mon = 1; 
                //donot set day here, it will automatically be set in the else on further iterations of the loop
            }
            else {
                m = Month{++mon}; //explicit casting
                
            }

            d = 0; //reset d & subtract diff from n
                n -= diff;
        }

        else {
            d += n;
            n = 0;
        
        }

    }
}

int main ()
try {
    Date Today ({2020}, Month::feb, 2);
    Date Tomorrow = Today;
    Tomorrow.add_day(1);

    std::cout << "Today: " << Today.day() << '/' << static_cast<int>(Today.month()) << '/' << Today.year().our_year << '\n'
              << "Tomorrow: " << Tomorrow.day() << '/' << static_cast<int>(Tomorrow.month()) << '/' << Tomorrow.year().our_year << '\n';            
    ;

    return 0;
}
catch (Date::Invalid) {
    std::cerr << "Invalid date\n";
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}