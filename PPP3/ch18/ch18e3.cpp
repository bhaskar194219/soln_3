/*
Write a template class Pair that can hold a pair of values of any
type. Use this to implement a simple symbol table like the one
we used in the calculator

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
class Pair {
private:
    T elem1 = T {};
    U elem2 = U {};
public:
    Pair(T a1, U a2): elem1{a1}, elem2{a2} {}
    T& get_elem1 () {return elem1;}
    U& get_elem2 () {return elem2;}

    const T& get_elem1 () const {return elem1;}
    const U& get_elem2 () const {return elem2;}
};

int main () {

    vector<Pair<string, double>> symbol_table;
    symbol_table.push_back(Pair<string, double> ("pi", 3.14));
    symbol_table.push_back(Pair<string, double>("e", 2.7));

    cout << symbol_table[0].get_elem1() << ' ' << symbol_table[0].get_elem2() << '\n';
    cout << symbol_table[1].get_elem1() << ' ' << symbol_table[1].get_elem2() << '\n';
    
    return 0;
}