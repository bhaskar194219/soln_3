/*
Output your birth year in decimal, hexadecimal, and octal form. Label
each value. Line up your output in columns using the tab character.
Now output your age.

*/

#include <iostream>
#include <iomanip>
#include <format>
#include <string>

int main () {
    int year = 2008;
    std::cout << year << '\t' << std::hex << year << '\t' << std::oct << year << '\n' << std::dec << (2026 - year) << '\n'; //if you don't put std::dec, it will assume 2026 to be an octal number
    /*
    std::string val = "world";
    std::string s = std::format("Hello, {}!\n", val);
    std::cout << s;*/

    double d = 1234.5678;
    std::cout << std::format("− {:12} − {:12.8f} − {:30.20e} −\n", d, d, d);

    return 0;
}