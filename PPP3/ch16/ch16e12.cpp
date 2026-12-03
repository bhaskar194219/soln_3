/*
Look at the “array solution” to the palindrome problem in §16.5.2.
Fix it to deal with long strings by (a) reporting if an input string was
too long and (b) allowing an arbitrarily long string. Comment on the
complexity of the two versions.

*/


#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <span>
#include <cstring>

using std::string;
using std::span;
using std::vector;
using std::cin;
using std::cout;
using std::runtime_error;

inline void error (const string& s) {
    throw runtime_error(s);
}
/*
//a) Easily implemented

bool is_palindrome(const char s[], int n)
{   if (s == nullptr) return false;
    if (s[n] != '\0') error("Input string too long"); //No need the check the whole length
    int first = 0; 
    int last = n-1; 
    while (first < last) {
        if (s[first]!=s[last])
            return false;
        ++first; 
        --last; 
    }
    return true;
}
*/


/*b) Not very complicated

bool is_palindrome(const char s[])
{  
     if (s == nullptr) return false;
    long long first = 0; 
    long long last = strlen(s)-1; 
    while (first < last) {
        if (s[first]!=s[last])
            return false;
        ++first; 
        --last; 
    }
    return true;
}
*/
