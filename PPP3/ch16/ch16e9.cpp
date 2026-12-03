/*
Modify cat_dot() from the previous two exercises to take a string to
be used as the separator (rather than dot) as its third argument.

*/


#include <iostream>
#include <string>

using std::string;
/*
string cat_dot(const char* s1, const char* s2, const string& separator) {
    string s;
    while(*s1) {
        s += *s1;
        s1++;}
    //now s1 points at '\0'
    s += separator;
    while(*s2) {
        s += *s2;
        s2++;}
    return s;
}
*/


string cat_dot(const string& s1, const string& s2, const string& separator) {
    return (s1 + separator + s2);
}


int main () {
    std::cout << cat_dot("Niels", "Bohr", " ") << '\n';
    return 0;
}