/*
Reverse the order of characters in a text file. For example, asdfghjkl
becomes lkjhgfdsa. Warning: There is no really good, portable, and
efficient way of reading a file backward.

*/

//We will store it in vector & print backwards

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <stdexcept>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

int main () {
    cout << "Input name of file to be opened: \n";
    string iname;
    cin >> iname;
    if (!cin) error("Bad input");

    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file");

    vector<char> characters;

    for(char ch; ifs.get(ch); ) {
        characters.push_back(ch);
    }

    for (int i = characters.size() - 1; i >= 0; i--) {
        cout << characters[i];
    }

    return 0;
}