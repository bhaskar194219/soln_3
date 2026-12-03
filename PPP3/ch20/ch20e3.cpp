/*
Take the word-frequency example from §20.2 and modify it to
output its lines in order of frequency (rather than in lexicographical
order). An example line would be 3: C++ rather than C++: 3.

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


int main()
{
    map<string,int> words; // keep (word,frequency) pairs

    for (string s; cin>>s; ) {
    ++words[s]; // note: words is subscripted by string
    }

    std::multimap<int, string> words_v2;
    for (const auto& p : words) {
        words_v2.insert({p.second, p.first});
    }

    for (const auto& p : words_v2)
    cout << p.first << ": " << p.second << '\n';
}