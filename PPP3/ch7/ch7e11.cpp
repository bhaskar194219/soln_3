/*
Write a function that finds the smallest and the largest element of a
vector argument and also computes the mean and the median. Do
not use global variables. Either return a struct containing the results
or pass them back through reference arguments. Which of the two
ways of returning several result values do you prefer and why?

*/


#include <iostream>
#include <vector>
#include <stdexcept>
#include <limits>
#include <algorithm>


inline void error (const std::string& s) {
    throw std::runtime_error (s);
}


//prefer to pass back through reference arguments, unless there are too many things to return, in that case we would prefer a struct/class

void compute_results (std::vector<double> v,double &max, double &min, double &mean, double &median) {
    if (v.size() == 0) error ("Empty vector\n");
    max = std::numeric_limits<double>::lowest();
    min = std::numeric_limits<double>::max();

    double sum = 0;

    for (const double& x: v) {
        if (x > max) max = x;
        if (x < min) min = x;
        sum += x;
    }

    mean = sum/(v.size());

    std::sort(v.begin(), v.end());
    
    if (v.size()%2 == 1) {
        median = v[(v.size() - 1)/2];
    }
    else {
        median = ( v[v.size()/2] + v[v.size()/2 - 1] )/2;
    }
    return;
}

int main () {
    double max = 0, min = 0, mean = 0, median = 0;
    std::vector<double> v = {1, 2, 3, 4, 5, 6};
    compute_results(v, max, min, mean, median);
    std::cout << "max: " << max<< '\n' << "min: " << min << '\n' << "mean: " << mean << '\n' << "median: " << median << '\n';
    return 0;

}