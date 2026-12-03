/*
Write a program that reads a file of whitespace-separated numbers
and outputs a file of numbers using scientific format and precision 8
in four fields of 20 characters per line

*/

#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
#include <cctype>
#include <iomanip>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

vector<double> split (std::istream& ifs) {

    vector<double> numbers;

    for (double num; ifs >> num;  ) {
        numbers.push_back(num);
    }

    return numbers;

}

int main () {
    cout << "Enter name of input file: \n";

    string iname, oname;
    cin >> iname;
    if (!cin) error("Bad input\n");

    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file\n");

    cout << "Enter name of output file: \n";
    cin >> oname;
    if (!cin) error("Bad input");

    std::ofstream ofs {oname};
    if (!ofs) error("Can't open output file");


    vector<double> numbers = split(ifs);

    for (int i = 0; i < numbers.size(); i++) {
        ofs << std::scientific << std::setprecision(8) << std::setw(20) << numbers[i];
        if ((i + 1) % 4 == 0) {
            ofs << '\n';
        }
    }
    if (numbers.size() % 4 != 0) {
        ofs << '\n';
    }

    return 0;

}