/*
What would we have to do if we couldn’t return end() to indicate
“not found”? Redesign and re-implement find() and count() to take
iterators to the first and last elements. Compare the results to the
standard versions.

*/

#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <numeric>
#include <functional>
#include <concepts>

/*
    If not found, we will throw exception
*/

using std::vector;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

//Cannot handle empty containers safely
template<std::input_iterator In,  std::equality_comparable_with<std::iter_reference_t<In>> T>
In find(In first, In last, const T& val) // find the first element in [first,last], ie last is inclusive
{
    while (first!=last && *first!=val)
        ++first;
    if (first == last && *first == val) return first;
    if (first == last && *first != val) {
        error("Not found\n");
    }
    return first;
}


template< std::input_iterator In, std::equality_comparable_with<std::iter_reference_t<In>> T>
int count(In first, In last, const T& val) {
    int occurence = 0;
    for ( ; first != last; first++) {
        if (*first == val) occurence++;
    }
    if (first == last && *first == val) occurence++;
    return occurence;
}

int main () {
    return 0;
}