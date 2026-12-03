/*
Read a file of integers into a vector. Measure how long the reading
took. Use chrono (§20.4). Sort the vector, and measure how long the
sorting took. You will need a large file to get any useful data.
Generate the file of at least a million integers using random (§20.4).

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

void generate(std::ostream& os, int n)
// generate n random (name,value) pairs
{
random_device rd;
default_random_engine engine (rd());
uniform_int_distribution random_int(1, 10000);

for (int i = 0; i < n; ++i){
    os << random_int(engine) << ' ';
    if (i != 0 && i%20 == 0) os << '\n';
}

}

int main () {
    std::ofstream ofs {"ch20e4text.txt"};
    if (!ofs) error("Cannot open output file");

    generate(ofs, 2000000);
    ofs.close();

    std::ifstream ifs {"ch20e4text.txt"};
    if (!ifs) error("Cannot open input file");

    vector<int> v;

    v.reserve(2000000); //allocate space beforehand
    auto t0 = system_clock::now();
    for (int i = 0; ifs >> i; ){
        v.push_back(i);
    }

    auto t1 = system_clock::now();

    cout << "Time taken for filling up vector: " << duration_cast<microseconds>(t1 - t0) << '\n';

    auto t2 = system_clock::now();
    std::sort(v.begin(), v.end());
    auto t3 = system_clock::now();

    cout << "Time taken for sorting vector: " <<  duration_cast<microseconds>(t3 - t2) << '\n';

    return 0;
}