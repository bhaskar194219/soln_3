/*
Write a function, int str_cmp(const char* s1, const char* s2), that
compares C-style strings. Let it return a negative number if s1 is
lexicographically before s2, zero if s1 equals s2, and a positive
number if s1 is lexicographically after s2. Do not use any standardlibrary
functions. Do not use subscripting; use the dereference
operator * instead.

*/

#include <iostream>

int str_cmp(const char* s1, const char* s2) {
        
    for  (  ; *s1 != '\0' && *s2 != '\0'; s1++, s2++) {
        if (*s1 != *s2)
            return (*s1 - *s2);
    }
    return (*s1 - *s2);
    
}

int main () {
    std::cout << str_cmp("ant","brave") << ' ' << str_cmp("ants", "ant") << ' ' << str_cmp("hey", "hey") << '\n';

    return 0;
}