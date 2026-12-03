/*
Write a function vector<string> split(const string& s, const string& w) that
returns a vector of whitespace-separated substrings from the
argument s, where whitespace is defined as “ordinary whitespace”
plus the characters in w.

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

bool unique (char ch, const vector<char>& ws) {
    for(const char&ch1 : ws) {
        if (ch1 == ch) return false;
      }  
    return true;
}

vector<string> split(const string& s, const string& w) {
    
    vector<string> words;
    
    std::istringstream istr (s);
    if (!istr) error("Can't access input string");

    //whitespace chars are now the uh, letters in w, so first we need to know the chars in w, and store it in string, no duplicate

    vector<char> ws;

    for (const char&ch: w) {
      if (unique(ch, ws)) ws.push_back(ch); //Stored our custom whitespace chars in a vector
    }

    //We will read char by char, concatenating it into a string, and we will stop when we come across whitespace or ws, use .get() fn

    for ( ;;) {
    string str;
    for(char c; istr.get(c);  ) {
        if (isspace(c) || (!unique(c, ws))) //Unique  here may sound confusing, but it saves us the trouble of defining another fn, it checks  throw ws and tells us if our char is there
        {
            if (!str.empty()) words.push_back(str);
            break;
        }
        
        str += c;
    }

    if (istr.eof()) {
        if (!str.empty()) words.push_back(str);
        break;
    }
    }

    return words;
}

int main () {
    vector<string> my_words = split("These are my\t words\n, yes\t indeed my own\t words\n!", "tde");
    for (const string& s: my_words) {
        cout << s << '\n';
    }

}