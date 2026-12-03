/*
[1] Define an array of ints with the ten elements { 0, 1, 2, 3, 4, 5, 6, 7, 8,
9 }.
[2] Define a vector<int> with those ten elements.
[3] Define a list<int> with those ten elements.
[4] Define a second array, vector, and list, each initialized as a copy of
the first array, vector, and list, respectively.
[5] Increase the value of each element in the array by 2; increase the
value of each element in the vector by 3; increase the value of each
element in the list by 5.
[6] Write a simple copy() operation,

template<input_iterator Iter1, output_iterator Iter2>
Iter2 copy(Iter1 f1, Iter1 e1, Iter2 f2);

that copies [f1,e1) to [f2,f2+(e1−f1)) and returns f2+(e1−f1) just like
std::copy(). Note that if f1==e1 the sequence is empty, so that there is
nothing to copy.

[7] Use your copy() to copy the array into the vector and to copy the list
into the array.

[8] Use std::find() to see if the vector contains the value 3 and print out
its position if it does; use find() to see if the list contains the value 27
and print out its position if it does. The “position” of the first
element is 0, the position of the second element is 1, etc. Note that
if find() returns the end of the sequence, the value wasn’t found.
Remember to test after each step.

*/

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <list>
#include <algorithm>
#include <iterator>

template <typename Iter1, typename Iter2>
Iter2 my_copy(Iter1 f1, Iter1 e1, Iter2 f2) {
    //copy [f1, e1) into  f2
    for (auto p = f1; p != e1; p++, f2++) {
        *f2 = *p;
    }
    return f2; 
}

int main () {
    int a[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::vector<int> v = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    std::list<int> lst = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};

    int a1[10];
    for (int i = 0; i < 10; i++) {
        a1[i] = a[i];
    }

    std::vector<int> v1 = v;
    std::list<int> lst1 = lst;

    for (int i = 0; i < 10; i++) {
        a[i] += 2;
    }

    for (int& a: v) {
        a += 3;
    }

    for (int& l: lst) {
        l += 5;
    }

    my_copy(a, a+10, &v[0]);
    for (int i: v) {
        std::cout << i << ' ';
    }
    std::cout << '\n';

    my_copy(lst.begin(), lst.end(), a);

    for (int i = 0; i < 10; i++) {
        std::cout <<  a[i] << ' ';
    }
    std::cout << '\n';

    auto k = std::find(v.begin(), v.end(), 3);
    
    if (k != v.end()) {
        for (int i = 0; i < v.size(); i++) {
            if (v[i] == *k) std::cout << i << '\n';
        }
    }

    auto t = std::find(lst.begin(), lst.end(), 27);
    
    if (t != lst.end()) {
        auto d = lst.begin();
        for (int i = 0; i < lst.size(); i++, d++) {
            if (*d == *t) std::cout << i << '\n';
        }
    }


}

