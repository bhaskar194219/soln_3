/*
Do the previous exercise again, but this time read into a std::string
rather than to memory you put on the free store (string knows how
to use the free store for you).

*/

#include <string>
#include <iostream>

int main () {

    std::string s;
    char ch;
    std::cin >> ch;
    for (; ch != '!'; ) {
        s += ch;
        std::cin.get(ch);
    }

    std::cout << s;
    return 0;

}