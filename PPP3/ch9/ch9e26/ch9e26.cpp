/*
Write a program that produces the sum of all the whitespaceseparated
integers in a text file. For example, bears: 17 elephants 9
end should output 26.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <cctype>
#include <sstream>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

using std::string;
using std::vector;
using std::cout;
using std::cin;

int main () 
try {
    cout << "Enter name of input file: \n";
    string iname;
    double sum = 0;
    cin >> iname;
    if (!cin) error("Bad input");
    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file");

    vector <double> nums;
    for (string s; ifs >> s; ) {
        bool nondig = false;
        for(const char& ch:s) {
            if  (!isdigit(ch) && ch != '-') {
                nondig = true;
                break;
            }            
        }
        if (!nondig && s != "-") {
                std::istringstream istr (s);
                double d;
                istr >> d;
                sum += d;
            }
    }
    cout << "\nSum = " << sum << '\n';
    return 0;
}

catch (std::runtime_error &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}

catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}