/*
Write versions of the cat_dot()s from the previous exercises to take
C-style strings as arguments and return a free-store-allocated Cstyle
string as the result. Do not use standard-library functions or
types in the implementation. Test these functions with several
strings. Be sure to free (using delete) all the memory you allocated
from free store (using new). Compare the effort involved in this
exercise with the effort involved for exercises 5 and 6.

*/


#include <iostream>
#include <string>
#include <stdexcept>

using std::string;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

int str_len (const char* sent) {
    int len = 0;
    for (  ; sent[len] != '\0'; len++) { }
    return len;
}

char* str_cpy (char* a, const char* b) {
    //copy b into a
    char* a1 = a;
    while (*a = *b) { //Copies null character as well
        a++; b++;
    }
    return a1;
}
/*
char* cat_dot(const char* s1, const char* s2) {
    char* str = new char[str_len(s1) + str_len(s2) + 2]; //2 because 1 goes to '.', other to '\0'

    str = str_cpy(str, s1);
    //now s1 points at '\0'
    str[str_len(s1)] = '.';
    
    str_cpy(&str[str_len(s1) + 1], s2);

    return str;
}

int main () {
    char* p = cat_dot("Niels", "Bohr") ;
    std::cout << p << '\n';
    delete[] p;
    return 0;
}
*/


char* cat_dot(const char* s1, const char* s2, const char* separator) {
    char* str = new char[str_len(s1) + str_len(separator) + str_len(s2) + 1]; //1 because '\0'

    str = str_cpy(str, s1);
    //now s1 points at '\0'
    str_cpy(&str[str_len(s1)], separator);
    
    str_cpy(&str[str_len(s1) + str_len(separator)], s2);

    return str;
    
}

int main () {
    char* p = cat_dot("Niels", "Bohr", " ") ;
    std::cout << p << '\n';
    delete[] p;
    return 0;
}