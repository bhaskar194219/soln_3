/*
Run a small timing experiment to compare the cost of using vector
and list. 
You can find an explanation of how to time a program in
§20.4. 
Generate N random int values in the range [0: N). 
As each int is generated, insert it into a vector<int> (which grows by one element
each time). 
Keep the vector sorted; that is, a value is inserted after
every previous value that is less than or equal to the new value and
before every previous value that is larger than the new value.//ie ascending, small to big
Now do the same experiment using a list<int> to hold the ints. For which
N is the list faster than the vector? Try to explain your result. 

This experiment was first suggested by John Bentley.

*/

#include <iostream>
#include <string>
#include <list>
#include <vector>
#include <stdexcept>
#include <random>
#include <algorithm>
#include <chrono>

using std::vector;
using std::list;
using std::string;
using std::cout;
using std::cin;


inline void error (const string& s) {
    throw std::runtime_error(s);
}

void add_sorted_v (int a, vector<int>& v){
    int i = 0;
    for ( ; i < v.size() && a > v[i] ; i++) {
        //do nothing
    }
    
    vector<int>::iterator iter = v.begin() + i;
    v.insert(iter, a);
} 

void add_sorted_lst (int a, list<int>& lst) {
    list<int>::iterator pos = lst.begin();
    for ( ; pos != lst.end() && (a > (*pos)) ; pos++ ) {
        //do nothing
    }

    lst.insert(pos, a);
}

/*
    I assumed list is obviously faster than vector
    it so happens, for small values of N, list IS faster, 
    but if we take larger values, eg 50000, vector is much faster
    eg
    Enter N(for range): 
    50000
    Time taken for vector: 3851929100ns
    Time taken for list: 8520970200ns
    Difference (vector-list): -4669041100ns

    This may be because vector is much more optimized, hence we should use vector as default unless we have a good reason not to

*/

int main () {
    std::random_device rd;
    std::default_random_engine engine (rd());

    cout << "Enter N(for range): \n";
    int N = 0;
    cin >> N;
    if (!cin) error("Bad input");

    std::uniform_int_distribution dist(0, N-1); //both inclusive

    /*
    //Extract from mentioned section of the textbook
    using namespace chrono; // that’s where the timing support is
    //Just type std::chrono
    auto t0 = system_clock::now(); // the point of time of the call
    auto x = do_something();
    auto t1 = system_clock::now();
    cout << "res: " << x <<'\n';
    cout << t1−t0 << '\n'; // that’s how long it took
    */

    
    vector<int> v;
    auto t0 = std::chrono::system_clock::now(); //point of time of call
    for (int j = 0; j < N; j++) {
        int k  = dist(engine);
        add_sorted_v(k, v);
    }
    auto t1 = std::chrono::system_clock::now(); //time after previous lines have been executed

    cout << "Time taken for vector: " << t1 - t0 << '\n';



    list<int> lst;
    auto t2 = std::chrono::system_clock::now();
    for (int j = 0; j < N; j++) {
        int k = dist(engine);
        add_sorted_lst(k, lst);
    }
    auto t3 = std::chrono::system_clock::now();

    cout << "Time taken for list: " << t3 - t2 << '\n';

    cout << "Difference (vector-list): " << (t1 - t0) - (t3 - t2) << '\n';

    return 0;
}

