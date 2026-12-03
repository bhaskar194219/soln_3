/*
Write a function vector<string> split(const string& s) that returns a
vector of whitespace-separated substrings from the argument s.

*/

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <cctype>
#include <sstream>

using std::string;
using std::vector;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

vector<string> split (const string& s) {
    //need to separate the string into words, will do that whenever I see a whitespace
    vector<string> words;

    //Use a istringstream!

    std::istringstream ifs (s);
    if (!ifs) error("Can't access input string");

    for (string word; ifs >> word;  ) {
        words.push_back(word);
    }

    return words;

}

int main () {
    vector<string> my_words = split("These are my\t words\n, yes\t indeed my own\t words\n!");
    for (const string& s: my_words) {
        cout << s << '\n';
    }

}