/*
Write a template function that takes a vector<T> vt and a vector<U>
vu as arguments and returns the sum of all vt[i]*vu[i]s.

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

template <typename T, typename U>
auto get_sum (const vector<T>& vt,const vector<U>& vu) { //auto since we can't really know beforehand what will T*U result in, it could be double, but operator overloading also exists, so yeah
    if (vt.empty() || vu.empty()) error ("Vectors cannot be empty\n");
    
    using result_type = decltype(vt[0]*vu[0]);

    result_type sum {};

    size_t min = (vt.size() > vu.size()) ? vu.size() : vt.size();

    //May not compile for operators whose * is not defined
        for (size_t i = 0; i < min; i++) { //may throw exception
            sum += vu.at(i)*vt.at(i); //may throw
        }
    
    return sum;
}

int main () {
    vector<int> vt {2,1,2,1};
    vector<double> vu {0.5, 1.0, 1.5, 2.0};
    cout << get_sum(vt, vu) << '\n';

    vector<string> vs {"Madam", "I", "am", "Adam"};
    //cout << get_sum(vs, vt) << '\n';

    return 0;
}
