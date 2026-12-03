/*
Write a program that reads strings and for each string outputs the
character classification of each character, as defined by the
character classification functions presented in §9.10.3. Note that a
character can have several classifications (e.g., x is both a letter and
an alphanumeric).

isspace(c) Is c whitespace (”, ’\t’, ’\n’, etc.)?
isalpha(c) Is c a letter (’a’..’z’, ’A’..’Z’) (note: not ’_’)?
isdigit(c) Is c a decimal digit (’0’..’9’)?
isxdigit(c) Is c a hexadecimal digit (decimal digit or ’a’..’f’ or ’A’..’F’)?
isupper(c) Is c an uppercase letter?
islower(c) Is c a lowercase letter?
isalnum(c)Is c a letter or a decimal digit?
iscntrl(c) Is c a control character (ASCII 0..31 and 127)?
ispunct(c) Is c not a letter, digit, whitespace, or invisible control
character?
isprint(c) Is c printable (ASCII ”..’˜’)?
isgraph(c) Is isalpha(c) or isdigit(c) or ispunct(c) (note: not space)?

*/

#include <iostream>
#include <string>
#include <stdexcept>
#include <cctype>

using std::cout;


inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

void check_char (const char& c) {
    if (isspace(c)) cout << c << " is a whitespace\n";
    if (isalpha(c)) cout << c << " is a letter\n";
    if (isdigit(c)) cout << c << " is a decimal digit\n";
    if (isxdigit(c)) cout << c << " is a hexadecimal digit\n";
    if (isupper(c)) cout << c << " is an uppercase letter\n";
    if (islower(c)) cout << c << " is a lowercase letter\n";
    if (isalnum(c)) cout << c << " is a letter or a decimal digit\n";
    if (iscntrl(c)) cout << c << " is a control character\n";
    if (ispunct(c)) cout << c << " is not a letter, digit, whitespace, or invisible control character, its a punctuation\n";
    if (isprint(c)) cout << c << " is printable\n";
    if (isgraph(c)) cout << c << " is isalpha(" << c << ") or isdigit(" << c << ") or ispunct(" << c << "), (not space)\n";
}

int main () {
    std::string s = "42";
    cout << "Enter a string of characters, (Ctrl + Z + Enter to stop): \n";
    while (std::cin >> s) {
        for (const char& ch: s) {
            cout << '\n';
            check_char(ch);
            cout << '\n';
        }
    }
    return 0;
}
