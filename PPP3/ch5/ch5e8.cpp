/*
A permutation is an ordered subset of a set. For example, say you
wanted to pick a combination to a vault. There are 60 possible
numbers, and you need three different numbers for the combination.
There are P(60, 3) permutations for the combination, where P is
defined by the formula P(a, b) = (a!) / ((a - b)!) where ! is used as a
suffix factorial operator. For example, 4! is 4*3*2*1.

Combinations are similar to permutations, except that the
order of the objects doesn’t matter. For example, if you were
making a “banana split” sundae and wished to use three different
flavors of ice cream out of five that you had, you probably
wouldn’t care if you put a scoop of vanilla at the beginning or the
end or the serving dish. The formula for combinations is C(a, b) =
(P(a, b)) / (b!)

Design a program that asks users for two numbers, asks them
whether they want to calculate permutations or combinations, and
prints out the result. This will have several parts. Do an analysis
of the above requirements. Write exactly what the program will
have to do. Then, go into the design phase. Write pseudo code for
the program and break it into subcomponents. This program
should have error checking. Make sure that all erroneous inputs
will generate good error messages.

*/

/*
We require error fn & a function to calculate factorials for us, and separate functions for permutations and combinations

Pseudo code:

#include directives

error function;

factorial function;

combination function;


int main 
try {
ask user to input 2 numbers;
validate input;

ask user to input permutation or combination;
validate input;

use switch statement to evaluate input;


}

catch exceptions;

*/




#include <iostream>
#include <string>
#include <stdexcept>

//Note: integer overflow is out of scope here for now

void error (const std::string &s) {
    throw std::runtime_error(s);
}

long long factorial (const int n) {

    if (n < 0) error("Factorial of negative integers is not defined");
    long long result = 1;

    for(int i = 1; i <= n; i++ ) {
        result *= i;
    }
    return result;
}

long long combination (int n, int r) {

    long long c = 0;
    c = ( factorial(n) / ( factorial(r)*factorial(n-r) ) );

    return c;
}

long long permutation (int n, int r) {
    return (combination(n, r)*factorial(r));
}


int main ()
try {
int n, r;
std::cout<< "Enter 2 numbers: ";

std::cin>> n;
if (!std::cin) error("Bad input for n");

std::cin>> r;
if (!std::cin) error("Bad input for r");


    if (n < 0) error("n cannot be less than 0");
    if (r < 0) error("r cannot be less than 0");
    if (n < r) error("r cannot be greater than n");

std::cout<< "Do you want to calculate permutations(p) or combinations(c)? \n";

char ch;
std::cin >> ch;
if(!std::cin) error("Bad input for p/c response");

switch (ch) {
    case 'c': case 'C': std::cout << "C(" << n << ',' << r << ") is " << combination(n, r) << "\n"; break;
    case 'p': case 'P': std::cout << "P(" << n << ',' << r << ") is " << permutation(n, r) << "\n"; break;
    default: error("Invalid input"); break;
}

return 0;
}

catch (std::runtime_error &e) {
    std::cerr << "Error: " << e.what() << '\n';
    return -1;
}

catch (...) {
    std::cerr << "Oops, unknown error detected\n";
    return -2;
}