/*
Define an input and an output operator (>> and <<) for vector.

*/

#include <iostream>
#include <vector>

template<typename T>
std::ostream& operator<< (std::ostream& os, const std::vector<T>& v){
    for (const T& x: v) {
        os << x << ' ';
    }
    os << '\n';
    return os;
}

template<typename T>
std::istream& operator>> (std::istream& is, std::vector<T>& v) {
    for(T var; is >> var; ) {
        v.push_back(var);
    }
    return is;
}

int main () {
    std::vector<double> v;
    std::cin >> v;
    std::cout << v;
    return 0;
}