/*
Find and fix the errors in the Jack-and-Jill example from §19.2.1 by
using STL techniques throughout.

*/


#include <iostream>
#include <iterator>
#include <vector>
#include <string>
#include <stdexcept>
#include <list>
#include <fstream>
#include <span>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

//ie using vector, (array, pointer), span

template <std::forward_iterator Iter>
Iter high(Iter first, Iter last)
    // return an iterator to the element in [first:last) that has the highest value
{
    Iter high = first;
    for (Iter p = first; p!=last; ++p)
    if (*high<*p)
    high = p;
    return high;
    }

void fct()
{
    int jack_count = 0;
    double jack_data[] = {1, 2, 4, 5, 7};
    std::vector<double> jill_data = {4, 5, 73, 13, 23};
    double* jack_high = high(jack_data,jack_data+jack_count);
    auto jill_high = high(jill_data.begin(),jill_data.end());
    std::cout << "Jill's high " << *jill_high << "; Jack's high " << *jack_high;
}

int main () {
    fct();
    return 0;
}