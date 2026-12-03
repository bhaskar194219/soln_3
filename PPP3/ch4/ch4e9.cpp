/*
Modify the program from the previous exercise to write out an error
if the result cannot be represented as an int.

*/



#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>
#include <limits>

void error (const std::string &s) {
    throw std :: runtime_error (s);
}

int main () 
try {
long long sum = 0;
int max_int = std::numeric_limits<int>::max();
std :: cout << "Please enter the number of values you want to sum: ";
int n;
do {
std :: cin >> n;
if (!std::cin) error ("bad input\n");

} while (n <= 0);

std :: cout << "Please enter some integers (enter '|' to stop): \n";
int j, num;
std::vector <int> numbers;

for ( j = 0; std::cin >> num; j++) {
if (num == '|') break;

numbers.push_back(num);

}
if (std::cin) error("Invalid input\n");
if (j < n) error("Insufficient input\n");

for (int i = 0; i < n; i++) {
    std::cout << numbers.at(i) << ' ';
    sum += numbers.at(i);
} 
if (sum > max_int) error("Result cannot be represented as int\n");

std :: cout << "The num of the first " << n << " numbers ( ";

std :: cout << ") is " << sum;
return 0;
}
 
catch (std :: runtime_error & err) {
std :: cerr << "Error: " << err.what();
return -1;

}
catch (...) {
    std :: cerr << "Oops, unknown error\n";
    return -2;

}