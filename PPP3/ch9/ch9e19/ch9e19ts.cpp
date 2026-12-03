/*
Then modify the temp_stats.cpp program to test each temperature,
converting the Celsius readings to Fahrenheit before putting them
into the vector.

st = store_temps
ts = temp_stats
*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <fstream>
#include <algorithm>

using std::string;
using std::vector;
using std::cout;
using std::cin;


inline void error (const string& s) {
    throw std::runtime_error(s);
}


double convt_CtoF (double c) {
    if (c < -273.15) error("Temperature can't be below absolute zero");
    return ((c*(1.8)) + 32); //1.8 is 9/5
}

double convt_FtoC (double f) {
    if (f < -459.67) error("Temp below absolute zero");
    return ((f-32)*5)/9;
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
    //Hardcoding name since it's not needed
    cout << "\nWe will calculate temperature stats: mean, median \n";

    std::ifstream ifs {"ch9e19raw_temps.txt"};
    if (!ifs) error("Can't open input file");

    //Store it back in vector, then calculate

    vector<double> temps;

    for (Reading r; ifs >> r; ) {
        if (r.c) {
            r.c = false;
            r.f = true;
            r.temperature = convt_CtoF(r.temperature);
        }
        temps.push_back(r.temperature);
    }

    std::sort(temps.begin(), temps.end());

    int size = temps.size();
    double sum = 0, mean = 0, median = 0;
    if (size == 0) {
        cout << "Empty vector, no readings\n";
        return 1;
    }
    for (const double& x: temps) {
        sum += x;
    }

    mean = sum/(size);

    if (size%2 == 1) {
        median = temps[size/2]; //size/2 will be truncated off, which will give the desired position.
    }
    else {
        median = (temps[size/2] + temps[size/2 - 1])/2;
    }

    cout << "Mean: " << mean << '\n' << "Median: " << median << '\n';

    return 0;
}

catch (std::runtime_error& e) {
    std::cerr << "Error: " << e.what() << '\n';
    return 1;
}
catch (...) {
    std::cerr << "Unknown error!\n";
    return 2;
}