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

//Using list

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

struct Item {
    std::string name;
    int iid;
    double value;

    Item(std::string n, int i, double v): name{n}, iid{i}, value{v} {}
    Item(): name{""}, iid{0}, value{0.0} {}
};

std::istream& operator>> (std::istream& is, Item& i) {
    is >> i.name >> i.iid >> i.value;
    return is;
}

std::ostream& operator<< (std::ostream& os, const Item& i) {
    os << i.name << " " << i.iid << " " << i.value << "\n";
    return os;
}

template<typename T>
std::ostream& operator<< (std::ostream& os,const std::list<T>& v) {
    for (T a: v) {
        os << a;
    }
    return os;
}

/*
Your comparing function must take two arguments (let's call them a and b). It must return true if a should come before b in the 
sorted list, and false otherwise.
//Will use this for std::sort on name
*/

bool cpr_name (const Item& a, const Item& b) {
    if (a.name >= b.name) return false;
    return true;
}

bool cpr_iid (const Item& a, const Item& b) {
    if (a.iid >= b.iid) return false;
    return true;
}

bool cpr_val (const Item& a, const Item& b) {
    if (a.value > b.value) return true; //Descending order
    return false;
}

int find_using_name (const std::string& s, const std::list<Item>& a){
    int i = 0;
    for (const Item& an_item: a){
        if (an_item.name == s) return i;
        i++;
    }
    return -1;
}

int find_using_iid (int iid, const std::list<Item>& a) {
    int i = 0;
    for (const Item& an_item: a) {
        if (an_item.iid == iid) return i;
        i++;
    }
    return -1;
}

template<typename T>
typename std::list<T>::iterator get_iter (int n, std::list<T>& v) {
    if (n < 0) error("Bad input");
    auto iter = v.begin();
    for ( ; n != 0; n--) {
        iter++;
    }
    return iter;
}

int main () {
    std::list<Item> vi;
    std::ifstream ifs {"c20dtext.txt"};
    if (!ifs) error("Cannot open input file");

    for (Item j; ifs >> j; ) {
        vi.push_back(j);
    }

    std::cout << "List initially: \n" << vi;

    // CANNOT use std::sort on list, instead use .sort(), std::sort(vi.begin(), vi.end(), cpr_name);
    vi.sort(cpr_name);
    std::cout << '\n' << "List sorted by name: \n" << vi;

    
    vi.sort(cpr_iid);
    std::cout << '\n' << "List sorted by iid: \n" << vi;


    vi.sort(cpr_val);
    std::cout << '\n' << "List sorted by value: \n" << vi;

    vi.insert(vi.end(), Item{"horse shoe",99,12.34});
    vi.insert(vi.end(), Item{"Canon S400", 9988,499.95});

    std::cout << "\nList after insertion of 2 elements: \n" << vi;

    
    auto iter1 = get_iter(find_using_name("Canon S400", vi), vi);
    auto iter2 = get_iter(find_using_name("horse shoe", vi), vi);
    

    vi.erase(iter1);
    vi.erase(iter2);

    std::cout << "\nList after deletion using name: \n" << vi;
    

    auto iter3 = get_iter(find_using_iid(3, vi), vi);
    auto iter4 = get_iter(find_using_iid(212, vi), vi);

    
    vi.erase(iter3);
    vi.erase(iter4);

    std::cout << "\nList after deletion using iid: \n" << vi;


    return 0;
}