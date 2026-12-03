/*
Write a function that takes a vector<string> argument and returns a
vector<int> containing the number of characters in each string. Also
find the longest and the shortest string and the lexicographically first
and last string. How many separate functions would you use for
these tasks? Why?

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

//can be done in 1 function

inline void error (const std::string &s) {

    throw std::runtime_error(s);

}

using std::vector;
using std::string;

vector<int> compute (const vector<string>& names) {
    if (names.size() == 0) error("Empty vector\n");
    string max = names[0], min = names[0], lfirst = names[0], llast = names[0];
    
    vector<int> len;
    for(const string &s: names) {
        
        if (s.size() > max.size()) max = s;
        else if (s.size() < min.size()) min = s;

        if(s > llast) llast = s;
        else if (s < lfirst) lfirst = s;

        len.push_back(s.size());        
    }

    std::cout << "Max len: " << max << "\n" << "Min len: " << min  << '\n' << "Lexographically first: " << lfirst << '\n' << "Lexographically last: " << llast << '\n';

    return len;
}

int main () {
vector<string> names = {"nolan", "odyssey", "damon", "dune", "zendaya", "tenet", "tarantino", "last"};
vector<int> num_chars = compute(names);
for(int &x: num_chars) {
    std::cout << x << ' ';
}
return 0;

}