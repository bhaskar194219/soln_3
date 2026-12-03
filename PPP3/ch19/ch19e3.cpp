/*
Look at the palindrome examples (§16.5); redo the Jack-and-Jill
example from §19.2.1 using that variety of techniques.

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

int main () {
    int a[] = {1, 2, 3, 4, 5, 6};
    std::vector<double> v = {11, 12, 13, 14, 15, 16, 17, 18, 19};

    //Will use a pointer to a, and a span to v, since I can do things on array using pointers only

    auto h1 = high(a, a+6);
    auto h2 = high(v.begin(), v.end());

    //These are correct, intellisense is a little behind, so..
  //  std::span<double> a_span {v};

   // auto h3 = high(a_span.begin(), a_span.end());

  //  std::cout << "Max of array using pointers: " << *h1 << "\nMax of vector: " << *h2 << "\nMax of vector using span: " << *h3 << '\n';


    return 0;
}
