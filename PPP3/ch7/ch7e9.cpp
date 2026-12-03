/*
Write a function that given two vector<double>s price and weight
computes a value (an “index”) that is the sum of all price[i]*weight[i].
Make sure to have weight.size()==price.size().

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

inline void error (const std::string& s) {
    throw std::runtime_error (s);
}

double compute_prices (const std::vector<double>& price,const std::vector<double>& weight) {
    
    if (price.size() == 0 || weight.size() == 0) error("Empty vector(s)\n");
    
    if (price.size() != weight.size()) error("Incompatible vectors, different sizes\n");

    double index = 0;

    for (int i = 0; i < price.size(); i++) {
        index += price[i]*weight[i];
    }
    
    return index;
}

int main ()
try {
std::vector<double> price = {12.3, 34.7, 42, 56.87}, weight = {32, 12.9, 42, 19.98};
std::cout << compute_prices(price, weight) << '\n';

return 0;
}
catch(std::runtime_error &e) {
    std::cerr << "Error: " << e.what();
    return -1;
}
catch (...) {
    std::cerr << "Oops, unknown error\n";
    return -2;
}