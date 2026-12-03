/*
Read a sequence of (name,height) pairs into a map. Names should be
represented as strings and heights by ints. Output the pairs
lexicographically sorted by name. Print a name : height per line.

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


int main () {
    std::map<string, int> nh_pairs;

    int i = 0;
    for (string s; cin >> s >> i ; ) {
        nh_pairs.insert({s, i});
    }

    for (const auto& p: nh_pairs) {
        std::cout << p.first << " : " << p.second << '\n';
    }

    return 0;
}