/*
Implement count() yourself. Test it.

*/

/*
x=count(b,e,v) x is the number of occurrences of v in
[b:e).
x=count_if(b,e,p) x is the number of elements in [b:e) so that
p(x) is true.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <algorithm>
#include <iterator>
#include <concepts>

template< std::input_iterator In, std::equality_comparable_with<std::iter_reference_t<In>> T>
int count(In first, In last, const T& val) {
    int occurence = 0;
    for ( ; first != last; first++) {
        if (*first == val) occurence++;
    }
    return occurence;
}

int main () {
    std::vector<int> v = {1, 3, 3, 3, 41, 42, 22};
    std::cout << count(v.begin(), v.end(), 42) << '\n';

    return 0;
}
 