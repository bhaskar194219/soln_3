/*
Write a function, char* find_x(const char* s, const char* x), that finds
the first occurrence of the C-style string x in s.

*/

#include <iostream>

char* find_x (const char* s, const char* x) {
    char* p = nullptr;
    for (int i = 0; s[i] != '\0'; i++) {
        bool found = false;
        if (s[i] == x[0]) {
            //see forward and check if it actually is same
            for(int j = i, y = 0; s[j] != '\0'; j++, y++ ) {
                if (s[j] != x[y]) break;
                else if (x[y+1] == '\0') found = true;
            }
            if (found) {
                p = const_cast<char*>(&s[i]);
                break; }
        }
    }
    return p;
}