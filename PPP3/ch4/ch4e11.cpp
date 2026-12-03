/*
Write a program that writes out the first N values of the Fibonacci
series, that is, the series that starts with 1 1 2 3 5 8 13 21 34. The
next number of the series is the sum of the two previous ones. Find
the largest Fibonacci number that fits in an int.

*/

#include <iostream>
#include <vector>
#include <stdexcept>

void error (const std::string &s) {
    throw std::runtime_error(s);
}

int main ()
try {
std::vector<int> fibo;
fibo.push_back(1);
fibo.push_back(1);

std :: cout << "Enter number of values of fibonacci sequence you wish to see: \n";
int n;

do {
std::cin >> n;
if (!std::cin) error("Bad argument\n");
} while ( n <= 0);
  
    for (int j = 2; j < n; j++) {
        fibo.push_back(fibo.at(j-1) + fibo.at(j-2));
    }

for (int i = 0; i < n; i++) {
    std::cout << fibo.at(i) << ' ';

}

//max number is 1836311903, for int, fibbonacci sequence, ie just below 2 billion threshold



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