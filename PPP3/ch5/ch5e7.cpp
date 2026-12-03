/*
Write a program that reads digits and composes them into integers.
For example, 123 is read as the characters 1, 2, and 3. The program
should output 123 is 1 hundred and 2 tens and 3 ones. The number
should be output as an int value. Handle numbers with one, two,
three, or four digits. Hint: To get the integer value 5 from the
character '5' subtract '0', that is, '5'−'0'==5.

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

void error (const std::string &s) {
    throw std::runtime_error(s);
}

int main () 
try {
std::cout << "\nEnter a number (upto 4 digits)\nEnter ; to indicate end of number\n";

int number = 0;

std::vector<int> digits;

for (int i = 0; i < 5; i++) {
    char ch;
    std::cin >> ch;

    if (!std::cin) error("Bad input");

    if(i == 0 && ch == '0') {
        digits.push_back(0);
        break; //read no more if 0 is first digit
    }

    if (i == 4 && ch != ';') error ("Bad input");
    
    if (i != 0 && ch == ';') break; //stop at ; character

    if (ch < '0' || ch > '9') error("Invalid input, please enter numbers between 0 and 9");
    
    digits.push_back(ch - '0');

}




for (int j = (digits.size() - 1), power = 1; j >= 0; j--, power *= 10) { //do reverse, keep multiplying 10
number += digits.at(j)*power;
}

std::cout << number << " is ";

if (number/10 == 0) {
std::cout << digits.at(0) << " one(s)\n";
}
else if (number/100 == 0) {
std::cout << digits.at(0) << " ten(s) and " << digits.at(1) << " one(s)\n";
}
else if (number/1000 == 0) {
std::cout << digits.at(0) << " hundred and " << digits.at(1) << " ten(s) and " << digits.at(2) << " one(s)\n";
}
else {
std::cout << digits.at(0) << " thousand(s) and " << digits.at(1) << " hundred and " << digits.at(2) << " ten(s) and " << digits.at(3) << " one(s)\n";

}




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