/*
Write a program that reads and stores a series of integers and then
computes the sum of the first N integers. First ask for N, then read
the values into a vector, then calculate the sum of the first N values.
For example:
Please enter the number of values you want to sum: 3
Please enter some integers (press ’|’ to stop): 12 23 13 24 15 |
The sum of the first 3 numbers ( 12 23 13 )is 48
Handle all inputs. For example, make sure to give an error message
if the user asks for a sum of more numbers than there are in the
vector.

*/
#include <iostream>
#include <vector>
#include <stdexcept>
#include <string>

void error (const std::string &s) {
    throw std :: runtime_error (s);
}

int main () 
try {
long long sum = 0;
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

std :: cout << "The num of the first " << n << " numbers ( ";
for (int i = 0; i < n; i++) {
    std::cout << numbers.at(i) << ' ';
    sum += numbers.at(i);
} 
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