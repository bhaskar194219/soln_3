/*
Reverse the order of words (defined as whitespace-separated
strings) in a file. For example, Norwegian Blue parrot becomes parrot
Blue Norwegian. Assume that all the strings from the file will fit into
memory at once.

*/


#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cctype>
#include <sstream>
#include <fstream>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

vector<string> split (std::istream& ifs) {

    vector<string> words;

    for (string word; ifs >> word;  ) {
        words.push_back(word);
    }

    return words;

}

int main () {
    cout << "Enter name of file to be opened: \n";
    string iname;
    cin >> iname;
    if (!cin) error("Bad input");
    
    std::ifstream ifs {iname};
    if (!ifs) error("Can't open input file");


    vector<string>words = split(ifs);
    
    for (int i = words.size() - 1, words_printed = 0; i >= 0; i--, words_printed++) {
        cout << words[i] << ' ';

        if (words_printed%10 == 0 && words_printed != 0) cout << '\n';
    }
    


    return 0;
}