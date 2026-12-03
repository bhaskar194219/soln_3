/*
Define a vector<Record>, initialize it with four records of your choice,
and compute their total price using the functions above.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <numeric>
#include <functional>

using std::vector;
using std::string;
using std::cout;
using std::cin;
using std::accumulate;

struct Record {
    double unit_price;
    int units; // number of units sold
    //... 
};

double price(double v, const Record& r)
{
    return v + r.unit_price * r.units; // calculate price and accumulate
}
void f(const vector<Record>& vr)
{
    double total = accumulate(vr.begin(), vr.end(), 0.0, price);
    cout << total << '\n';
}

int main () {
    vector<Record> v;
    v.push_back(Record{42, 1});
    v.push_back(Record{21, 2});
    v.push_back(Record{12, 24});
    v.push_back(Record{7, 31});

    f(v);

    return 0;
}