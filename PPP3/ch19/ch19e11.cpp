/*
Given a list<int> as a (by-reference) parameter, make a vector<double>
and copy the elements of the list into it. Verify that the copy was
complete and correct. Then print the elements sorted in order of
increasing value.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <list>
#include <algorithm>

using std::vector;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

void function (std::list<int>& lst) {
    size_t list_size = lst.size();
    vector<double> v;

    for (const int& i: lst){
        v.push_back(i);
    }

    if (lst.size() != v.size()) {
        error("Copy failure: sizes do not match");
    }

    size_t i = 0;
    for ( auto p = lst.begin() ; i < lst.size() && p != lst.end(); i++, p++) {
        if (*p != v[i]) error("Copy failure");
    }

    std::sort(v.begin(), v.end());

    /* 
    //Using std lib features
    void function_std(std::list<int>& lst) {
    // 1. Copy: Vectors can be built directly from other iterator ranges!
    vector<double> v(lst.begin(), lst.end());

    // 2. Verify: std::equal checks if two ranges contain the exact same values
    if (v.size() != lst.size() || !std::equal(lst.begin(), lst.end(), v.begin())) {
        error("Copy failure");
    }

    // 3. Sort
    std::sort(v.begin(), v.end());

    // ... print ...
}
    */

    cout << "Sorted Vector: \n";
    for (const double& d: v){
        cout << d << ' ';
    }
    cout << '\n';


}

int main () {

    return 0;
}