/*
Find the lexicographical last string in an unsorted vector<string>.
*/
//ie greatest?

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

//return a pointer to a vector element

std::string* find_lex_last (std::vector<std::string>& v) {
    if (v.empty()) error("Empty vector");
    std::string max = v[0];
    int position = 0;
    for(size_t i = 0; i < v.size(); i++) {
        if (v[i] > max) {
            position = i;
            max = v[i];
        }
    }
    return &(v[position]);
}

int main () {
    std::vector<std::string> v = {"Hey", "Zzz", "Moon"};
    std::cout << (*find_lex_last(v)) << '\n';
    return 0;
}