/*
Write a function, void to_lower(char* s), that replaces all uppercase
characters in the C-style string s with their lowercase equivalents.
For example, Hello, World! becomes hello, world!. Do not use any
standard-library function. A C-style string is a zero-terminated array
of characters, so if you find a char with the value 0 you are at the
end.

*/

#include <iostream>
#include <cstring>
#include <stdexcept>
#include <string>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}


void to_lower (char* a) {
    char* p = a;
    int shift = 'a' - 'A';
    for ( ; *p; p++) { //Test *p, and NOT p
        if (*p >= 'A' && *p <= 'Z') {
            //'a'-'A', add 32
            *p += shift;
        }
    }
}

int main () {
    char sent[] = "Hello, World!";
    to_lower(sent);
    std::cout << sent << '\n';
    
    return 0;
}