/*
Run your own version of that timing experiment. Run it at least three
times and with at least three different numbers of elements. Explain
your results.

*/


#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <utility>
#include <random>
#include <chrono>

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

vector<pair<string, int>> generate(int n)
// generate n random (name,value) pairs
{
random_device rd;
default_random_engine engine (rd());
uniform_int_distribution random_len(4, 24);
uniform_int_distribution random_int(1, 10000);
uniform_int_distribution random_char ('a', 'z');
vector <pair<string, int>> res;

for (int i = 0; i < n; ++i){
    string s;
    int len_s = random_len(engine);
    for (int j = 0; j < len_s; j++) {
        s += random_char(engine);
    }
    res.push_back({ s ,random_int(engine)});
}
return res;
}

int main () {
    vector<pair<string,int>> v = generate(100000); // generate so
    string x = v[v.size()/2].first; // pick a string t
    auto t0 = system_clock::now(); // the point of ti
    auto pv = std::ranges::find_if(v, [&x](const auto& s) { return s.first == x; }); 
    auto t1 = system_clock::now();
    cout << "vector: " << pv->second << '\n';
    cout << duration_cast<microseconds>(t1-t0).count() << "us\n\n"; // coun
    map<string, int> m {v.begin(), v.end()}; ;
    auto t2 = system_clock::now();
    auto vm = m[x]; // tree search; may
    auto t3 = system_clock::now();
    cout << "map[]: " << vm << '\n';
    cout << duration_cast<microseconds>(t3-t2).count() << "us\n\n";
    auto t22 = system_clock::now();
    auto pm = std::ranges::find_if(m, [&x](const auto& s) { return s.first == x; }); //
    auto t32 = system_clock::now();
    cout << "map find_if: " << pm->second << '\n';
    cout << duration_cast<microseconds>(t32-t22).count() << "us\n";

    return 0;
}

