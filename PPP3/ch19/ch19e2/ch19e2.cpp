/*
Get the Jack-and-Jill example from §19.2.1 to work. Use input from
a couple of small files to test it.

*/

#include <iostream>
#include <iterator>
#include <vector>
#include <string>
#include <stdexcept>
#include <list>
#include <fstream>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}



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
   
    double jack_data[] = {1, 2 , 3 ,4, 5, 6, 7, 8, 9};
    std::vector<double> jill_data = {11, 12, 13, 14, 15, 16, 17, 18, 19, 20};

    double* jack_high = high(jack_data, jack_data + 10); // = high();

    auto jill_high = high(jill_data.begin(), jill_data.end()); // = high();
    std::cout << "Jill's high " << *jill_high << "; Jack's high " << *jack_high << '\n';

    std::vector<int> test1;

    std::ifstream ist1 {"ch19e2test1.txt"};
    if (!ist1) error("Cannot open input file");

    std::ifstream ist2 {"ch19e2test2.txt"};
    if (!ist2) error("Cannot open input file");

    for (int i; ist1 >> i; ) {
        test1.push_back(i);
    }

    auto t1high = high(test1.begin(), test1.end());

    std::list<double> lst;
    auto it = lst.begin(); //std::list<double>::iterator is the deduced type;
    for (double d; ist2 >> d; ) {
        lst.insert(it, d);
    }

    auto lst_high = high(lst.begin(), lst.end());
    std::cout << "List's high: " << *lst_high << '\n' << "Test1's high: " << *t1high << '\n';
    //It is working.
    
    return 0;
}