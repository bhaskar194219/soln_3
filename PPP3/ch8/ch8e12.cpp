/*
Change the representation of a Date to be the number of days since
January 1, 1970 (known as day 0), represented as a long int (that is,
an int that can hold much larger integers than plain int), and reimplement
the Date member functions from §8.4.2. Be sure to reject
dates outside the range we can represent that way (feel free to reject
days before day 0, i.e., no negative days).

*/

//member fns, add day & check valid date

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>


bool leapyear(int n) {
    return (n%400 == 0 || (n%4 == 0 && n%100 != 0));
}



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
    Date(): actual_date{0} {} //default constructor
    
    int day () const; //returns day
    Month month() const; //returns month
    Year year() const; //returns year

    bool is_valid(Year y, Month m, int d) const;
    void add_day(int n);
    bool is_leap() const;

private:
    long int actual_date = 0;

};

int num_of_days (Year y, Month m, int d)  {
    int n = (leapyear(y.our_year)) ? 29 : 28;    
    std::vector<int> months = {0, 31, n, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int days = 0;
    for (int j = 1; j <= static_cast<int>(m) - 1; j++) {
        days += months[j];
    }
    days += d - 1; //-1 so that 1st jan 1970 is day 0
    return days;
}


Date::Date(Year y1, Month m1, int d1)
    {   //since the y, m, d are part of Date, the constructor and is_valid can directly access them
        if(!is_valid(y1, m1, d1)) throw Invalid();

        long int days = 0;

        for (int i = 1970; i < y1.our_year; i++) {
        days += (leapyear(i)) ? 366 : 365;
        }
    
        days += num_of_days(y1,m1,d1);
        actual_date = days; //The constructor

    }

int Date::day() const {
    
    long int copy = actual_date;
    int year_len = 0;
    int z = 1970;
    for( ; ;) {
    year_len = (leapyear(z)) ? 366 : 365;

    if (copy >= year_len) {
        z++;
        copy -= year_len;
        }
    else break;
    }
    //now copy doesn't include any years

    int n = (leapyear(z)) ? 29 : 28;    
    std::vector<int> month_daycount = {0, 31, n, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int cur_month = 1;
    for ( ; copy >= month_daycount[cur_month] ; ) {
        copy -= month_daycount[cur_month++];
    }
    //now copy is equal to number of days
    return copy + 1;
}

Month Date::month() const {
    
    long int copy = actual_date;
    int year_len = 0;
    int z = 1970;
    for( ; ;) {
    year_len = (leapyear(z)) ? 366 : 365;

    if (copy >= year_len) {
        z++;
        copy -= year_len;
        }
    else break;
    }
    //now copy doesn't include any years

    int n = (leapyear(z)) ? 29 : 28;    
    std::vector<int> month_daycount = {0, 31, n, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    int cur_month = 1;
    for ( ; copy >= month_daycount[cur_month] ; ) {
        copy -= month_daycount[cur_month++];
    }
    //now copy is equal to number of days


    return static_cast<Month>(cur_month);
}

Year Date::year() const {
    long int copy = actual_date;
    int year_len = 0;
    int z = 1970;
    for( ; ;) {
    year_len = (leapyear(z)) ? 366 : 365;

    if (copy >= year_len) {
        z++;
        copy -= year_len;
        }
    else break;

    }
    Year cur_year {z};
    
    return cur_year; //for more clarity
}

bool Date::is_leap() const{
    if ((year().our_year%4 == 0 && year().our_year%100 != 0) || (year().our_year%400 == 0) ) return true;
    return false;
}

bool Date::is_valid(Year y, Month m, int d) const{

    //y, m, d are already here
    if (d > 31 || d < 1 || m > Month::dec || m < Month::jan) return false; //No restriction on year, negative year will be understood as B.C. period
    if (y.our_year < 1970) return false;
    bool leap = leapyear(y.our_year);
    if ((m == Month::apr || m == Month::jun || m == Month::sep || m == Month::nov) && d > 30) return false;
    if ((leap && m == Month::feb && d > 29) || ((!leap) && m == Month::feb && d > 28)) return false;

    return true;
}

void Date::add_day(int n) {

    if (n < 0) error("Cannot subtract days\n");
    actual_date += n;
    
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