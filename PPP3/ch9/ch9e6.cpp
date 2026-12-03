/*
Write a program that replaces punctuation with whitespace.
Consider . (dot), ; (semicolon), , (comma), ? (question mark), −
(dash), ’ (single quote) punctuation characters.
Don’t modify characters within a pair of double quotes ("). For example, “− don’t
use the as−if rule.” becomes “don t use the as if rule ”.

*/

#include <iostream>
#include <string>
#include <stdexcept>

bool ispunctual (char ch) {
    if (ch == '.' || ch == ';' || ch == ',' || ch == '?' || ch == '-' || ch == '\'') return true;
    return false;
}

int main () {
    std::string s;

    std::cout << "Enter a string of characters, (Ctrl + Z + Enter to stop): \n";
    bool in_quote = false;
    char ch;
    while (std::cin.get(ch)) {
       
            if ( !(in_quote) && ispunctual(ch) && ch != '\"') std::cout << ' ';
            else if (ch  == '\"') {
                std::cout << ch;

                if (in_quote) {
                    in_quote = false;
                }
                else {in_quote = true;}
            }
            else std::cout << ch;
        
        }

    return 0;
}