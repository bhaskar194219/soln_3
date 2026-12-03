/*
Repeat the previous three exercises with a file of random character
strings. Each string should contain only letters and digits. Each
string should have between 4 and 24 characters.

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
    uniform_int_distribution random_len(4, 24);
    uniform_int_distribution random_char ('a', 'z');

    const std::string charset = 
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";
        
    std::uniform_int_distribution<int> random_index(0, charset.size() - 1);
    
    for (int i = 0; i < n; ++i){
   
    string s;
    int len_s = random_len(engine);
    for (int j = 0; j < len_s; j++) {
        s += charset[random_index(engine)];
    }
    
    os << s << ' ';
    if (i != 0 && i%10 == 0) os << '\n';

}

}

int main () {
    std::ofstream ofs {"ch20e7text.txt"};
    if (!ofs) error("Cannot open output file");

    generate(ofs, 2000000);
    ofs.close();

    std::ifstream ifs {"ch20e7text.txt"};
    if (!ifs) error("Cannot open input file");

    vector<string> v;

    v.reserve(2000000); //allocate space beforehand
    auto t0 = system_clock::now();
    for (string s1; ifs >> s1; ){
        v.push_back(s1);
    }

    auto t1 = system_clock::now();

    cout << "Time taken for filling up vector: " << duration_cast<microseconds>(t1 - t0) << '\n';

    auto t2 = system_clock::now();
    std::sort(v.begin(), v.end());
    auto t3 = system_clock::now();

    cout << "Time taken for sorting vector: " <<  duration_cast<microseconds>(t3 - t2) << '\n';

    return 0;
}