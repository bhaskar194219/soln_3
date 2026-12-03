/*
Implement a little guessing game called (for some obscure reason)
“Bulls and Cows.” The program has a vector of four different
integers in the range 0 to 9 (e.g., 1234 but not 1122) and it is the
user’s task to discover those numbers by repeated guesses. Say the
number to be guessed is 1234 and the user guesses 1359; the
response should be “1 bull and 1 cow” because the user got one
digit (1) right and in the right position (a bull) and one digit (3)
right but in the wrong position (a cow). The guessing continues
until the user gets four bulls, that is, has the four digits correct and
in the correct order.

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
std::uniform_int_distribution dist (0, 9);


std::vector<int> numbers;

std::vector<bool> seen(10); //by default initialized to false

for (int i = 0; i < 4; i++) {
int k;    
do {
k = dist(engine);
} while (seen[k]);

seen[k] = true;
numbers.push_back(k);
}

int bulls = 0, cows = 0;

for( ; bulls != 4; ) {
bulls = 0; cows = 0;
std::cout << "Guess the number!\n";
char a, b, c, d;
std::cin >> a
         >> b
         >> c
         >> d
         ;

a -= '0';
b -= '0';
c -= '0';
d -= '0';

if (a == numbers[0]) bulls++;
else for (int i = 0; i < numbers.size(); i++) {
    if ( i != 0  && a == numbers[i]) {
        cows++; break;
    }
}

if (b == numbers[1]) bulls++;
else for (int i = 0; i < numbers.size(); i++) {
    if ( i != 1  && b == numbers[i]) {
        cows++; break;
    }
}
if (c == numbers[2]) bulls++;
else for (int i = 0; i < numbers.size(); i++) {
    if ( i != 2  && c == numbers[i]) {
        cows++; break;
    }
}
if (d == numbers[3]) bulls++;
else for (int i = 0; i < numbers.size(); i++) {
    if ( i != 3  && d == numbers[i]) {
        cows++; break;
    }
}

if (a == b || b == c || c == d || d == a || a == c || b == d) {
    std:: cerr << "\nNo repeated digits allowed\n";
    bulls = 0; cows = 0; 
    continue;
}
if (a < 0 || a > 9 || b < 0 || b > 9 || c < 0 || c > 9 || d < 0 || d > 9) {
    error("Invalid input! You must enter only digits from 0 to 9.");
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