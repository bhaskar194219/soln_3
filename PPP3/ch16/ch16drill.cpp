/*
In this chapter, we have two drills: one to exercise arrays and one to
exercise vectors in roughly the same manner. Do both and compare the
effort involved in each.
Array drill:
[1] Define a global int array ga of ten ints initialized to 1, 2, 4, 8, 16,
etc.
[2] Define a function f() taking an int array argument and an int
argument indicating the number of elements in the array.
[3] In f():
Define a local int array la of ten ints.
Copy the values from ga into la.
Print out the elements of la.
Define a pointer p to int and initialize it with an array allocated
on the free store with the same number of elements as the
argument array.
Copy the values from the argument array into the free-store
array.
Print out the elements of the free-store array.
Deallocate the free-store array.
[4] In main():
Call f() with ga as its argument.
Define an array aa with ten elements and initialize it with the
first ten factorial values (1, 2*1, 3*2*1, 4*3*2*1, etc.).
Call f() with aa as its argument.

*/

/*
#include <iostream>
#include <stdexcept>
#include <string>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

int ga[10] = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};

void f (int* a, int n) {
    if (a == nullptr) error("Null pointer"); 
    int la [10];
    for (int i = 0; i < 10; i++) {
        la[i] = ga[i];
    }

    for(int i = 0; i < 10; i++) {
        std::cout << la[i] << ' ';
    }
    std::cout << '\n';

    int* p = new int [n];
    for (int i = 0; i < n; i++) {
        p[i] = a[i];
    }

    for (int i = 0; i < n; i++) {
        std::cout << p[i] << ' ';
    }
    std::cout << '\n';
    
    delete[] p;
    
}

int main () {
    f(ga, 10);
    
    int aa[10];
    int n = 1;
    for (int i = 0; i < 10; i++) {
        n *= (i+1);
        aa[i] = n;
    }

    f(aa, 10);

    return 0;
}

*/



/*
Standard-library vector drill:
[1] Define a global vector<int> gv; initialize it with ten ints, 1, 2, 4, 8, 16,
etc.
[2] Define a function f() taking a vector<int> argument.
[3] In f():
Define a local vector<int> lv with the same number of elements as
the argument vector.
Copy the values from gv into lv.
Print out the elements of lv.
Define a local vector<int> lv2; initialize it to be a copy of the
argument vector.
Print out the elements of lv2.
[4] In main():
Call f() with gv as its argument.
Define a vector<int> vv and initialize it with the first ten factorial
values (1, 2*1, 3*2*1, 4*3*2*1, etc.).
Call f() with vv as its argument.
*/

#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

inline void error (const std::string& s) {
    throw std::runtime_error(s);
}

std::vector<int> gv = {1, 2, 4, 8, 16, 32, 64, 128, 256, 512};

void f(const std::vector<int>& v){
    std::vector<int> lv(v.size());
    lv = gv;
    for (int x: lv) {
        std::cout << x << ' ';
    }
    std::cout << '\n';

    std::vector<int> lv2 = v;

    for (int x: lv2)  {
        std::cout << x << ' ';
    }
    std::cout << '\n';
}

int main () {
    f(gv);
    std::vector<int> vv(10);
    int n = 1;
    for (int i = 0; i < vv.size(); i++) {
        n *= (i+1);
        vv[i] = n;
    }
    f(vv);

    return 0;
}