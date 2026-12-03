/*
Do the previous exercise with an unsorted_set. Did the timings from
this and the previous two exercises match your expectations?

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
#include <set>
#include <unordered_set>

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

void generate(std::ostream& os, int n)
// generate n random (name,value) pairs
{
random_device rd;
default_random_engine engine (rd());
uniform_int_distribution random_int(1, 2000000);

for (int i = 0; i < n; ++i){
    os << random_int(engine) << ' ';
    if (i != 0 && i%20 == 0) os << '\n';
}

}

/*
Vector is fastest among 3
then unordered_set
slowest here is set
*/

int main () {
    std::ofstream ofs {"ch20e6text.txt"};
    if (!ofs) error("Cannot open output file");

    generate(ofs, 2000000);
    ofs.close();

    std::ifstream ifs {"ch20e6text.txt"};
    if (!ifs) error("Cannot open input file");

    auto t0 = system_clock::now();
    std::unordered_multiset<int> a_set;
    auto t1 = system_clock::now();

    for (int i = 0; ifs >> i; ){
        a_set.insert(i);
    }

    auto t2 = system_clock::now();

    cout << "Time taken for creating unordered multi-set: " << duration_cast<microseconds>(t1 - t0) << '\n';

    cout << "Time taken for reading values into unordered multi-set: " <<  duration_cast<microseconds>(t2 - t1) << '\n';

    return 0;
}