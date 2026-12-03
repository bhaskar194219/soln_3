/*
Read the lines from a file of text and output the unique lines (once
only). Hint: read the lines into a map and output a line only if it
hasn’t been seen before. This is the AWK program (!a[$0]++).

*/


#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>
#include <random>
#include <chrono>
#include <fstream>

using std::string;
using std::vector;
using std::cout;
using std::cin;
using std::default_random_engine;
using std::random_device;
using std::uniform_int_distribution;
using std::pair;
using std::map;

using namespace std::chrono;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

int main()
{   vector<string> multiple_seen;
    map<string,int> lines; // keep (word,frequency) pairs

    std::ifstream ifs {"ch20e10text.txt"};
    if (!ifs) error("Cannot open input file");

    for (string s; std::getline(ifs, s); ) {
        ++lines[s]; 
    }

    for (const auto& p : lines)
        cout << p.first << '\n';

    return 0;
}

