/*
Modify the program from the previous exercise to use double instead
of int. Also, make a vector of doubles containing the N-1 differences
between adjacent values and write out that vector of differences.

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
double max_int = std::numeric_limits<double>::max();
std :: cout << "Please enter the number of values you want to sum: ";
double n;
do {
std :: cin >> n;
if (!std::cin) error ("bad input\n");

} while (n <= 0);

std :: cout << "Please enter some integers (enter '|' to stop): \n";
double j, num;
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

std::vector<double> differences;

for (int k = 0; k < n-1; k++) {

    differences.push_back(numbers.at(k+1) - numbers.at(k)) ;

}

std :: cout << "The num of the first " << n << " numbers ( ";

std :: cout << ") is " << sum;

std::cout << "\nDifference: \n";
for (double x : differences) {
    std :: cout << x << ' ';
}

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