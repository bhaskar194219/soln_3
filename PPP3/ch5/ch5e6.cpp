/*
Redo the “Bulls and Cows” game from exercise 12 in Chapter 4 to
use four letters rather than four digits.

*/


#include <iostream>
#include <vector>
#include <random>
#include <stdexcept>


void error (const std::string &s) {
    throw std::runtime_error(s);
}

int main () 
try {
std::cout << "\nBulls and Cows\n";
std::random_device rd;
std::default_random_engine engine (rd());
std::uniform_int_distribution dist_char ('a', 'z');


std::vector<char> letters;

std::vector<bool> seen(26); //by default initialized to false

for (int i = 0; i < 4; i++) {
char k;    
do {
k = dist_char(engine);
} while (seen[k - 'a']);

seen[k - 'a'] = true;
letters.push_back(k);
}

int bulls = 0, cows = 0;

for( ; bulls != 4; ) {
bulls = 0; cows = 0;
std::cout << "Guess the 4 letters (lowercase)!\n";
char a, b, c, d;
std::cin >> a;
if (!std::cin) error("Bad inpuut\n");

std::cin >> b;
if (!std::cin) error("Bad inpuut\n");

std::cin >> c;
if (!std::cin) error("Bad inpuut\n");

std::cin >> d;
if (!std::cin) error("Bad inpuut\n");

         


if (a == letters[0]) bulls++;
else for (int i = 0; i < letters.size(); i++) {
    if ( i != 0  && a == letters[i]) {
        cows++; break;
    }
}

if (b == letters[1]) bulls++;
else for (int i = 0; i < letters.size(); i++) {
    if ( i != 1  && b == letters[i]) {
        cows++; break;
    }
}
if (c == letters[2]) bulls++;
else for (int i = 0; i < letters.size(); i++) {
    if ( i != 2  && c == letters[i]) {
        cows++; break;
    }
}
if (d == letters[3]) bulls++;
else for (int i = 0; i < letters.size(); i++) {
    if ( i != 3  && d == letters[i]) {
        cows++; break;
    }
}

if (a == b || b == c || c == d || d == a || a == c || b == d) {
    std:: cerr << "\nNo repeated letters allowed\n";
    bulls = 0; cows = 0; 
    continue;
}
if (a < 'a' || a > 'z' || b < 'a' || b > 'z' || c < 'a' || c > 'z' || d < 'a' || d > 'z') {
    error("Invalid input! You must enter only letters from a to z.");
}

std::cout << "Cows: " << cows << '\n' << "Bulls: " << bulls << '\n';

}

return 0;
}

catch (std::runtime_error &e) {
    std::cerr << "Error: " << e.what();
    return -1;
}

catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}