/*
Write a program that removes all vowels from a file
(“disemvowels”). For example, Once upon a time! becomes nc pn tm!.
Surprisingly often, the result is still readable; try it on your friends.

*/

#include <iostream>
#include <string>
#include <stdexcept>
#include <fstream>
#include <cctype>

inline void error(const std::string& s) {
    throw std::runtime_error(s);
}

int main () {
    //We will hardcode file name since it is asked to do in that specific file only
    std::ifstream ifs {"disemvowels.txt"};
    if (!ifs) error("Can't open file");

    char ch = 'a';

    for ( ; ifs.get(ch); ) { //.get won't skip whitespace
        char ch1 = tolower(ch);
        if ((ch1 != 'a') && (ch1 != 'e') && (ch1 != 'i') && (ch1 != 'o') && (ch1 != 'u')) std::cout << ch;
    }

    return 0;
}