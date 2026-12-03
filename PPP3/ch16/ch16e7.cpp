/*
Write a function, string cat_dot(const char* s1, const char* s2), that
concatenates two strings with a dot in between. For example,
cat_dot("Niels", "Bohr") will return a string containing Niels.Bohr.

*/

#include <iostream>
#include <string>

using std::string;

string cat_dot(const char* s1, const char* s2) {
    string s;
    while(*s1) {
        s += *s1;
        s1++;}
    //now s1 points at '\0'
    s += '.';
    while(*s2) {
        s += *s2;
        s2++;}
    return s;
}

int main () {
    std::cout << cat_dot("Niels", "Bohr") << '\n';
    return 0;
}