/*
The program is a bit tedious because the answer is hard-coded into
the program. Make a version where the user can play repeatedly
(without stopping and restarting the program) and each game has a
new set of four digits. You can get four random digits by calling the
random number generator random_int(0,9) from PPP_support (and
§4.7.5) four times. You will note that if you run that program
repeatedly, it will pick the same sequence of four digits each time
you start the program. To avoid that, ask the user to enter a number
(any number) and call seed(n), also from PPP_support, where n is the
number the user entered before calling random_int(0,10). Such an n is
called a seed, and different seeds give different sequences of
random numbers.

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
char ch;

std::vector<int> numbers;
std::random_device rd;
std::default_random_engine engine (rd());
std::uniform_int_distribution dist (0, 9);

do {
numbers.clear();
std::vector<bool> seen(10); //by default initialized to false

std::cout << "\nBulls and Cows\n";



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


if (a < 0 || a > 9 || b < 0 || b > 9 || c < 0 || c > 9 || d < 0 || d > 9) {
    error("Invalid input! You must enter only digits from 0 to 9.");
}


if (a == b || b == c || c == d || d == a || a == c || b == d) {
    std:: cerr << "\nNo repeated digits allowed\n";
    bulls = 0; cows = 0; 
    continue;
}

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


std::cout << "Cows: " << cows << '\n' << "Bulls: " << bulls << '\n';


} 

std::cout<<"Play again(Y/N)? \n";

std::cin >> ch;
if (!std::cin) error("Bad input\n");


} while (ch == 'Y' || ch == 'y');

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
