/*
Write a function print() that prints a vector of ints to cout. Give it two
arguments: a string for “labeling” the output and a vector.

*/

#include <iostream>
#include <vector>
#include <string>

void print (const std::string s, std::vector<int> v) {
    std::cout << "Output label: " << s << '\n';
    for (int &x: v) {
        std::cout << x << ' ';
    }
}

int main () {
    std::vector<int> v = {1, 2, 3, 4, 5};
    print("Numbers", v);
}