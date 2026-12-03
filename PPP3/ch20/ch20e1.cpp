/*
Rewrite the word-counting program from §20.2 to not distinguish
between uppercase and lowercase letters and to treat punctuation
characters as whitespace.

*/

#include <iostream>
#include <map>
#include <string>
#include <cctype>
#include <sstream>

using std::pair;
using std::string;
using std::cin;
using std::map;
using std::cout;

string format_s(string s) {
    for (char& ch: s) {
        ch = tolower(ch);
        if (ispunct(ch)) ch = ' ';
    }
    return s;
}



int main()
{
    map<string,int> words; // keep (word,frequency) pairs

    for (string s; cin>>s; ) {
    string s1 = format_s(s);
    
    std::istringstream isst {s1};
    for ( ; isst >> s; )
    ++words[s]; // note: words is subscripted by string
    }

    for (const pair<const string,int>& p : words)
    cout << p.first << ": " << p.second << '\n';
}