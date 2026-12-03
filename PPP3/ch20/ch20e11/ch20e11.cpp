/*
Build a map of (English word, Spanish word) pairs of words with
equivalent meaning. Each word is a string. Read the pairs from a
file, and display them on the screen. A couple of dozen pairs will
do. Give a user the choice of displaying the words in English
lexicographical order or Spanish lexicographical order.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <map>
#include <fstream>
#include <cctype>

using std::map;
using std::string;
using std::vector;
using std::cin;
using std::cout;

inline void error (const string& s) {
    throw std::runtime_error(s);
}


int main () {
    map<string, string> m_e;
    map<string, string> m_s;

    std::ifstream ifs {"ch20e11text.txt"};
    if (!ifs) error("Cannot open input file");

    for(string eng, spn; ifs >> eng >> spn; ) {
        m_e.insert({eng, spn});
        m_s.insert({spn, eng});
    }

    cout << "Sort by English or Spanish (E/S)? \n";
    char ch;
    cin >> ch;
    if (!cin) error("Bad input");
    ch = toupper(ch);
    if (ch != 'E' && ch !=  'S') error("Invalid input");
    
    if (ch == 'E') {
        for (const auto& p: m_e)
            cout << p.first << ' ' << p.second << '\n';
    }
    else {
        for (const auto& p: m_s)
            cout << p.second << ' ' << p.first << '\n';
    }
    
    return 0;
}