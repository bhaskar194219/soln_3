/*
Design and implement a set of useful helper functions for the Date
class with functions such as next_workday() (assume that any day that
is not a Saturday or a Sunday is a workday) and week_of_year()
(assume that week 1 is the week with January 1 in it and that the
first day of a week is a Sunday).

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
    Date add_to_day (Date a_date, int n) const;
    bool is_leap() const;
    Date next_workday() const;
    int week_of_year() const;

private:
    Year y;
    Month m;
    int d;

};

int num_of_days (Date d) {
    int n = (d.is_leap()) ? 29 : 28;    
    std::vector<int> months = {0, 31, n, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int days = 0;
    for (int j = 1; j <= static_cast<int>(d.month()) - 1; j++) {
        days += months[j];
    }
    days += d.day();
    return days;
}

int Date::week_of_year() const {
//Assume Jan 1 is week 1 and it is a sunday, ie weeks are sunday to saturday

int z = num_of_days({y, m, d});

if (z%7 == 0) return static_cast<double>(z)/7;
else {return (z/7) + 1;}

}

Date Date::next_workday() const {
//first we need to identify which day of the week is it
enum class day {
    sunday = 1, monday, tuesday, wednesday, thursday, friday, saturday = 0 //See, we will divide the no. of days from start of year by 7, then check its remainder and give the day based on that
}; 

int cur_day = num_of_days({y, m, d});
Date dx {y, m, d};
day todays_day = static_cast<day>(cur_day%7);


switch (cur_day%7) {
    case 0: return add_to_day(dx, 2);
    case 1: case 2: case 3: case 4: case 5: return add_to_day(dx, 1);
    case 6: return add_to_day(dx, 3);

}
return dx; //to avoid compiler warning
}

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

Date Date::add_to_day(Date a_date, int n) const {
    a_date.add_day(n);
    return a_date;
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
