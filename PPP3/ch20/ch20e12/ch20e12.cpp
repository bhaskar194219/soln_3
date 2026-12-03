/*
Repeat the previous exercise, but handle cases where a word has
more than one meaning. For example, (sheet,hoja) and (leaf,hoja).
Hint: multimap.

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
using std::multimap;

inline void error (const string& s) {
    throw std::runtime_error(s);
}


int main () {
    multimap<string, string> m_e;
    multimap<string, string> m_s;

    std::ifstream ifs {"ch20e12text.txt"};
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

/*

//Method to print multiple meanings of same word in 1 line:

// We don't put it++ in the loop header because we will manually advance it inside
for (auto it = m_e.begin(); it != m_e.end(); ) {
    
    // 1. Print the word and its first translation
    std::cout << it->first << " : " << it->second;
    
    // 2. Create a "scout" iterator to look ahead
    auto next_it = it;
    next_it++; 
    
    // 3. Keep printing comma-separated values as long as the key is the same!
    while (next_it != m_e.end() && next_it->first == it->first) {
        std::cout << ", " << next_it->second;
        next_it++;
    }
    
    // 4. Finish the line
    std::cout << '\n';
    
    // 5. Fast-forward our main iterator past all the duplicates we just handled
    it = next_it; 
}

*/