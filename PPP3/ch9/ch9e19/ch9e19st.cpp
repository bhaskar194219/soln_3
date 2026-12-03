/*
Modify the store_temps.cpp program from exercise 17 to include a
temperature suffix c for Celsius OR f for Fahrenheit temperatures.

st = store_temps
ts = temp_stats
*/


#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>
#include <cctype>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

struct Reading { // a temperature reading
int hour; // hour after midnight [0:23]
double temperature; // in C or f
bool c = false, f = false;
};

std::istream& operator>> (std::istream& is, Reading& a) {
    int hour;
    double temp;
    is >> hour;
    if (!is) {
        if (is.eof()) return is;
        else error("Bad input");

    }
    is >> temp;
    if (!is) error("Bad input");

    char ch;
    is >> ch;

    ch = tolower(ch);
    if (ch == 'c') {a.c = true; a.f = false; }
    else if (ch == 'f') {a.f = true; a.c = false; }
    else error("Bad input for temperature unit\n");


    

    if (hour > 23 || hour < 0) error("Bad input in hour");
    if ( a.c && temp < -273.15 || (a.f && temp < -459.67)) error("Bad input in temperature, temperature cannot be below absolute zero"); 

    a.hour = hour; a.temperature = temp;

    return is;
}

std::ostream& operator<< (std::ostream& os, const Reading& a) {
    os << a.hour << '\t' << a.temperature ;
    if (a.c) os << " c";
    else if (a.f) os << " f";
    else error("C or F not specified");
    return os;
}

int main () 
try {
    cout << "Enter name of output file: \n";
    string oname;
    cin >> oname;
    if (!cin) error("Bad input");

    std::ofstream ofs {oname};
    if (!ofs) error("Can't open file");

    cout << "Enter input: Hour(0 to 23), Temperature (in celsius or fahrenheit), (Ctrl + Z + Enter to quit): \n";
    for ( Reading r1; cin >> r1 ;  ) {
        
        ofs << r1 << '\n';
    }

    return 0;
}
catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}