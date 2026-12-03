/*
Output the pairs from the previous exercise sorted by height in
decreasing order (tallest first).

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

    std::multimap<int, string> nh_hsorted;

    for (const auto& p: nh_pairs) {
        nh_hsorted.insert({p.second, p.first});
    }

    
    for ( auto j = nh_hsorted.rbegin() ; j != nh_hsorted.rend() ; j++ ) { //ie reverse begin
        std::cout << (*j).second << " : " << (*j).first << '\n';
    }



    return 0;
}