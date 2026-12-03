/*
Write a program called multi_input.cpp that prompts the user to enter
several integers in any combination of octal, decimal, or
hexadecimal, using the 0 and 0x base prefixes; interprets the
numbers correctly; and converts them to decimal form. Then your
program should output the values in properly spaced columns like
this:

0x43 hexadecimal converts to 67 decimal
0123 octal converts to 83 decimal
65 decimal converts to 65 decimal

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <iomanip>
#include <cctype>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

struct number {
    int a_num;
    bool dec = false, oct = false, hex = false;
};

int main () {
    std::cout << "Enter any number of integers, either decimal, octal, or hexadecimal, q to terminate: \n";

    std::vector<number> nums;

    while (true) {
        //will read char by char,  ie read 1st char, if its non zero, then unget and read number
        //if 1st char is 0, then check next, if its not x, then unget and read as std::oct
        //if its  0 and x, then read the rest using std::hex
        number n;
        char ch;
        std::cin >> ch;
        if (!std::cin) error("Can't read input");
     
        if (ch == 'q') break;

        if (!(isdigit(ch))) error("Bad input, 1st digit can't be a letter");
        if (isdigit(ch) && ch != '0') {
            n.dec = true;
            std::cin.unget();
            std::cin >> n.a_num;
            nums.push_back(n);
            continue;
        }
        if (ch == '0') {
            std::cin.get(ch);
            if (!std::cin) error("Bad input, can't read after 0");
            if (ch == 'x' || ch == 'X') {
                n.hex = true;
                std::cin >> std::hex >> n.a_num;
                nums.push_back(n);
                continue;
            }
            if (!(isdigit(ch)) && ch != 'x' && ch != 'X') error("Bad input, starting of octal should be 0x");
            std::cin >>  std::oct >> n.a_num;
            
            nums.push_back(n);
            continue;
        }

    }

    for (const number& i: nums) {
        if (i.dec) {
            std::cout << std::dec << i.a_num << " decimal converts to " << i.a_num << " decimal\n";
        }
        else if (i.hex) {
            std::cout << "0x" << std::hex << i.a_num << " hexadecimal converts to " << std::dec << i.a_num << " decimal\n";
        }
        else {
            std::cout << "0" << std::oct << i.a_num << " octal converts to " << std::dec << i.a_num << " decimal\n";
        }
    }
    return 0;
}

