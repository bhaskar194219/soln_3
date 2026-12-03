/*
Write a function maxv() that returns the largest element of a vector
argument.

*/

#include <iostream>
#include <vector>
#include <stdexcept>
#include <limits>

double maxv (const std::vector<double>& v) {
    double max = std::numeric_limits<double>::min();
    for(double x: v) {
        if (x > max) max = x;
    }
    return max;
}

int main () {
    std::vector<double> v = {12, 33, 32, 42, -2344};
    std::cout << maxv(v) << '\n';
    return 0;
}