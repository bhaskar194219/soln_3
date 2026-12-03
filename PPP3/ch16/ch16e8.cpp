/*
Write a version of cat_dot() that takes const string& arguments

*/

#include <iostream>
#include <string>

using std::string;

string cat_dot(const string& s1, const string& s2) {
    return (s1 + '.' + s2);
}

int main () {
    std::cout << cat_dot("Niels", "Bohr") << '\n';
    return 0;
}