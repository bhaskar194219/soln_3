/*
[1] Read some floating-point values (at least 16 values) from a file into
a vector<double> called vd.
[2] Output vd to cout.
[3] Make a vector vi of type vector<int> with the same number of
elements as vd; copy the elements from vd into vi.
[4] Output the pairs of (vd[i],vi[i])to cout, one pair per line.
[5] Output the sum of the elements of vd.
[6] Output the difference between the sum of the elements of vd and the
sum of the elements of vi.
[7] There is a standard-library algorithm called reverse that takes a
sequence (pair of iterators) as arguments; reverse vd, and output vd
to cout.
[8] Compute the mean value of the elements in vd; output it.
[9] Make a new vector<double> called vd2 and copy all elements of vd
with values lower than (less than) the mean into vd2.
[10] Sort vd; output it again.

*/

#include <iostream>
#include <vector>
#include <string>
#include <iterator>
#include <algorithm>
#include <fstream>
#include <stdexcept>
#include <numeric>
#include <functional>

using std::vector;
using std::string;
using std::cout;
using std::cin;

inline void error (const string& s) {
    throw std::runtime_error(s);
}

int main () {
    std::ifstream ifs {"ch21dtext.txt"};
    if (!ifs) error("Cannot open input file");

    vector<double> vd;
    for (double d; ifs >> d; ) {
        vd.push_back(d);
    }

    for (const double& d1: vd){
        cout << d1 << ' ';
    }
    cout << "\n\n";

    vector<int> vi (vd.size());

    std::ranges::copy(vd, vi.begin()); //can also do, std::copy(vd.begin(), vd.end(), vi.begin());

    for(int i = 0; i < vd.size(); i++) {
        cout << vd[i] << ' ' << vi[i] << '\n';
    }

    double sum_vd = 0;
    sum_vd = std::accumulate(vd.begin(), vd.end(), sum_vd);
    cout << "Sum of elements of vd: " << sum_vd << '\n';

    double sum_vi = 0;
    sum_vi = std::accumulate(vi.begin(), vi.end(), sum_vi);
    cout << "Sum of elements of vi: " << sum_vi << '\n';

    cout << "Difference: " << sum_vd - sum_vi << '\n';

    std::reverse(vd.begin(), vd.end());

    cout << "vd reversed: \n";
    for (const double& d1: vd){
        cout << d1 << ' ';
    }
    cout << "\n\n";

    double mean_vd = sum_vd/(vd.size());
    cout << "Mean of vd: " << mean_vd << '\n';

    
    vector<double> vd2;
    std::copy_if(vd.begin(), vd.end(), std::back_inserter(vd2), [&](double d){return d < mean_vd; }); //and it should return bool value, predicate
    // cannot pass vd2.begin(), since copy OVERWRITES existing elements, not create new ones. so we use back_inserter
    //put & so it can access variables of enclosing scope as well

    cout << "vd2: \n";
    for (const double& d1: vd2){
        cout << d1 << ' ';
    }
    cout << "\n\n"; 

    
    std::sort(vd.begin(), vd.end());
    cout << "Sorted vd: \n";
    for (const double& d1: vd){
        cout << d1 << ' ';
    }
    cout << "\n\n";
    

    return 0;
}

