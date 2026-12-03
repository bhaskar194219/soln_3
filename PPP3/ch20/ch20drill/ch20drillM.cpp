/*
After each operation (as defined by a line of this drill) print the vector.
[1] Define a struct Item { string name; int iid; double value; /*... };, make
a vector<Item>, vi, and fill it with ten items from a file.
[2] Sort vi by name.
[3] Sort vi by iid.
[4] Sort vi by value; print it in order of decreasing value (i.e., largest
value first).
[5] Insert Item{"horse shoe",99,12.34} and Item{"Canon S400", 9988,499.95}.
[6] Remove (erase) two Items identified by name from vi.
[7] Remove (erase) two Items identified by iid from vi.
[8] Repeat the exercise with a list<Item> rather than a vector<Item>.

Now try a map:
[1] Define a map<string,int> called msi.
[2] Insert ten (name,value) pairs into it, e.g., msi["lecture"]=21.
[3] Output the (name,value) pairs to cout in some format of your
choice.
[4] Erase the (name,value) pairs from msi.
[5] Write a function that reads value pairs from cin and places them in
    msi.
[6] Read ten pairs from input and enter them into msi.
[7] Write the elements of msi to cout.
[8] Output the sum of the (integer) values in msi.
[9] Define a map<int,string> called mis.
[10] Enter the values from msi into mis; that is, if msi has an element
("lecture",21), mis should have an element (21,"lecture").
[11] Output the elements of mis to cout.

*/

//Using vector;

#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include <map>
#include <iterator>
#include <algorithm>
#include <fstream>
#include <list>

inline void error (const std::string& s){
    throw std::runtime_error(s);
}

template<typename A, typename B>
std::ostream& operator<< (std::ostream& os, const std::map<A, B>& m){
    for (const std::pair<A, B>& p: m) {
        std::cout << p.first << ' ' << p.second << '\n';
    }
    return os;
}

template<typename A, typename B>
std::istream& operator>> (std::istream& is, std::map<A,B>& m){
    A a = A{};
    B b = B{};
    for ( ; is >> a >> b; ){
        m.insert({a, b});
    }
    return is;
}

int main () {
    std::map<std::string, int> msi;
    msi["lecture"] = 21;
    msi["answer"] = 42;
    msi["place"] = 33;
    msi["lighthouse"] = 65;
    msi["bus"] = 3;
    msi["hospital"] = 1;
    msi["mouse"] = 699;
    msi["house"] = 2000;
    msi["cable"] = 440;
    msi["garbage"] = 12;
   
    std::cout << msi;

    msi.clear(); //erases all elements

    std::cout << "Enter 10 pairs: \n";
    std::cin >> msi;
    std::cout << "\nmsi: \n" << msi << '\n';

    int sum = 0;
    for (const std::pair<std::string, int>& p: msi) {
        sum += p.second;
    }

    std::cout << "Sum = " << sum << "\n\n";

    std::map<int, std::string> mis;
    for (const std::pair<std::string, int>& p: msi){
        mis.insert({p.second, p.first});
    }

    std::cout << "mis: \n" << mis;

    return 0;
}