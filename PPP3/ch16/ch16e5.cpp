/*
Consider what happens if you give your str_dup(), find_x(), and
str_cmp() a pointer argument that is not a C-style string. Try it! First
figure out how to get a char* that doesn’t point to a zero-terminated
array of characters and then use it (never do this in real – nonexperimental
– code; it can create havoc). Try it with free-store allocated
and stack-allocated “fake C-style strings.” If the results
still look reasonable, turn off debug mode. Redesign and reimplement
those three functions so that they take another argument
giving the maximum number of elements allowed in argument
strings. Then, test that with correct C-style strings and “bad”
strings.

*/


#include <iostream>
#include <string>
#include <stdexcept>
using std::string;

inline void error (const string& s) {
    throw std::runtime_error(s);
}



char* str_dup(const char* sent, const int max_elem) {

    int len = 0;
    while (len < max_elem && sent[len] != '\0') {len++;}
    if (len == max_elem) error("Bad string");
    char* copy = new char[len+1];
    for (int i = 0; i <=len; i++) {
        copy[i] = sent[i];
    }
    return copy;
}


char* find_x (const char* s, const char* x, const int max_elem) {
    int len = 0, len2 = 0;
    while (len < max_elem && s[len] != '\0') len++;
    while (len2 < max_elem && x[len2] != '\0') len2++;
    if ((len == max_elem) || ( len2 == max_elem )) error("Bad string");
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

int str_cmp(const char* s1, const char* s2, const int max_elem) {
    int len = 0, len2 = 0;
    while (len < max_elem && s1[len] != '\0') len++;
    while (len2 < max_elem && s2[len2] != '\0') len2++;
    if ((len == max_elem) || ( len2 == max_elem )) error("Bad string");
        
    for  (  ; *s1 != '\0' && *s2 != '\0'; s1++, s2++) {
        if (*s1 != *s2)
            return (*s1 - *s2);
    }
    return (*s1 - *s2);
    
}

int main () {

    return 0;
}