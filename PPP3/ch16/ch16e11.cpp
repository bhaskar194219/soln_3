/*
Rewrite all the functions in §16.5 (palindromes) to use the approach
of making a backward copy of the string and then comparing; for
example, take "home", generate "emoh", and compare those two
strings to see that they are different, so home isn’t a palindrome.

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
//String version
bool is_palindrome(const string& s)
{   string reverse = s;
    size_t d = s.size() - 1;
    for (int i = 0; i < s.size(); i++) {
        reverse[i] = s[d - i];
    }

    
    return s == reverse;
}
*/

/*
//array version
bool is_palindrome(const char s[], int n)
{   
    char* reverse = new char[n + 1];
    
    for (int i = 0 ; i < n ; i++) {
        reverse[i] = s[n-1 - i];
    }
    reverse[n] = '\0';
    bool result = (strcmp(s, reverse) == 0);
    delete [] reverse;
    return result;    
}
*/

/*
//Pointer version
bool is_palindrome(const char* first, const char* last)
// first points to the first letter, last to the last letter
{   size_t len = strlen(first);
    char* reverse = new char[len + 1];
   
    *(reverse + len) = '\0';

    for (char* p = reverse ; ; last--, p++ ) {
        *p = *last;
        if (last == first) break;
    }
    bool result = (strcmp(reverse, first) == 0);
    delete[] reverse;
    return result;
}
*/
//span version
bool is_palindrome(std::span<const char> s) {
    string reverse(s.size(), ' ');
    size_t n = s.size();
    for (int i = 0 ; i < n ; i++) {
        reverse[i] = s[n-1 - i];
    }
    for (int i = 0; i < n; i++) {
        if (reverse[i] != s[i]) return false;
    }
    return true;
}

bool is_palindrome(const char* first, const char* last) {
    return is_palindrome(std::span<const char>{first, static_cast<std::size_t>(last - first)});
}