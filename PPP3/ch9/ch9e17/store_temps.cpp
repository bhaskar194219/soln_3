/*
Write a program that creates a file of data in the form of the
temperature Reading type defined in §9.3.2. For testing, fill the file
with at least 50 “temperature readings.” Call this program
store_temps.cpp and the file it creates raw_temps.txt.

*/

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

struct Reading { // a temperature reading
int hour; // hour after midnight [0:23]
double temperature; // in Kelvin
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
    if (hour > 23 || hour < 0) error("Bad input in hour");
    if (temp < 0) error("Bad input in temperature, kelvin temperature cannot be negative"); 

    a.hour = hour; a.temperature = temp;

    return is;
}

std::ostream& operator<< (std::ostream& os, const Reading& a) {
    os << a.hour << '\t' << a.temperature ;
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

    cout << "Enter input: Hour(0 to 23), Temperature (in Kelvin), (Ctrl + Z + Enter to quit): \n";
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