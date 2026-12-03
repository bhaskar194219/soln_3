/*
Implement count_if() yourself. Test it.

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

template< std::input_iterator In, std::predicate<std::iter_reference_t<In>> Pred>
int count_if (In first, In last, Pred pred) {
    int occurence = 0;
    for ( ; first != last ; first++) {
        if (pred(*first)) occurence++;
    }
    return occurence;
}

int main () {
    std::vector<int> v = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    std::cout << count_if(v.begin(), v.end(), [](int a){return a > 9;});
    return 0;
}