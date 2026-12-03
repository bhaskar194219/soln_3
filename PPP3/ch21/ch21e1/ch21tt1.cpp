/*
Are you sure those two definitions are logically equivalent? How
would you be sure? Try constructing an argument for their being
equivalent. That done, try both on some data. A famous computer
scientist (Don Knuth) once said, “I have only proven the algorithm
correct, not tested it.” Even mathematical proofs can contain errors. To
be confident, you need to both reason and test.

*/

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <concepts>
#include <iterator>

template<std::input_iterator In, std::equality_comparable_with<std::iter_reference_t<In>> T>
In find_v1(In first, In last, const T& val) // find the first element in [first,last) tha
{
    while (first!=last && *first!=val)
    ++first;
    return first;
}

template<std::input_iterator In, std::equality_comparable_with<std::iter_reference_t<In>> T>
In find_v2(In first, In last, const T& val) // find the first element in [first,last) tha
{
    for (In p = first; p!=last; ++p)
    if (*p==val)
    return p;
    return last;
}

int main () {
    std::vector<int> v = {1,2,3,4,5,6,7,8,9};
    auto p = find_v1(v.begin(), v.end(), 5);
    auto q = find_v2(v.begin(), v.end(), 5);
    std::cout << *p << ' ' << *q << '\n';
    //yes, equivalent
    return 0;
}

