/*
For each exercise, create and test (with output) a couple of objects of the
defined classes to demonstrate that your design and implementation
actually do what you think they do. Where exceptions are involved, this
can require careful thought about where errors can occur.

[1] Write a template function add() that adds the elements of one
vector<T> to the elements of another; for example, add(v1,v2)
should do v1[i]+=v2[i] for each element of v1.

*/

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <memory>

using std::string;
using std::vector;
using std::cout;
using std::cin;

template <typename T>
void add (vector<T>& v1, const vector<T>& v2) {
    for (size_t i = 0; i < v1.size(); i++) {
        if (i >= v2.size()) break;
        v1[i] += v2[i];
    }
    
}

int main () {
    vector<int> v {1,2,3,4,5,6,7,8,9,10};
    vector<int> q {10,9,8,7,6,5,4,3,2,1};
    add(v, q);
    for (int x: v) {
        cout << x << ' ';
    }
    cout << '\n';

    return 0;
}