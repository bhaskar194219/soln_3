/*
Write a program that reads the data from raw_temps.txt created in
exercise 17 into a vector and then calculates the mean and median
temperatures in your data set. Call this program temp_stats.cpp.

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
    //Hardcoding name since it's not needed
    cout << "\nWe will calculate temperature stats: mean, median \n";

    std::ifstream ifs {"raw_temps.txt"};
    if (!ifs) error("Can't open input file");

    //Store it back in vector, then calculate

    vector<double> temps;

    for (Reading r; ifs >> r; ) {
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